#!/usr/bin/env python3
"""Dump bytes (or floats with -f) of main.dol at an address: dolread.py 0x80369224 [n] [-f]"""
import struct
import sys
import os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
d = open(os.path.join(ROOT, "orig/GFEE01/sys/main.dol"), "rb").read()
offs = struct.unpack(">18I", d[0:0x48]); addrs = struct.unpack(">18I", d[0x48:0x90]); sizes = struct.unpack(">18I", d[0x90:0xD8])


def rd(a, n):
    for o, b, s in zip(offs, addrs, sizes):
        if s and b <= a < b + s:
            return d[o + a - b:o + a - b + n]
    return b"\0" * n  # bss


if __name__ == "__main__":
    a = int(sys.argv[1], 16)
    n = int(sys.argv[2], 0) if len(sys.argv) > 2 and not sys.argv[2].startswith("-") else 16
    b = rd(a, n)
    if "-f" in sys.argv:
        print([struct.unpack(">f", b[i:i + 4])[0] for i in range(0, len(b) - 3, 4)])
    else:
        print(b.hex(" ", 4), b)
