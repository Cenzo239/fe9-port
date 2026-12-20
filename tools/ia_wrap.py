#!/usr/bin/env python3
"""Give parameterless wrapper definitions the parameters they pass on.

usage: tools/ia_wrap.py [fn_F ...] [--apply] [--all]

A wrapper is a definition `T fn_F(void) { [declarations] fn_G(); }` (or `return fn_G();`)
whose original reads argument registers. The new definition takes fn_G's parameters (types
and names from fn_G's C definition), passes them on, and returns fn_G's result when a caller
of fn_F uses it (implicit_args RES) or T is not void. The local declaration of fn_G becomes
fn_G's real prototype. --all takes every DEF/RET of implicit_args.py. Prints what it does;
check the build afterwards.
"""
import glob
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
sys.argv_ = sys.argv
apply = '--apply' in sys.argv
names = [a for a in sys.argv[1:] if a.startswith('fn_')]
src = {p: open(p, errors='surrogateescape').read() for p in
       sorted(glob.glob('src/**/*.c', recursive=True) + glob.glob('src/**/*.cpp', recursive=True))}

# result use and arity from implicit_args (import its globals)
ns = {'__name__': 'ia', '__file__': os.path.join(ROOT, 'tools/implicit_args.py')}
code = open(ns['__file__']).read()
code = code[:code.index("DEF=re.compile")]
sys.argv = ['x']
exec(compile(code, ns['__file__'], 'exec'), ns)
AR, RES = ns['AR'], ns['RES']
if '--all' in sys.argv_:
    out = subprocess.run([sys.executable, 'tools/implicit_args.py'], capture_output=True, text=True).stdout
    names = sorted({l.split()[1] for l in out.splitlines() if l.startswith(' DEF ') or l.startswith(' RET ')})


def gdef(g):
    """(return type, [(type, name)]) from g's C definition."""
    pat = re.compile(r'^(?:extern\s+"C"\s+)?(?:static\s+|inline\s+)*([A-Za-z_][\w \t\*]*?)[ \t]*\b' + g + r'\s*\(([^;{}()]*)\)\s*\{', re.M)
    for p, s in src.items():
        if g not in s:
            continue
        m = pat.search(s)
        if m and not re.search(r'\basm\b', m.group(1)):
            ps = [x.strip() for x in m.group(2).split(',')] if m.group(2).strip() not in ('', 'void') else []
            out = []
            for i, x in enumerate(ps):
                mm = re.match(r'^(.*?)([A-Za-z_]\w*)$', x)
                if not mm or not mm.group(1).strip() or x == '...':
                    return None
                out.append((mm.group(1).strip(), mm.group(2)))
            return m.group(1).strip(), out
    return None


DEF = lambda f: re.compile(r'^(?P<rt>(?:extern\s+"C"\s+)?(?:static\s+|inline\s+)*[A-Za-z_][\w \t\*]*?)(?P<sp>[ \t\*]*)\b' + f + r'\s*\(\s*(?:void)?\s*\)\s*\{', re.M)
for f in names:
    for p, s in src.items():
        if f not in s:
            continue
        for m in DEF(f).finditer(s):
            i, depth = m.end(), 1
            while depth and i < len(s):
                depth += (s[i] == '{') - (s[i] == '}')
                i += 1
            body = s[m.end():i - 1]
            stmts = [x for x in re.split(r';', body) if x.strip()]
            calls = [x for x in stmts if not re.match(r'^\s*(extern\s+)?[A-Za-z_][\w \t\*]*\b\w+\s*\([^()]*\)\s*$', x) or re.match(r'^\s*(return\s+)?fn_[0-9A-F]{8}\s*\(\s*\)\s*$', x)]
            calls = [x for x in calls if not re.match(r'^\s*(extern\s+)?(?!return\b)[A-Za-z_][\w \t\*]*[\s\*]fn_[0-9A-F]{8}\s*\([^()]*\)\s*$', x)]
            if len(calls) != 1:
                print('SKIP %s %s: not a single-call wrapper' % (f, p))
                continue
            cm = re.match(r'^\s*(return\s+)?(fn_[0-9A-F]{8})\s*\(\s*\)\s*$', calls[0])
            if not cm:
                print('SKIP %s %s: body %r' % (f, p, calls[0].strip()[:50]))
                continue
            g = cm.group(2)
            gd = gdef(g)
            if gd is None:
                print('SKIP %s %s: no usable definition of %s' % (f, p, g))
                continue
            grt, gps = gd
            if len(gps) != AR.get(g, (0, 0))[0] + AR.get(g, (0, 0))[1]:
                print('SKIP %s %s: %s has %d C params, asm arity %s' % (f, p, g, len(gps), AR.get(g)))
                continue
            rt = (m.group('rt') + m.group('sp')).strip()
            ret = bool(RES.get(f)) or rt.split()[-1] != 'void' or '*' in rt
            if ret and re.fullmatch(r'(static\s+|inline\s+)*void', rt):
                rt = re.sub(r'void$', grt, rt)
            if ret and grt == 'void':
                print('SKIP %s %s: result used but %s is void' % (f, p, g))
                continue
            params = ', '.join('%s%s%s' % (t, '' if t.endswith('*') else ' ', n) for t, n in gps) or 'void'
            proto = '%s%s%s(%s);' % (grt, '' if grt.endswith('*') else ' ', g, ', '.join(t for t, n in gps) or 'void')
            newbody = body
            newbody = re.sub(r'(?m)^([ \t]*)(?!return\b)(?:extern[ \t]+)?[A-Za-z_][\w \t\*]*?[\s\*]' + g + r'\s*\([^()]*\)\s*;', lambda q: q.group(1) + proto, newbody)
            if proto not in newbody:
                newbody = '\n    ' + proto + newbody
            newbody = re.sub(r'(return\s+)?' + g + r'\s*\(\s*\)', ('return ' if ret else '') + g + '(' + ', '.join(n for t, n in gps) + ')', newbody, count=1)
            new = '%s%s%s(%s) {%s}' % (rt, '' if rt.endswith('*') else ' ', f, params, newbody)
            print('WRAP %s %s: %s' % (f, p, re.sub(r'\s+', ' ', new)[:160]))
            if apply:
                s = s[:m.start()] + new + s[i:]
                src[p] = s
                open(p, 'w', errors='surrogateescape').write(s)
            break
