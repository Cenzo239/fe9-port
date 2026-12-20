#!/usr/bin/env python3
"""Print the first symbols whose address in build/GFEE01/main.elf differs from
symbols.txt (finds the unit that shifts the layout)."""
import re
import sys

exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])
sym = {}
for l in open(SYMBOLS):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);", l)
    if m:
        sym[m.group(1)] = (m.group(2), int(m.group(3), 16))
names, syms, rels = read_elf(f"build/{VERSION}/main.elf")
out = []
for n, v, sz, info, sh in syms:
    if n in sym and sym[n][1] != v and 0 < sh < len(names):
        out.append((names[sh], v, n, sym[n][1]))
for sec in sorted({o[0] for o in out}):
    xs = sorted(o for o in out if o[0] == sec)
    print(sec, len(xs))
    for s, v, n, a in xs[: int(sys.argv[1]) if len(sys.argv) > 1 else 3]:
        print(f"  {n}: {v:08X} expected {a:08X}")
