#!/usr/bin/env python3
"""Summarise the still-unmatched text ranges to help pick the next game unit.

Without arguments, lists every auto-split text object below the SDK with its
size, function count and the data symbols only it references. With a range,
prints that detail for just that range.

usage: tools/tu_info.py [lo hi]
"""
import collections
import glob
import re
import sys

ADDR_LO, ADDR_HI = 0x800056A0, 0x80201FC4
fn_re = re.compile(r"^\.fn (\S+),")
ref_re = re.compile(r"(?:\"([^\"]+)\"|([A-Za-z_@$.][\w@$.]*))@(?:ha|l|sda21)")

sym_addr = {}
sym_sec = {}
for line in open("config/GFEE01/symbols.txt"):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);", line)
    if m:
        sym_addr[m.group(1)] = int(m.group(3), 16)
        sym_sec[m.group(1)] = m.group(2)

funcs = []  # (addr, name, size, refs, calls)
for path in glob.glob("build/GFEE01/asm/auto_03_*_text.s"):
    cur = None
    for line in open(path):
        m = fn_re.match(line)
        if m:
            cur = [None, m.group(1), 0, set(), set()]
            funcs.append(cur)
            continue
        if cur is None or not line.startswith("/*"):
            continue
        addr = int(line[3:11], 16)
        if cur[0] is None:
            cur[0] = addr
        cur[2] = addr + 4 - cur[0]
        body = line.split("*/", 1)[1]
        for a, b in ref_re.findall(body):
            cur[3].add(a or b)
        m = re.search(r"\bbl (\S+)", body)
        if m:
            cur[4].add(m.group(1))
funcs = sorted(f for f in funcs if f[0] is not None and ADDR_LO <= f[0] < ADDR_HI)


def base_addr(name):
    m = re.search(r"_([0-9A-F]{8})$", name)
    return int(m.group(1), 16) if m else sym_addr.get(name)


users = collections.defaultdict(set)
for f in funcs:
    for r in f[3]:
        users[r].add(f[0])


def summary(lo, hi):
    fs = [f for f in funcs if lo <= f[0] < hi]
    refs = set().union(*[f[3] for f in fs]) if fs else set()
    own = sorted(r for r in refs if all(lo <= u < hi for u in users[r]))
    shared = sorted(r for r in refs if r not in own)
    return fs, own, shared


if len(sys.argv) == 3:
    lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
    fs, own, shared = summary(lo, hi)
    for f in fs:
        print(f"{f[0]:08X} {f[2]:5X} {f[1]}")
    print("own:", " ".join(f"{r}" for r in own))
    print("shared:", " ".join(shared))
else:
    objs = sorted(
        int(re.search(r"auto_03_([0-9A-F]{8})_text", p).group(1), 16) for p in glob.glob("build/GFEE01/asm/auto_03_*_text.s")
    )
    objs = [o for o in objs if ADDR_LO <= o < ADDR_HI] + [ADDR_HI]
    for lo, hi in zip(objs, objs[1:]):
        fs, own, shared = summary(lo, hi)
        print(f"{lo:08X} {hi - lo:6X} funcs={len(fs):4d} own={len(own):4d} shared={len(shared):4d}")
