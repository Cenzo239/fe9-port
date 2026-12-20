#!/usr/bin/env python3
"""tools/redecl_def.py fn...: run redecl.py for each function with the parameter list and return
type of its own C definition (`()`/`(void)` declarations get the parameters; `void` declarations
get the defined return type)."""
import glob, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
src = {p: open(p, errors='surrogateescape').read() for p in
       sorted(glob.glob('src/**/*.c', recursive=True) + glob.glob('src/**/*.cpp', recursive=True))}
for g in sys.argv[1:]:
    pat = re.compile(r'^(?:extern\s+"C"\s+)?(?:static\s+|inline\s+)*([A-Za-z_][\w \t\*]*?)[ \t]*\b' + g + r'\s*\(([^;{}()]*)\)\s*\{', re.M)
    d = None
    for p, s in src.items():
        if g not in s:
            continue
        m = pat.search(s)
        if m and not re.search(r'\basm\b', m.group(1)):
            d = m
            break
    if not d:
        print(g, 'no definition')
        continue
    rt = d.group(1).strip()
    ps = d.group(2).strip()
    types = 'void' if ps in ('', 'void') else ', '.join(re.sub(r'\s*\b[A-Za-z_]\w*$', '', x.strip()) or x.strip() for x in ps.split(','))
    n1 = n2 = 0
    if types != 'void':
        a = ['python3', 'tools/redecl.py', g, types] + (['--ret', rt] if rt != 'void' else [])
        n1 = subprocess.run(a, capture_output=True, text=True).stdout.count('\n')
    if rt != 'void':
        n2 = subprocess.run(['python3', 'tools/redecl.py', g, '--voidret', rt], capture_output=True, text=True).stdout.count('\n')
    print(g, '(%s) -> %s: %d param decls, %d void-return decls' % (types, rt, n1, n2))
