#!/usr/bin/env python3
"""Compressed disc images (port/dol-extra/disc_image.cpp, tools/mods/gcdisc.py) against the plain one.

    test_disc_formats.py --nodtool NODTOOL --test FE9_DISC_TEST [--disc ISO] [--work DIR]

Converts a plain disc image to CISO, GCZ, RVZ and WIA with nodtool (the same release as
port/nod.cmake: https://github.com/encounter/nod/releases), then compares every byte through
fe9_disc_test and every file through gcdisc.py. Without --disc it makes a small synthetic disc
(random and repetitive files, no game data). --jobs 1 runs the formats one after another, for times
that can be compared. Then damaged images: an error, never a crash. The images go to a temp folder, removed at the end.
"""
import argparse
import filecmp
import os
import random
import shutil
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'mods'))
import gcdisc  # noqa: E402

FORMATS = [('ciso', []), ('gcz', []), ('rvz', []), ('wia', []), ('rvz', ['-c', 'lzma2']), ('rvz', ['-c', 'none'])]
MAGICS = [b'CISO', b'\x01\xc0\x0b\xb1', b'RVZ\1', b'WIA\1']


def synthetic(path):
    """a GameCube disc: header, a DOL, an FST with folders, files, gaps, the full disc size"""
    r = random.Random(1)
    files = [('a.bin', 1), ('dir/empty.bin', 0), ('dir/text.txt', 300000), ('dir/sub/rand.bin', 5000001),
             ('テ.bin', 70000), ('z/last.bin', 2097152)]
    tree = {}
    for p, n in files:
        d = tree
        *ds, leaf = p.split('/')
        for x in ds:
            d = d.setdefault(x, {})
        d[leaf] = n
    entries, names, data, pos = [[1, 0, 0, 0]], bytearray(), [], [0x100000]

    def walk(d, parent):
        for k, v in d.items():
            off = len(names)
            names.extend(k.encode('shift_jis', 'replace') + b'\0')
            if isinstance(v, dict):
                i = len(entries)
                entries.append([1, off, parent, 0])
                walk(v, i)
                entries[i][3] = len(entries)
            else:
                b = r.randbytes(v) if 'text' not in k else (b'the same line again\n' * (v // 20 + 1))[:v]
                entries.append([0, off, pos[0], v])
                data.append((pos[0], b))
                pos[0] = (pos[0] + v + 0x8000 + 3) & ~3
    walk(tree, 0)
    entries[0][3] = len(entries)
    fst = b''.join(struct.pack('>III', t << 24 | o, a, b) for t, o, a, b in entries) + bytes(names)
    dol = bytearray(0x100)
    struct.pack_into('>I', dol, 0, 0x100)
    struct.pack_into('>I', dol, 0x48, 0x80003100)
    struct.pack_into('>I', dol, 0x90, 0x2000)
    dol += r.randbytes(0x2000)
    boot = bytearray(0x440)
    boot[:6] = b'GTSE01'
    boot[0x1C:0x20] = gcdisc.MAGIC
    boot[0x20:0x29] = b'Synthetic'
    struct.pack_into('>IIII', boot, 0x420, 0x20000, 0x40000, len(fst), len(fst))
    with open(path, 'wb') as f:
        f.truncate(1459978240)
        for o, b in [(0, boot), (0x20000, dol), (0x40000, fst)] + data:
            f.seek(o)
            f.write(b)


def damaged(test, img, tmp):
    """cut-off images and wrong header bytes: fe9_disc_test --scan must end with 0 or 1"""
    r = random.Random(5)
    with open(img, 'rb') as f:
        head = f.read(0x100000)
    cases = [('cut at %#x' % k, head[:k]) for k in (0x20, 0x48, 0x124, 0x200, 0x8000, 0x8001, len(head))]
    for i in range(40):
        b, o = bytearray(head), r.randrange(4, 0x400 if i % 2 else 0x60)
        b[o:o + 4] = r.choice([bytes(4), b'\xff' * 4, r.randbytes(4)])
        cases.append(('%s at %#x' % (bytes(b[o:o + 4]).hex(), o), bytes(b)))
    fails = []
    for what, b in cases:
        with open(tmp, 'wb') as f:
            f.write(b)
        try:
            rc = subprocess.run([test, '--scan', tmp], capture_output=True, timeout=20).returncode
        except subprocess.TimeoutExpired:
            rc = 'timeout'
        if rc not in (0, 1):
            fails.append('%s: exit %s' % (what, rc))
    os.remove(tmp)
    return fails


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--nodtool', required=True)
    ap.add_argument('--test', required=True)
    ap.add_argument('--disc')
    ap.add_argument('--work')
    ap.add_argument('--jobs', type=int, default=3)
    a = ap.parse_args()
    work = tempfile.mkdtemp(prefix='fe9-disctest-', dir=a.work)
    bad = 0
    try:
        iso = a.disc or os.path.join(work, 'plain.iso')
        if not a.disc:
            synthetic(iso)
        gcdisc.NOD = subprocess.run([a.test, '--nod'], check=True, capture_output=True, encoding='utf-8', errors='replace').stdout.strip()
        print('nod: %s' % gcdisc.NOD)
        ref = os.path.join(work, 'ref')
        n = gcdisc.extract(iso, ref)

        def check(item):
            fmt, opts = item
            name = ' '.join([fmt] + opts)
            img = iso
            if fmt != 'iso':
                img = os.path.join(work, 'dïsc ' + name.replace(' ', '') + '.' + fmt)   # a non-ASCII path too
                p = subprocess.run([a.nodtool, 'convert', *opts, iso, img], capture_output=True, encoding='utf-8', errors='replace')
                if p.returncode:
                    return '%s: nodtool: %s' % (name, (p.stderr or p.stdout).strip()[-300:]), False
            p = subprocess.run([a.test, img, iso], capture_output=True, encoding='utf-8', errors='replace')
            out = os.path.join(work, 'out-' + name.replace(' ', ''))
            m = gcdisc.extract(img, out)
            same = m == n and all(
                filecmp.cmp(os.path.join(d, f), os.path.join(out, os.path.relpath(os.path.join(d, f), ref)), False)
                for d, _s, fs in os.walk(ref) for f in fs)
            shutil.rmtree(out)
            size = os.path.getsize(img) >> 20
            lines = ['%-14s %5d MB  %s; gcdisc %d file(s) %s'
                     % (name, size, p.stdout.strip() or p.stderr.strip(), m, 'equal' if same else 'DIFFER')]
            ok = p.returncode == 0 and same
            if img != iso:
                fails = damaged(a.test, img, img + '.bad')
                lines += ['  damaged: ' + x for x in fails]
                ok = ok and not fails
                os.remove(img)
            return '\n'.join(lines), ok
        with ThreadPoolExecutor(a.jobs) as ex:
            for line, ok in ex.map(check, [('iso', [])] + FORMATS):
                print(line, flush=True)
                bad += not ok
        for what, b in (('random', os.urandom(100000)), ('empty', b'')) + tuple(
                (m.decode() if m.isascii() else 'GCZ', m + bytes(0x200)) for m in MAGICS):
            img = os.path.join(work, 'bad.bin')
            with open(img, 'wb') as f:
                f.write(b)
            p = subprocess.run([a.test, img], capture_output=True, encoding='utf-8', errors='replace')
            ok = p.returncode == 0 and p.stdout.strip() in ('1', '2')
            bad += not ok
            print('%-14s %s' % (what.strip('\1'), 'refused' if ok else 'FAIL (%s, exit %d)' % (p.stdout.strip(), p.returncode)))
    finally:
        shutil.rmtree(work, ignore_errors=True)
    print('FAILED: %d' % bad if bad else 'all ok')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
