#!/usr/bin/env python3
"""Looks for folders of the build machine in a package (tools/windows/package.ps1 -Release).

    python -I tools/windows/check_paths.py PACKAGE PATH...

Each PATH is looked for in every file, ignoring case, with / and \\ (also doubled), as 8-bit and
UTF-16 text. Exit code 1 when one is found.
"""
import os
import sys


def forms(path):
    parts = [p for p in path.replace('\\', '/').lower().split('/') if p]
    for sep in ('/', '\\', '\\\\'):
        t = sep.join(parts)
        yield t.encode('utf-8')
        yield t.encode('utf-16-le')


def main():
    root, paths = sys.argv[1], sys.argv[2:]
    want = {f for p in paths for f in forms(p)}
    bad = n = 0
    for d, _, files in os.walk(root):
        for name in sorted(files):
            p = os.path.join(d, name)
            with open(p, 'rb') as f:
                b = f.read().lower()
            n += 1
            for w in want:
                i = b.find(w)
                if i >= 0:
                    bad += 1
                    print('%s: build path at 0x%X (%d times)' % (p, i, b.count(w)))
    print('%d file(s), %s' % (n, '%d with build paths' % bad if bad else 'no build paths'))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
