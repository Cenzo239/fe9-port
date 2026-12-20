#!/usr/bin/env python3
"""Return the result of a void function's final call where callers use it.

usage: tools/ia_ret.py [fn_F ...] [--all] [--apply]

For a C definition `void fn_F(...) { ...; fn_G(...); }` whose callers read r3/f1 after calling it
(implicit_args RET) and whose every return path in the asm ends in `bl fn_G` (or `b fn_G`)
followed only by epilogue instructions, the definition gets fn_G's return type and the final
statement becomes `return fn_G(...);`. Skips bodies with a bare `return;` or other return paths.
The return type comes from the declaration of fn_G in scope in the file (or its definition).
"""
import glob
import os
import re
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft_triage as dt  # noqa: E402

os.chdir(dt.ROOT)
idx = dt.asm_index()
apply = '--apply' in sys.argv
names = [a for a in sys.argv[1:] if a.startswith('fn_')]
if '--all' in sys.argv:
    out = subprocess.run([sys.executable, 'tools/implicit_args.py'], capture_output=True, text=True).stdout
    names = sorted({l.split()[1] for l in out.splitlines() if l.startswith(' RET ') and ' void ' in l})
EPI = re.compile(r'^(lwz r0, 0x[0-9a-f]+\(r1\)|mtlr r0|addi r1, r1, 0x[0-9a-f]+|lwz r(1[4-9]|2\d|3[01]), -?0x[0-9a-f]+\(r1\)|lmw r\d+, 0x[0-9a-f]+\(r1\)|lfd f(1[4-9]|2\d|3[01]), 0x[0-9a-f]+\(r1\)|psq_l f\d+, .*|nop|blr)$')


def final_call(fn):
    """The callee whose result every return path of fn returns, or None."""
    ins = idx.get(fn, [])
    callee = None
    for k, (pc, i) in enumerate(ins):
        mn = i.split()[0]
        if mn == 'b' and i.split()[-1].startswith('fn_') or mn == 'b' and not i.split()[-1].startswith('.L'):
            g = i.split()[-1]
        elif mn == 'blr':
            j = k - 1
            while j >= 0 and EPI.match(ins[j][1]) and not ins[j][1].startswith('blr'):
                j -= 1
            if j < 0 or not ins[j][1].startswith('bl '):
                return None
            g = ins[j][1].split()[-1]
        else:
            continue
        if callee is None:
            callee = g
        elif callee != g:
            return None
    return callee


def gdef_rt(g):
    pat = re.compile(r'^(?:extern\s+"C"\s+)?(?:static\s+|inline\s+)*([A-Za-z_][\w \t]*?(?:\s*\*+)?)\s*\b' + g + r'\s*\([^;{}]*\)\s*\{', re.M)
    for p, s in src.items():
        if g in s:
            m = pat.search(s)
            if m and not re.search(r'\basm\b', m.group(1)) and m.group(1).strip() != 'void':
                return m.group(1).strip()
    return None


src = {p: open(p, errors='surrogateescape').read() for p in
       sorted(glob.glob('src/**/*.c', recursive=True) + glob.glob('src/**/*.cpp', recursive=True))}
