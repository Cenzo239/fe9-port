#!/usr/bin/env python3
"""port/dol-extra/hdpack_keys.inc: which texture file names belong to this game (hdpack.cpp).

The app checks a chosen HD texture folder against this table. It holds one number per texture of
the disc (GFEE01), FNV-1a 64 of the texture's replacement key without "tex1_" (texkeys.py), and for
textures with a palette a second one with "$" for the palette hash, as packs may write it. No game
data. Left out: plain textures (at most two different byte values), which other games have too.

Usage: gen_pack_keys.py FILES_DIR OUT.inc
"""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import texkeys  # noqa: E402
from tpl import image_size, _iter_tpls  # noqa: E402


def fnv(s):
    h = 0xCBF29CE484222325
    for c in s.encode():
        h = ((h ^ c) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


def keys(files):
    """(key, texture bytes) of every texture and font sheet"""
    for label, raw in _iter_tpls(files):
        try:
            for _, img, key in texkeys.keys_for(raw):
                yield key, raw[img.data_off:img.data_off + image_size(img.format, img.width, img.height)]
        except Exception as e:  # noqa: BLE001
            print('skip', label, e, file=sys.stderr)
    for _, raw in texkeys._iter_fonts(files):
        sb = struct.unpack_from('>H', raw, 0x16)[0]
        cnt, w = struct.unpack_from('>II', raw, 0x18)
        h = struct.unpack_from('>H', raw, 0x20)[0]
        to = struct.unpack_from('>I', raw, 0x24)[0]
        for i in range(cnt):
            d = raw[to + i * sb:to + (i + 1) * sb]
            yield 'tex1_%dx%d_%016x_0' % (w, h, texkeys.xxh64(d)), d


def main(argv):
    files, out = os.path.realpath(argv[0]), argv[1]
    every, used, nums = set(), set(), set()
    for key, data in keys(files):
        every.add(key)
        if len(set(data)) <= 2:
            continue
        used.add(key)
        k = key[len('tex1_'):]
        nums.add(fnv(k))
        m = re.fullmatch(r'(\d+x\d+_[0-9a-f]{16})_[0-9a-f]{16}_(\d+)', k)
        if m:
            nums.add(fnv('%s_$_%s' % m.groups()))
    with open(out, 'w', newline='\n') as f:
        f.write('/* made by tools/mods/gen_pack_keys.py from the disc GFEE01: %d textures, sorted */\n' % len(used))
        ns = sorted(nums)
        for i in range(0, len(ns), 5):
            f.write(' '.join('0x%016x,' % n for n in ns[i:i + 5]) + '\n')
    print('%d textures, %d plain ones left out, %d numbers -> %s' % (len(used), len(every) - len(used), len(ns), out))


if __name__ == '__main__':
    main(sys.argv[1:])
