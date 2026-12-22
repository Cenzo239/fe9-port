#!/usr/bin/env python3
"""Reads files from a GameCube disc image (.iso / .gcm, NKit .iso too; .ciso, .gcz, .rvz and .wia
through the nod library, NOD below) through its FST, or from an extracted disc (a folder with
files/ and sys/). Used by the in-app mod builder
(tools/mods/build_all.py), which runs on the player's own disc; nothing is stored in the repo.

    gcdisc.py DISC OUTDIR [PREFIX ...]   extract files/ (only paths starting with a PREFIX)

Disc layout: boot.bin at 0 (game ID at 0, FST offset 0x424, size 0x428); FST entries of 12
bytes (type<<24 | name offset, offset or parent, size or next), names after the entries.
"""
import ctypes
import os
import shutil
import struct
import sys


MAGIC = b'\xC2\x33\x9F\x3D'
NOD = os.environ.get('FE9_NOD_LIB') or None   # nod's shared library (the app passes its own, build_all.py --nod)


class NodImage:
    """a compressed disc image as a file of the uncompressed disc (nod's C API)"""

    def __init__(self, path):
        lib = self.lib = ctypes.CDLL(NOD)
        lib.nod_disc_open.argtypes = [ctypes.c_char_p, ctypes.c_void_p, ctypes.POINTER(ctypes.c_void_p)]
        lib.nod_disc_open.restype = ctypes.c_int
        lib.nod_error_message.restype = ctypes.c_char_p
        lib.nod_read.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t]
        lib.nod_read.restype = ctypes.c_int64
        lib.nod_seek.argtypes = [ctypes.c_void_p, ctypes.c_int64, ctypes.c_int32]
        lib.nod_seek.restype = ctypes.c_int64
        lib.nod_free.argtypes = [ctypes.c_void_p]
        lib.nod_free.restype = None
        self.h = ctypes.c_void_p()
        if lib.nod_disc_open(path.encode('utf-8'), None, ctypes.byref(self.h)) != 0:
            raise SystemExit('%s: not a GameCube disc image (%s)' % (path, self.error()))

    def error(self):
        return (self.lib.nod_error_message() or b'').decode('utf-8', 'replace')

    def __enter__(self):
        return self

    def __exit__(self, *_):
        self.lib.nod_free(self.h)
        self.h = None

    def seek(self, off):
        if self.lib.nod_seek(self.h, off, 0) != off:
            raise SystemExit('disc image: cannot seek to %#x' % off)

    def read(self, n):
        buf = ctypes.create_string_buffer(n)
        got = 0
        while got < n:
            k = self.lib.nod_read(self.h, ctypes.byref(buf, got), n - got)
            if k < 0:
                raise SystemExit('disc image: read error (%s)' % self.error())
            if k == 0:
                break
            got += k
        return buf.raw[:got]


def open_image(path):
    """the disc's bytes: the file itself, or a compressed image through nod"""
    f = open(path, 'rb')
    if f.read(0x20)[0x1C:] == MAGIC:
        f.seek(0)
        return f
    f.close()
    if not NOD:
        raise SystemExit('%s: not a plain GameCube disc image (.iso)' % path)
    return NodImage(path)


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
    with open_image(path) as f:
        boot = f.read(0x440)
        if boot[0x1C:0x20] != MAGIC:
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
        with open_image(disc) as f:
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
