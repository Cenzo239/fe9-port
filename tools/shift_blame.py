#!/usr/bin/env python3
"""Name the units that shift data in build/GFEE01/main.elf: the first of the listed
units (per section, in address order) whose split range does not start with a symbol
in main.elf, i.e. where its object was not laid out at the range start.

usage: tools/shift_blame.py unit...   (prints the guilty units among those listed)

Used by tools/link_units.sh when tools/dol_bad_units.py names none.
"""
import re
import sys

exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])
units = set(sys.argv[1:])
names, syms, rels = read_elf(f"build/{VERSION}/main.elf")
exp = {}
for line in open(SYMBOLS):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+)", line)
    if m and "scope:local" not in line:
        exp[m.group(1)] = int(m.group(3), 16)
ranges = []
cur = None
for line in open(SPLITS):
    m = re.match(r"^(\S+)\.(?:c|cp|cpp|s):$", line)
    if m:
        cur = m.group(1)
    m = re.match(r"\s+(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line)
    if m and cur in units:
        ranges.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16), cur))
bad = set()
# a unit's range must start with one of its object's symbols: the first range (in
# address order) where main.elf has no symbol at the start is where the shift begins
for sec in (".text", ".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2"):
    if sec not in names:
        continue
    si = names.index(sec)
    at = {v for n, v, sz, info, sh in syms if sh == si and n}
    found = False
    for s, b, e, u in sorted(ranges, key=lambda r: r[1]):
        if s == sec and b not in at:
            bad.add(u)
            found = True
            if sec != ".text":
                break
    if found and sec != ".text":
        break  # later data sections only moved because this one grew
print(" ".join(sorted(bad)))
