#!/usr/bin/env python3
"""Fold `g(args); ... f();` into `f(g(args))` where the original passes g's result to f.

usage: tools/ia_chain.py fn_F... [--apply]

For every call `fn_F()` (no arguments) in src/, find the enclosing C function, look at the
statement just before it: when it is a bare call statement `fn_G(...);` and in the original
asm of the enclosing function every `bl fn_F` is preceded by `bl fn_G` with no write to r3
in between, the call becomes `fn_F(fn_G(...))` and the `fn_G(...);` statement is removed.
Prints each site and what it did. Declarations are not touched: a `void fn_G(...)` in scope
must become non-void, and casts may be needed (the build reports both).
"""
import glob
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft_triage as dt  # noqa: E402

os.chdir(dt.ROOT)
idx = dt.asm_index()
FS = [a for a in sys.argv[1:] if a.startswith('fn_')]
apply = '--apply' in sys.argv
REGS = re.compile(r'\b(r\d+|f\d+)\b')
_ns = {'__name__': 'ia', '__file__': os.path.join(dt.ROOT, 'tools/implicit_args.py')}
_code = open(_ns['__file__']).read()
_code = _code[:_code.index('DEF=re.compile')]
_argv = sys.argv
sys.argv = ['x']
exec(compile(_code, _ns['__file__'], 'exec'), _ns)
sys.argv = _argv
AR = _ns['AR']
FDEF = re.compile(r'^[A-Za-z_][^;{}()=]*?\b(fn_[0-9A-F]{8}|[A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{', re.M)


def writes_r3(i):
    mn, _, ops = i.partition(' ')
    regs = REGS.findall(ops)
    if mn.startswith('st') or mn.startswith('cmp') or mn.startswith('b') and mn not in ('bl', 'bctrl'):
        return False
    if mn in ('bl', 'bctrl'):
        return True
    return bool(regs) and regs[0] == 'r3'


def run(F):
    def prev_writer(caller):
        """For each bl F in caller: the instruction that last wrote r3 before it (linear)."""
        ins = idx.get(caller, [])
        out = []
        for k, (pc, i) in enumerate(ins):
            if i.split()[0] == 'bl' and i.split()[-1] == F:
                j = k - 1
                while j >= 0 and not writes_r3(ins[j][1]):
                    if ins[j][1].startswith('b') and not ins[j][1].startswith('bl'):
                        j = -2
                        break
                    j -= 1
                out.append(ins[j][1] if j >= 0 else ('ENTRY' if j == -1 else None))
        return out

    def entry_args(caller, n):
        """True when, before every bl F in caller, r3..r(2+n) still hold the caller's arguments
        (straight-line code from the entry, no writes, no calls)."""
        ins = idx.get(caller, [])
        regs = ['r%d' % (3 + k) for k in range(n)]
        sites = 0
        for k, (pc, i) in enumerate(ins):
            if i.split()[0] == 'bl' and i.split()[-1] == F:
                sites += 1
                if not set(regs) <= _ns['entry_regs_at'](ins, pc):
                    return False
        return sites > 0


    for p in sorted(glob.glob('src/**/*.c', recursive=True) + glob.glob('src/**/*.cpp', recursive=True)):
        s = open(p, errors='surrogateescape').read()
        if F + '()' not in s.replace(F + ' ()', F + '()'):
            continue
        changed = False
        while True:
            done = False
            for m in re.finditer(r'\b' + F + r'\s*\(\s*\)', s):
                line_start = s.rfind('\n', 0, m.start()) + 1
                line = s[line_start:s.find('\n', m.end())]
                if re.match(r'^\s*(extern\s+("C"\s+)?)?[\w\s\*]+\b' + F + r'\s*\(\s*\)\s*;', line):
                    continue
                encl = None
                for d in FDEF.finditer(s, 0, m.start()):
                    encl = d.group(1)
                hdr = re.search(r'\b' + encl + r'\s*\(([^;{}()]*)\)\s*\{', s) if encl else None
                n = AR.get(F, (0, 0))
                if hdr and n[1] == 0 and n[0] > 0 and entry_args(encl, n[0]):
                    ps = [x.strip() for x in hdr.group(1).split(',')] if hdr.group(1).strip() not in ('', 'void') else []
                    names = [re.match(r'.*?([A-Za-z_]\w*)$', x).group(1) for x in ps]
                    if len(names) >= n[0] and not any('f32' in x or 'f64' in x or 'float' in x or 'double' in x for x in ps[:n[0]]):
                        print('PASS %s in %s: %s(%s)' % (p, encl, F, ', '.join(names[:n[0]])))
                        s = s[:m.start()] + F + '(' + ', '.join(names[:n[0]]) + ')' + s[m.end():]
                        changed = done = True
                        break
                    print('SKIP %s in %s: args are the caller\'s own, caller has params %r' % (p, encl, ps))
                    continue
                # statement before: text between previous ';' / '{' / '}' and the statement holding F
                st_start = max(s.rfind(';', 0, m.start()), s.rfind('{', 0, m.start()), s.rfind('}', 0, m.start())) + 1
                prev_end = st_start - 1
                if s[prev_end] != ';':
                    continue
                ps = max(s.rfind(';', 0, prev_end), s.rfind('{', 0, prev_end), s.rfind('}', 0, prev_end)) + 1
                prev = s[ps:prev_end]
                pm = re.fullmatch(r'(\s*(?:[A-Za-z_]\w*:\s*)?)(?:([A-Za-z_]\w*)\s*=\s*(?:\([^()]*\)\s*)?)?(fn_[0-9A-F]{8}|[A-Za-z_]\w*)(\s*\((?:[^;]*)\))\s*', prev)
                if not pm:
                    print('SKIP %s in %s: previous statement is not a call: %r' % (p, encl, prev.strip()[:60]))
                    continue
                VAR, G = pm.group(2), pm.group(3)
                pw = prev_writer(encl)
                if not pw or any(w is None or not (w.startswith('bl ') and w.split()[-1] == G) for w in pw):
                    print('SKIP %s in %s: r3 before bl %s is %s, not bl %s' % (p, encl, F, pw, G))
                    continue
                if VAR:
                    call = VAR
                    body = s
                else:
                    call = G + pm.group(4)
                    lead = pm.group(1)
                    keep = lead.rstrip(' \t') if lead.strip() == '' else lead.rstrip()
                    if lead.strip():
                        # keep a label: 'loop: g(x);' -> 'loop:'
                        new = s[:ps] + keep + ';'
                    else:
                        new = s[:ps] + (keep if '\n' in lead else '')
                        prev_end_cut = prev_end + 1
                    body = new + s[prev_end + 1:]
                # rebuild with the F call filled in (offsets shifted by removed text)
                shift = len(s) - len(body)
                mm_start, mm_end = m.start() - shift, m.end() - shift
                body = body[:mm_start] + F + '(' + call + ')' + body[mm_end:]
                body = re.sub(r'\n[ \t]*\n([ \t]*)(?=\S)', lambda q: '\n' + q.group(1), body, count=0) if False else body
                print('CHAIN %s in %s: %s(%s)%s' % (p, encl, F, call, ' [var]' if VAR else ''))
                s = body
                changed = done = True
                break
            if not done:
                break
        if changed and apply:
            # drop lines left empty by the removal
            s = re.sub(r'\n[ \t]*\n(?=[ \t]*[^\n]*\b' + F + r'\()', '\n', s)
            s = re.sub(r'^([A-Za-z_]\w*):;\n', r'\1:\n', s, flags=re.M)
            open(p, 'w', errors='surrogateescape').write(s)


for F in FS:
    run(F)
