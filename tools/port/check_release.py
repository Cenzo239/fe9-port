#!/usr/bin/env python3
"""Checks a release package for bytes of main.dol (docs/port/RELEASE.md).

    python3 -I tools/port/check_release.py [--dol orig/GFEE01/sys/main.dol] PATH...

PATH: files or folders (an .app bundle, the AppImage's AppDir, an unpacked zip). Every
32-byte run of main.dol's data sections (as on disc, and in 2-, 4- and 8-byte host order) that
has at least 8 different byte values is looked for at every offset of every file. Runs made
only of text (ASCII or Shift-JIS) are counted apart: the decompiled C has the game's string
literals (file names, debug messages) in its source, as every decompilation does; so are
counting sequences (0, 1, 2, ...), and runs listed in tools/port/release_allow.txt (SHA-1 of
the run: standard tables of the libraries the port links, see LIB_TABLES; regenerate with
--make-allowlist BINARY on a build with symbols). Files matched by --third-party (unmodified
libraries from Homebrew / python-build-standalone / PyPI wheels, which hold the same standard
tables, e.g. powers of two or days-per-month, as the GameCube SDK) are reported, not failed.
Exit code 1 when any other run is found.
"""
import argparse, bisect, hashlib, os, re, struct, subprocess, sys

RUN = 32
HERE = os.path.dirname(os.path.abspath(__file__))
ALLOW = os.path.join(HERE, 'release_allow.txt')

# Library tables that equal 32-byte runs of main.dol without being game data: the same
# standard tables in the GameCube SDK / MSL and in the libraries the port links, or SDK
# constants that the decompiled C spells out. --make-allowlist lists every main.dol run inside
# these symbols of a build (C++ names as nm prints them; a regex each).
LIB_TABLES = [
    (r'absl.*ascii_internal.*(kToLower|kToUpper|kPropertyBits)', 'Abseil ASCII case/class tables (= MSL ctype tables)'),
    (r'absl.*CallOnceImpl.*trans', 'Abseil call-once state table'),
    (r'kZigzag', 'JPEG zigzag order (= THP __THPJpegNaturalOrder)'),
    (r'GX2HWFiltConv|GXTex(Mode|Image)[0-9]Ids|GXSetTevOrder.*c2r|xf_texgen.*rowToSrc|STypeForImpl|kDefaultOptions', 'GX register ids / Aurora+Dawn small tables'),
    (r'fe9_pan_tab_|fe9_pan_tab_dpl2_|_ZL6sCoord|_ZL4sTev|holdAxes.*kDir', 'MusyX pan table and small index tables in the decompiled C'),
    (r'ReverbHI.*lens', 'MusyX reverb (hall) delay lengths in the decompiled C'),
]


def sections(dol):
    offs = struct.unpack('>18I', dol[0:72])
    sizes = struct.unpack('>18I', dol[144:216])
    for i in range(7, 18):          # data sections
        if offs[i] and sizes[i]:
            yield dol[offs[i]:offs[i] + sizes[i]]


def swap(b, w):
    return b''.join(bytes(reversed(b[i:i + w])) for i in range(0, len(b), w))


def printable(b):
    """string literal text: NUL-separated pieces of ASCII or Shift-JIS (the game's Japanese
    debug messages, which the decompiled C holds as literals too)"""
    if all(32 <= x < 127 or x in (0, 9, 10, 13) for x in b):
        return True
    pieces = b.split(b'\0')
    for k, p in enumerate(pieces):
        # a cut multibyte character may begin or end the run
        for cut in ((0, 0), (1, 0), (0, 1), (1, 1)) if k in (0, len(pieces) - 1) else ((0, 0),):
            q = p[cut[0] if k == 0 else 0:len(p) - (cut[1] if k == len(pieces) - 1 else 0)]
            try:
                t = q.decode('cp932')
            except UnicodeDecodeError:
                continue
            if all(c in '\t\n\r' or ord(c) >= 32 for c in t):
                break
        else:
            return False
    return True


