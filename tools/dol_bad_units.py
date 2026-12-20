#!/usr/bin/env python3
"""List the units (from splits.txt) whose ranges hold bytes that differ between
the built DOL and the original. With --first, only the unit holding the first
difference of each segment (later ones may just be shifted).

usage: tools/dol_bad_units.py [--first] [--linked-only]
"""
import json
import re
import struct
import sys


def segs(path):
    d = open(path, "rb").read()
    offs = struct.unpack(">18I", d[0:0x48])
    addrs = struct.unpack(">18I", d[0x48:0x90])
    sizes = struct.unpack(">18I", d[0x90:0xD8])
    return [(addrs[i], d[offs[i] : offs[i] + sizes[i]]) for i in range(18) if sizes[i]]


ranges = []
unit = None
for line in open("config/GFEE01/splits.txt"):
    m = re.match(r"(\S+):\s*$", line)
    if m:
        unit = m.group(1).rsplit(".", 1)[0]
        continue
    m = re.match(r"\s+(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line)
    if m and unit:
        ranges.append((int(m.group(2), 16), int(m.group(3), 16), unit, m.group(1)))
ranges.sort()


def find(a):
    for lo, hi, u, s in ranges:
        if lo <= a < hi:
            return u, s
    return None, None


first = "--first" in sys.argv
a = segs("orig/GFEE01/sys/main.dol")
b = segs("build/GFEE01/main.dol")
bad = {}
for (aa, da), (ab, db) in zip(a, b):
    for o in range(0, min(len(da), len(db)), 4):
        if da[o : o + 4] != db[o : o + 4]:
            u, s = find(aa + o)
            bad.setdefault(u, (aa + o, s))
            if first:
                break
    if len(da) != len(db):
        print(f"# segment {aa:08X} size {len(da):X} vs {len(db):X}", file=sys.stderr)
for u, (addr, s) in sorted(bad.items(), key=lambda x: x[1][0]):
    print(f"{u}\t{addr:08X}\t{s}")
