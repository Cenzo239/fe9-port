#!/usr/bin/env python3
# Compare function order/sizes of a unit in the DOL with its compiled object.
import re
import sys

unit = sys.argv[1]
sys.argv = sys.argv[:1]
exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])
lo, hi = load_text_splits()[unit]
dol = []
for l in open(SYMBOLS):
    m = re.match(r"(\S+) = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)", l)
    if m and lo <= int(m.group(2), 16) < hi:
        dol.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1)))
names, syms, rels = read_elf(f"build/{VERSION}/src/{unit}.o")
ti = names.index(".text")
obj = sorted((v, sz, n) for n, v, sz, info, sh in syms if sh == ti and (info & 0xF) == 2)
dn = {n for a, s, n in dol}
print("DOL:", " ".join(f"{n}:{s:X}" for a, s, n in dol))
print("OBJ:", " ".join(f"{n}:{s:X}" + ("" if n in dn else "(-)") for v, s, n in obj))
