#!/usr/bin/env python3
"""Write a copy of a "pack" archive (.cmp LZ10 / .pak raw) with some entries replaced.

PoR loads talk/alpha/bigkana/fe_font.gcf from system.cmp at boot, so a font mod has to ship a
new system.cmp (disc file overlay, docs/port/MODS.md). Layout (tools/formats/pack.py):
"pack", u16 count, u16 0, count x {u32 0, u32 name_off, u32 data_off, u32 size}, names, data
(32-byte aligned). The output is LZ10 (lz10.compress) when the input was LZ10.

usage: pack_replace.py IN.cmp OUT.cmp ENTRY=FILE [ENTRY=FILE ...]
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "formats"))
from lz10 import compress, decompress, is_lz10  # noqa: E402
from pack import Pack  # noqa: E402




def build(entries):
    n = len(entries)
    names = bytearray()
    noff = []
    base = 8 + 16 * n
    for name, _ in entries:
        noff.append(base + len(names))
        names += name.encode("ascii") + b"\0"
    pos = base + len(names)
    pos = (pos + 31) & ~31
    head = bytearray(b"pack" + struct.pack(">HH", n, 0))
    data = bytearray()
    for i, (name, d) in enumerate(entries):
        off = pos + len(data)
        head += struct.pack(">4I", 0, noff[i], off, len(d))
        data += d
        data += b"\0" * ((-len(data)) % 32)
    out = head + names
    out += b"\0" * (pos - len(out))
    return bytes(out + data)


def main(argv):
    src, dst, reps = argv[0], argv[1], dict(a.split("=", 1) for a in argv[2:])
    raw = open(src, "rb").read()
    lz = is_lz10(raw)
    if lz:
        raw = decompress(raw)
    pk = Pack(raw)
    entries = []
    for name, off, size in pk.entries:
        if name in reps:
            entries.append((name, open(reps.pop(name), "rb").read()))
        else:
            entries.append((name, raw[off:off + size]))
    if reps:
        sys.exit("not in the pack: %s" % ", ".join(reps))
    out = build(entries)
    os.makedirs(os.path.dirname(os.path.abspath(dst)), exist_ok=True)
    open(dst, "wb").write(compress(out) if lz else out)
    print("%s: %d entries, %d bytes" % (dst, len(entries), len(out)))


if __name__ == "__main__":
    main(sys.argv[1:])
