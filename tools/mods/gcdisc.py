#!/usr/bin/env python3
"""Reads files from a GameCube disc image (.iso / .gcm, NKit .iso too) through its FST, or from
an extracted disc (a folder with files/ and sys/). Used by the in-app mod builder
(tools/mods/build_all.py), which runs on the player's own disc; nothing is stored in the repo.

    gcdisc.py DISC OUTDIR [PREFIX ...]   extract files/ (only paths starting with a PREFIX)

Disc layout: boot.bin at 0 (game ID at 0, FST offset 0x424, size 0x428); FST entries of 12
bytes (type<<24 | name offset, offset or parent, size or next), names after the entries.
"""
import os
import shutil
import struct
import sys


def is_image(path):
    return os.path.isfile(path)


def files_root(path):
    """the files/ folder of an extracted disc"""
    for c in (os.path.join(path, 'files'), path, os.path.join(path, 'DATA', 'files')):
        if os.path.isdir(c) and os.path.isdir(os.path.join(os.path.dirname(c), 'sys')):
            return c
    raise SystemExit('%s: not an extracted disc (no files/ and sys/)' % path)


def image_entries(path):
    """(disc path, offset, size) of every file of a disc image"""
    with open(path, 'rb') as f:
        boot = f.read(0x440)
        if boot[0x1C:0x20] != b'\xC2\x33\x9F\x3D':
            raise SystemExit('%s: not a GameCube disc image' % path)
        fst_off, fst_size = struct.unpack('>II', boot[0x424:0x42C])
        f.seek(fst_off)
        fst = f.read(fst_size)
    count = struct.unpack('>I', fst[8:12])[0]
    names = fst[count * 12:]

    def name(i):
        o = struct.unpack('>I', fst[i * 12:i * 12 + 4])[0] & 0xFFFFFF
        return names[o:names.index(b'\0', o)].decode('shift_jis', 'replace')
    out, stack = [], [(count, '')]   # (end index, dir path)
    i = 1
    while i < count:
        while stack and i >= stack[-1][0]:
            stack.pop()
        t, a, b = struct.unpack('>III', fst[i * 12:i * 12 + 12])
        p = stack[-1][1] + name(i)
        if t >> 24:
            stack.append((b, p + '/'))
        else:
            out.append((p, a, b))
        i += 1
    return out


def extract(disc, out, prefixes=(), progress=None):
    """copy the disc's files (those under one of prefixes, all without) to out/; returns count"""
    want = lambda p: not prefixes or any(p == x or p.startswith(x.rstrip('/') + '/') for x in prefixes)
    n = 0
    if is_image(disc):
        ents = [e for e in image_entries(disc) if want(e[0])]
        with open(disc, 'rb') as f:
            for k, (p, off, size) in enumerate(ents):
                dst = os.path.join(out, *p.split('/'))
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                f.seek(off)
                left = size
                with open(dst, 'wb') as g:
                    while left:
                        b = f.read(min(left, 1 << 22))
                        if not b:
                            raise SystemExit('%s: short read at %s' % (disc, p))
                        g.write(b)
                        left -= len(b)
                n += 1
                if progress and k % 50 == 0:
                    progress(k, len(ents))
        return n
    root = files_root(disc)
    for d, _ds, fs in os.walk(root):
        for fn in fs:
            src = os.path.join(d, fn)
            p = os.path.relpath(src, root).replace(os.sep, '/')
            if not want(p):
                continue
            dst = os.path.join(out, *p.split('/'))
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copyfile(src, dst)
            n += 1
    return n


if __name__ == '__main__':
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    print('%d file(s)' % extract(sys.argv[1], sys.argv[2], sys.argv[3:]))
