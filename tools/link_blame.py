#!/usr/bin/env python3
"""Name the candidate units behind linker errors in build/carve/link.log.

'multiply-defined' and similar errors name the object; 'undefined' errors
only name the symbol, so the unit whose split covers that symbol's address
(it should have defined it) is blamed instead.

usage: tools/link_blame.py log unit...
"""
import re
import sys

log = open(sys.argv[1]).read()
units = sys.argv[2:]
by_base = {u.rsplit("/", 1)[-1]: u for u in units}
bad = set()
for o in re.findall(r"in ([A-Za-z_0-9]+)\.o", log):
    if o in by_base:
        bad.add(by_base[o])
und = set(re.findall(r"undefined: '([^']+)'", log))
if und:
    addr = {}
    for l in open("config/GFEE01/symbols.txt"):
        m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);", l)
        if m:
            addr[m.group(1)] = (m.group(2), int(m.group(3), 16))
    spl = {}
    cur = None
    for l in open("config/GFEE01/splits.txt"):
        m = re.match(r"^(\S+)\.(?:c|cp|cpp|s):$", l)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"\s+(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", l)
        if m and cur in units:
            spl.setdefault(cur, []).append((m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
    for s in und:
        if s not in addr:
            continue
        sec, a = addr[s]
        for u, rs in spl.items():
            if any(sec == rs_ and lo <= a < hi for rs_, lo, hi in rs):
                bad.add(u)
print(" ".join(sorted(bad)))
