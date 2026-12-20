#!/usr/bin/env python3
"""Show what is needed to give fn_X its real arguments/result (companion of implicit_args.py).

usage: tools/ia_show.py fn_X [--calls] [--defs] [--ctx N]

Prints the original asm of fn_X, every C definition of it (with body), every declaration, and
for every call (or only no-argument calls `fn_X()` with --calls) the C line plus the caller's
original asm around `bl fn_X` (N instructions before, 3 after).
"""
import glob
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft_triage as dt  # noqa: E402

os.chdir(dt.ROOT)
idx = dt.asm_index()
fn = sys.argv[1]
only_empty = '--calls' in sys.argv
ctx = int(sys.argv[sys.argv.index('--ctx') + 1]) if '--ctx' in sys.argv else 8
FDEF = re.compile(r'^[A-Za-z_][^;{}()=]*?\b(fn_[0-9A-F]{8}|[A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{', re.M)

print('==== asm', fn)
for pc, i in idx.get(fn, [])[:(12 if only_empty else 60)]:
    print('  %08X  %s' % (pc, i))
if len(idx.get(fn, [])) > 60:
    print('  ... (%d instructions)' % len(idx[fn]))
files = sorted(glob.glob('src/**/*.c', recursive=True) + glob.glob('src/**/*.cpp', recursive=True))
for p in files:
    s = open(p, errors='replace').read()
    if fn not in s:
        continue
    defs = [(m.start(), m.group(1)) for m in FDEF.finditer(s)]
    lines = s.split('\n')
    off = 0
    starts = []
    for ln in lines:
        starts.append(off)
        off += len(ln) + 1
    for li, ln in enumerate(lines):
        for m in re.finditer(r'\b' + fn + r'\s*\(', ln):
            pos = starts[li] + m.start()
            encl = None
            for st, name in defs:
                if st <= pos:
                    encl = (st, name)
            stripped = ln.strip()
            is_def = encl and encl[1] == fn and lines[li].startswith(lines[li].lstrip()) and re.match(r'^[A-Za-z_].*\b' + fn + r'\s*\([^;]*\)\s*\{?\s*$', ln) and not ln.rstrip().endswith(';')
            if is_def:
                print('==== DEF %s:%d' % (p, li + 1))
                j = li
                depth = 0
                started = False
                while j < len(lines):
                    print('   ', lines[j])
                    depth += lines[j].count('{') - lines[j].count('}')
                    if '{' in lines[j]:
                        started = True
                    if started and depth <= 0:
                        break
                    j += 1
                continue
            if re.match(r'^\s*(extern\s+("C"\s+)?)?(static\s+)?[\w\s\*]*\b' + fn + r'\s*\([^)]*\)\s*;', ln) and '=' not in ln.split(fn)[0]:
                if not only_empty:
                    print('---- decl %s:%d  %s' % (p, li + 1, stripped))
                continue
            empty = re.match(r'\s*\)', ln[m.end():]) is not None
            if only_empty and not empty:
                continue
            caller = encl[1] if encl else '?'
            print('==== CALL %s:%d in %s%s' % (p, li + 1, caller, '' if empty else ' (has args)'))
            for k in range(max(0, li - 3), min(len(lines), li + 2)):
                print('   %s %s' % ('>' if k == li else ' ', lines[k]))
            ins = idx.get(caller, [])
            for k, (pc, i) in enumerate(ins):
                if i.split()[0] in ('bl', 'b') and i.split()[-1] == fn:
                    print('      asm %s @%08X:' % (caller, pc))
                    for pc2, i2 in ins[max(0, k - ctx): k + 4]:
                        print('        %08X %s %s' % (pc2, '>' if pc2 == pc else ' ', i2))