def trivial(b):
    """a counting sequence (0, 1, 2, ... or any fixed step) in 1-, 2- or 4-byte units of either
    byte order: index tables that any program has"""
    for w in (1, 2, 4):
        for e in ('>', '<'):
            v = struct.unpack(e + {1: 'B', 2: 'H', 4: 'I'}[w] * (len(b) // w), b)
            d = v[1] - v[0]
            if all(v[i + 1] - v[i] == d for i in range(len(v) - 1)):
                return True
    return False


def load_allow():
    allow = {}
    if os.path.exists(ALLOW):
        for l in open(ALLOW):
            l = l.split('#', 1)[0].split(None, 1)
            if l:
                allow[l[0]] = l[1].strip() if len(l) > 1 else ''
    return allow


def make_allowlist(binp, runs):
    """every main.dol run inside the LIB_TABLES symbols of a Mach-O / ELF build with symbols"""
    b = open(binp, 'rb').read()
    segs = []
    if sys.platform == 'darwin':
        out = subprocess.run(['otool', '-l', binp], capture_output=True, text=True).stdout
        for m in re.finditer(r'sectname \S+\n\s+segname \S+\n\s+addr (0x[0-9a-f]+)\n\s+size (0x[0-9a-f]+)\n\s+offset (\d+)', out):
            segs.append((int(m.group(1), 16), int(m.group(2), 16), int(m.group(3))))
    else:
        out = subprocess.run(['readelf', '-SW', binp], capture_output=True, text=True).stdout
        for m in re.finditer(r'\]\s+\S+\s+\S+\s+([0-9a-f]{8,})\s+([0-9a-f]+)\s+([0-9a-f]+)', out):
            segs.append((int(m.group(1), 16), int(m.group(3), 16), int(m.group(2), 16)))
    syms = []
    for l in subprocess.run(['nm', '-n', binp], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 3:
            syms.append((int(p[0], 16), p[2]))
    found = {}
    for k, (va, name) in enumerate(syms):
        what = next((d for rx, d in LIB_TABLES if re.search(rx, name)), None)
        if not what or k + 1 >= len(syms):
            continue
        end = syms[k + 1][0]
        for sva, ssz, soff in segs:
            if sva <= va < sva + ssz:
                lo, hi = soff + va - sva, soff + min(end, sva + ssz) - sva
                for i in range(max(lo - RUN + 1, 0), hi):
                    r = b[i:i + RUN]
                    if r in runs and not printable(r) and not trivial(r):
                        found.setdefault(hashlib.sha1(r).hexdigest(), '%s (%s)' % (what, name))
    return found


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--dol', default='orig/GFEE01/sys/main.dol')
    ap.add_argument('--make-allowlist', metavar='BINARY',
                    help='print allowlist lines for the library tables (LIB_TABLES) of a build with symbols')
    ap.add_argument('--third-party', action='append', default=[], metavar='REGEX',
                    help='files whose path matches are unmodified third-party libraries (Homebrew '
                         'dylibs, the bundled Python and its wheels): their runs are listed, not failed')
    ap.add_argument('paths', nargs='*')
    a = ap.parse_args()
    dol = open(a.dol, 'rb').read()
    runs = set()
    for sec in sections(dol):
        for i in range(0, len(sec) - RUN + 1, 4):
            r = sec[i:i + RUN]
            if len(set(r)) < 8:
                continue
            runs.add(r)
            for w in (2, 4, 8):
                runs.add(swap(r, w))
    print('main.dol: %d distinct 32-byte runs to look for' % len(runs), file=sys.stderr if a.make_allowlist else sys.stdout)
    if a.make_allowlist:
        for h, what in sorted(make_allowlist(a.make_allowlist, runs).items(), key=lambda x: (x[1], x[0])):
            print('%s  %s' % (h, what))
        return 0
    allow = load_allow()
    files = []
    for p in a.paths:
        if os.path.isdir(p):
            for d, _ds, fs in os.walk(p):
                files += [os.path.join(d, f) for f in fs if not os.path.islink(os.path.join(d, f))]
        else:
            files.append(p)
    bad = third = 0
    for f in sorted(files):
        b = open(f, 'rb').read()
        text, triv, lib, binr, where = 0, 0, 0, 0, []
        i, n = 0, len(b) - RUN + 1
        while i < n:
            r = b[i:i + RUN]
            if r in runs:
                if printable(r):
                    text += 1
                elif trivial(r):
                    triv += 1
                elif hashlib.sha1(r).hexdigest() in allow:
                    lib += 1        # overlapping runs after it are checked one by one
                    i += 1
                    continue
                else:
                    binr += 1
                    if len(where) < 8:
                        where.append('0x%X' % i)
                i += RUN
            else:
                i += 1
        if text or triv or lib or binr:
            print('%s: %d binary run(s)%s, %d text run(s), %d counting-sequence run(s), %d library-table run(s)'
                  % (f, binr, (' at ' + ' '.join(where)) if where else '', text, triv, lib))
        if binr and any(re.search(rx, f) for rx in a.third_party):
            print('  (third-party library, not built from this repository: not failing)')
            third += binr
        else:
            bad += binr
    print('checked %d file(s): %s%s' % (len(files), 'binary data of main.dol found' if bad else 'no binary data of main.dol',
                                       ' (%d run(s) in third-party libraries)' % third if third else ''))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
