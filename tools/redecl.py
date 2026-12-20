#!/usr/bin/env python3
"""Give the `()` / `(void)` declarations of a function its real parameter list (and return type).

usage: tools/redecl.py fn_X 'PARAMS' [--ret TYPE] [--dry]
       tools/redecl.py fn_X --voidret TYPE [--dry]   (only: `void fn_X(any params);` -> `TYPE fn_X(...)`)

Rewrites every declaration line of fn_X under src/ whose parameter list is empty or `void`
(file scope or block scope, `extern`, `extern "C"`, `static` included; definitions and calls
are left alone) to `fn_X(PARAMS)`. With --ret, a declared return type of `void` or `M2C_UNK`
becomes TYPE (other return types are kept: they can change code at the call sites).
Prints the files changed. Calls `fn_X()` still need their arguments by hand.
--any rewrites every declaration's parameter list, not only empty ones (for definitions that
gained parameters; parameter lists with parentheses, e.g. function pointers, are left alone);
--fewer (with --any) only rewrites declarations with fewer parameters than PARAMS (keeps
declarations that already have the full count, e.g. C++ ones taking `const String &`);
--skip-wip leaves wip/ drafts alone (their unprototyped m2c declarations may pass ints for
pointers).
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
fn, params = sys.argv[1], sys.argv[2]
voidret = sys.argv[sys.argv.index('--voidret') + 1] if '--voidret' in sys.argv else None
ret = sys.argv[sys.argv.index('--ret') + 1] if '--ret' in sys.argv else None
dry = '--dry' in sys.argv
anyp = '--any' in sys.argv
skipwip = '--skip-wip' in sys.argv
fewer = '--fewer' in sys.argv


def nparams(pl):
    pl = pl.strip().strip('()').strip()
    return 0 if pl in ('', 'void') else pl.count(',') + 1
PL = r'\([^;{}()]*\)' if anyp else r'\([ \t]*(?:void)?[ \t]*\)'
pat = re.compile(r'(?P<pre>(?:^|(?<=[;{}]))[ \t]*(?:extern[ \t]+(?:"C"[ \t]+)?)?(?:static[ \t]+)?)'
                 r'(?P<type>[A-Za-z_][\w \t\*]*?)(?P<sp>[ \t\*]*)\b' + fn + r'[ \t]*' + PL + r'(?P<end>[ \t]*;)', re.M)
if voidret:
    pat = re.compile(r'(?P<pre>(?:^|(?<=[;{}]))[ \t]*(?:extern[ \t]+(?:"C"[ \t]+)?)?(?:static[ \t]+)?)'
                     r'void[ \t]+' + fn + r'(?P<rest>[ \t]*\([^;{}()]*\)[ \t]*;)', re.M)
for p in sorted(glob.glob('src/**/*.c', recursive=True) + glob.glob('src/**/*.cpp', recursive=True)):
    if skipwip and '/wip/' in p:
        continue
    s = open(p, errors='surrogateescape').read()
    if fn not in s:
        continue

    def rep(m):
        t = m.group('type')
        sp = m.group('sp')
        if re.search(r'\b(return|else|do|case|goto|sizeof)\b|=', t):
            return m.group(0)
        if fewer and nparams(m.group(0)[m.group(0).index(fn) + len(fn):].rsplit(')', 1)[0] + ')') >= nparams(params):
            return m.group(0)
        if ret is not None and re.fullmatch(r'\s*(void|M2C_UNK)\s*', t + sp.replace('*', '')) and '*' not in sp:
            t, sp = ret.rstrip('* '), (' ' + '*' * ret.count('*') if '*' in ret else ' ')
        return m.group('pre') + t + sp + fn + '(' + params + ')' + m.group('end')
    if voidret:
        n = pat.sub(lambda m: m.group('pre') + voidret + ('' if voidret.endswith('*') else ' ') + fn + m.group('rest'), s)
    else:
        n = pat.sub(rep, s)
    if n != s:
        print(p)
        if not dry:
            open(p, 'w', errors='surrogateescape').write(n)
