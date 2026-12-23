#!/usr/bin/env python3
"""Did the output of the mod builder change since the versions in mod_versions.tsv were set?

    check_mod_versions.py MODSDIR [--write]

MODSDIR  mods just built by a Linux release package without an HD texture folder (the fonts and the
         picture libraries of other systems give other bytes, the versions are the same everywhere)
--write  store the digests of MODSDIR in the table (after raising the version of a changed mod)

Exit code 1 when a mod differs from its digest: raise its version, say in its note what is new and
run this again with --write. The version line of mod.ini does not count.
"""
import hashlib
import os
import re
import sys

TABLE = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mod_versions.tsv')


def digest(mod):
    h = hashlib.sha256()
    names = []
    for d, _, files in os.walk(mod):
        names += [os.path.relpath(os.path.join(d, f), mod).replace(os.sep, '/') for f in files]
    for n in sorted(names):
        with open(os.path.join(mod, n), 'rb') as f:
            b = f.read()
        if n == 'mod.ini':
            b = re.sub(rb'(?m)^version *=.*\n?', b'', b)
        h.update(('%s\0%s\n' % (n, hashlib.sha256(b).hexdigest())).encode())
    return h.hexdigest()


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    write = '--write' in sys.argv[2:]
    with open(TABLE, encoding='utf-8') as f:
        lines = f.read().splitlines()
    bad = 0
    for i, s in enumerate(lines):
        if not s or s[0] == '#':
            continue
        c = s.split('\t')
        mod = os.path.join(sys.argv[1], c[1])
        if not os.path.isdir(mod):
            print('%s: not in %s' % (c[1], sys.argv[1]))
            bad += 1
            continue
        d = digest(mod)
        same = d == c[3]
        print('%s version %s: %s' % (c[1], c[2], 'unchanged' if same else 'DIFFERENT (now %s)' % d))
        if write:
            c[3] = d
            lines[i] = '\t'.join(c)
        else:
            bad += not same
    if write:
        with open(TABLE, 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(lines) + '\n')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
