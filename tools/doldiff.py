#!/usr/bin/env python3
# Show where build/GFEE01/main.dol differs from the original DOL.
import struct
import sys


def segs(path):
    d = open(path, "rb").read()
    offs = struct.unpack(">18I", d[0:0x48])
    addrs = struct.unpack(">18I", d[0x48:0x90])
    sizes = struct.unpack(">18I", d[0x90:0xD8])
    return [(addrs[i], d[offs[i] : offs[i] + sizes[i]]) for i in range(18) if sizes[i]], struct.unpack(">3I", d[0xD8:0xE4])


a, ha = segs(sys.argv[1] if len(sys.argv) > 1 else "orig/GFEE01/sys/main.dol")
b, hb = segs(sys.argv[2] if len(sys.argv) > 2 else "build/GFEE01/main.dol")
if ha != hb:
    print("bss/entry differ", [hex(x) for x in ha], [hex(x) for x in hb])
for (aa, da), (ab, db) in zip(a, b):
    if aa != ab or len(da) != len(db):
        print(f"segment {aa:08X}+{len(da):X} vs {ab:08X}+{len(db):X}")
    n = 0
    for o in range(0, min(len(da), len(db)), 4):
        if da[o : o + 4] != db[o : o + 4]:
            if n < 8:
                print(f"  {aa + o:08X}: {da[o:o+4].hex()} vs {db[o:o+4].hex()}")
            n += 1
    if n:
        print(f"  segment {aa:08X}: {n} differing words")
