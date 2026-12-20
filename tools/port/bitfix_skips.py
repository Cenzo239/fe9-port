#!/usr/bin/env python3
"""List the structs with bit-fields that host_tu.py's bitfix pass leaves alone (unions,
members it cannot parse, a partial storage unit followed by another member): their bit
layout stays clang's (low bits first) while MWCC allocates from the most significant bit, so
every such field read by game code needs a manual check (RD port: b6424b12 / be301c74).

usage: tools/port/bitfix_skips.py [FILES...]   (default: src/**/*.c, *.cpp, include/**/*.h)
"""
import glob, importlib.util, os, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
spec = importlib.util.spec_from_file_location('host_tu', os.path.join(ROOT, 'tools', 'port', 'host_tu.py'))
htu = importlib.util.module_from_spec(spec)
spec.loader.exec_module(htu)

files = sys.argv[1:] or sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.c'), recursive=True) +
                               glob.glob(os.path.join(ROOT, 'src', '**', '*.cpp'), recursive=True) +
                               glob.glob(os.path.join(ROOT, 'include', '**', '*.h'), recursive=True))
seen = {}
for f in files:
    try:
        text = open(f, errors='replace').read()
    except OSError:
        continue
    if ':' not in text:
        continue
    del htu.BITFIX_SKIPS[:]
    htu.bitfix_groups(text)
    for name, why in htu.BITFIX_SKIPS:
        seen.setdefault((name, why), []).append(os.path.relpath(f, ROOT))
for (name, why), fs in sorted(seen.items()):
    print('%-40s %-40s %d file(s): %s' % (name, why, len(fs), ', '.join(fs[:3]) + (' ...' if len(fs) > 3 else '')))
print('# %d skipped struct(s)' % len(seen), file=sys.stderr)