for f in names:
    g = final_call(f)
    if not g:
        print('SKIP %s: not every return path returns one call' % f)
        continue
    for p, s in src.items():
        if f not in s:
            continue
        m = re.search(r'^(?P<pre>(?:extern\s+"C"\s+)?(?:static\s+)?)void(?P<sp>\s+)' + f + r'\s*\((?P<ps>[^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)\s*\{', s, re.M)
        if not m:
            continue
        i, depth = m.end(), 1
        while depth and i < len(s):
            depth += (s[i] == '{') - (s[i] == '}')
            i += 1
        body = s[m.end():i - 1]
        if re.search(r'\breturn\b', body):
            print('SKIP %s %s: body has return statements' % (f, p))
            continue
        lm = re.search(r'(\n[ \t]*)' + g + r'(\s*\((?:[^;]*)\))\s*;\s*$', body)
        if not lm:
            print('SKIP %s %s: last statement is not a call of %s' % (f, p, g))
            continue
        # return type of g: its definition, else a declaration in scope
        rt = gdef_rt(g)
        for scope in (() if rt else (body, s[:m.start()], s)):
            dm = re.search(r'(?:^|[;{}\n])[ \t]*(?:extern\s+(?:"C"\s+)?)?([A-Za-z_][\w \t\*]*?)[ \t\*]*?\b' + g + r'\s*\([^;{}]*\)\s*;', scope)
            dm2 = re.search(r'(?:^|[;{}\n])[ \t]*(?:extern\s+(?:"C"\s+)?)?([A-Za-z_][\w \t]*?(?:\s*\*+)?)\s*\b' + g + r'\s*\([^;{}]*\)\s*;', scope)
            if dm2:
                rt = dm2.group(1).strip()
                break
        if rt is None or rt in ('void', 'M2C_UNK') and False:
            print('SKIP %s %s: no declaration of %s' % (f, p, g))
            continue
        if rt == 'void':
            print('SKIP %s %s: %s is declared void here' % (f, p, g))
            continue
        nb = body[:lm.start()] + lm.group(1) + 'return ' + g + lm.group(2) + ';' + body[lm.end():]
        new = m.group('pre') + rt + (' ' if not rt.endswith('*') else '') + s[m.start() + len(m.group('pre')) + 4 + len(m.group('sp')):m.end()] + nb + '}'
        print('RET %s %s: %s ... return %s(...)' % (f, p, rt, g))
        if apply:
            s = s[:m.start()] + new + s[i:]
            src[p] = s
            open(p, 'w', errors='surrogateescape').write(s)


# --- second mode: functions that return their (untouched) first argument -----------------
if '--this' in sys.argv:
    ns = {'__name__': 'ia', '__file__': os.path.join(dt.ROOT, 'tools/implicit_args.py')}
    code = open(ns['__file__']).read()
    code = code[:code.index('DEF=re.compile')]
    argv = sys.argv
    sys.argv = ['x']
    exec(compile(code, ns['__file__'], 'exec'), ns)
    sys.argv = argv
    for f in names:
        ins = idx.get(f, [])
        blrs = [pc for pc, i in ins if i == 'blr']
        if not blrs or any('r3' not in ns['entry_regs_at'](ins, pc) for pc in blrs):
            continue
        for p, s in src.items():
            if f not in s:
                continue
            m = re.search(r'^(?P<pre>(?:extern\s+"C"\s+)?(?:static\s+)?)void(?P<sp>\s+)' + f + r'\s*\((?P<ps>[^;{}()]*)\)\s*\{', s, re.M)
            if not m:
                continue
            ps = m.group('ps').strip()
            if ps in ('', 'void'):
                print('THIS-SKIP %s %s: returns r3 untouched but has no parameter' % (f, p))
                continue
            first = ps.split(',')[0].strip()
            pm = re.match(r'^(.*?)([A-Za-z_]\w*)$', first)
            ptype, pname = pm.group(1).strip(), pm.group(2)
            i, depth = m.end(), 1
            while depth and i < len(s):
                depth += (s[i] == '{') - (s[i] == '}')
                i += 1
            body = s[m.end():i - 1]
            if re.search(r'\b' + pname + r'\s*(=[^=]|\+\+|--|\+=|-=)', body):
                print('THIS-SKIP %s %s: %s is assigned in the body' % (f, p, pname))
                continue
            nb = re.sub(r'\breturn\s*;', 'return ' + pname + ';', body)
            nb = nb.rstrip() + '\n    return ' + pname + ';\n'
            new = m.group('pre') + ptype + ('' if ptype.endswith('*') else ' ') + f + '(' + m.group('ps') + ') {' + nb + '}'
            print('THIS %s %s: %s ... return %s' % (f, p, ptype, pname))
            if apply:
                s = s[:m.start()] + new + s[i:]
                src[p] = s
                open(p, 'w', errors='surrogateescape').write(s)
