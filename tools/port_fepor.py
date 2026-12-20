#!/usr/bin/env python3
"""Port units from a local fepor-decomp checkout into this project.

For each unit (as named in fepor's configure.py, e.g. auto/text_80006314.c):
- copy the source to src/fepor/<unit>, renaming fn_/lbl_/jumptable_ symbols
  to the names this project uses for the same address,
- append the unit's splits.txt block (skipped if it overlaps an existing split),
- add an Object(NonMatching, ...) entry to the "fepor" lib in configure.py
  with fepor's per-object mw_version.

fepor headers are expected in include/fepor (copy them once). Run
tools/try_link.sh afterwards to keep only units that give a matching DOL.

usage: tools/port_fepor.py <fepor-dir> unit [unit ...]
"""
import os
import re
import sys

src_root, units = sys.argv[1], sys.argv[2:]
VERSION = "GFEE01"
SPLITS = f"config/{VERSION}/splits.txt"

# our names by address
ours = {}
for line in open(f"config/{VERSION}/symbols.txt"):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);", line)
    if m:
        ours.setdefault(int(m.group(3), 16), m.group(1))


theirs = {}
for line in open(os.path.join(src_root, "config", VERSION, "symbols.txt")):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);", line)
    if m:
        theirs[m.group(1)] = int(m.group(3), 16)
# their symbol names that differ from ours for the same address
name_map = {n: ours[a] for n, a in theirs.items() if a in ours and ours[a] != n and re.match(r"^[A-Za-z_]\w*$", n)}


def rename(text):
    text = re.sub(r"\b[A-Za-z_]\w*\b", lambda m: name_map.get(m.group(0), m.group(0)), text)
    def sub(m):
        a = int(m.group(2), 16)
        n = ours.get(a)
        if n is None or "$" in n or "@" in n:
            return m.group(0)
        return n

    return re.sub(r"\b(fn|lbl|jumptable)_([0-9A-F]{8})\b", sub, text)


def split_blocks(text):
    return {
        name: body
        for name, body in re.findall(r"\n(\S+\.(?:c|cp|cpp|C|s)):[^\n]*\n((?:\t[^\n]*\n)*)", text)
    }


def ranges(body):
    return [
        (sec, int(a, 16), int(b, 16))
        for sec, a, b in re.findall(r"\t(\S+)\s+start:0x(\w+) end:0x(\w+)", body)
    ]


their_splits = split_blocks(open(os.path.join(src_root, "config", VERSION, "splits.txt")).read())
their_cfg = open(os.path.join(src_root, "configure.py")).read()
our_text = open(SPLITS).read()
our_ranges = [r for body in split_blocks(our_text).values() for r in ranges(body)]
cfg = open("configure.py").read()

added = []
for unit in units:
    body = their_splits.get(unit)
    if body is None:
        print("no split:", unit)
        continue
    dst = os.path.join("src", "fepor", unit)
    if f"\nfepor/{unit}:" in our_text:
        # already ported: refresh the source only
        open(dst, "w").write(rename(open(os.path.join(src_root, "src", unit), encoding="latin1").read()))
        print("refreshed:", unit)
        continue
    rs = ranges(body)
    clash = [
        (s, a, b)
        for s, a, b in rs
        for s2, a2, b2 in our_ranges
        if s == s2 and a < b2 and a2 < b
    ]
    if clash:
        print("overlap, skipped:", unit)
        continue
    m = re.search(r'Object\(\w+, "' + re.escape(unit) + r'"(.*?)\),\n', their_cfg)
    extra = m.group(1) if m else ""
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    open(dst, "w").write(rename(open(os.path.join(src_root, "src", unit), encoding="latin1").read()))
    our_text += f"\nfepor/{unit}:\n{body}"
    our_ranges += rs
    cfg = cfg.replace(
        "            # fepor units\n",
        f'            # fepor units\n            Object(NonMatching, "fepor/{unit}"{extra}),\n',
    )
    added.append(unit)

open(SPLITS, "w").write(our_text)
open("configure.py", "w").write(cfg)
print("added", len(added))
