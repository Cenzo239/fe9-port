"""ptrstride.py: find pointer arithmetic on pointer-to-pointer types in the host TUs (clang AST).

m2c drafts and hand-written code index game memory through `T **` (`p += 3`, `p + 0x94`,
`p[2]`, `p++`): on the console a pointer is 4 bytes, on the host 8, so the stride doubles
(monkey round 3: fn_80143784 stepped 24 bytes through 12-byte records and its list walk never
met the sentinel). The slot32 / wstruct passes turn many such slots into ptr32<T> (4 bytes),
which is fine; what is left as a raw `T **` is listed here. Each hit is the generated TU line
with its source line (#line), the operator and the type. Host-only arrays of pointers are fine:
review the hits.

  tools/port/ptrstride.py [-j 10] [--only REGEX] > build/ptrstride.txt
"""
import argparse, json, os, re, shlex, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
CC = os.path.join(ROOT, 'build', 'port-gfx', 'compile_commands.json')
GEN = os.path.join(ROOT, 'build', 'port-host', 'tu', 'gen')

LOC = re.compile(r"<(?:([^<>:]+\.(?:cpp|c|h|hpp|inc)):(\d+):\d+|line:(\d+):\d+|col:\d+)")
PP = re.compile(r"'([^']*\*\s*\*)'")


def scan(entry):
    args = shlex.split(entry['command'])
    out = []
    a2 = []
    skip = False
    for x in args:
        if skip:
            skip = False
            continue
        if x == '-o':
            skip = True
            continue
        if x in ('-c',) or x.startswith('-O') or x == '-g':
            continue
        a2.append(x)
    a2 += ['-fsyntax-only', '-Xclang', '-ast-dump', '-fno-color-diagnostics', '-w']
    src = entry['file']
    try:
        p = subprocess.run(a2, capture_output=True, text=True, cwd=entry.get('directory'), timeout=600)
    except Exception as e:
        return [(src, 0, 'ERROR', str(e))]
    cur, line = None, 0
    pend = False
    for l in p.stdout.splitlines():
        m = LOC.search(l)
        if m:
            if m.group(1):
                cur, line = m.group(1), int(m.group(2))
            elif m.group(3):
                line = int(m.group(3))
        if cur is None or not (cur == src or src.endswith('/' + cur + '.cpp')):
            continue   # (after #line the dump names the original source, relative)
        s = l.lstrip(' |`-')
        kind = None
        if pend:
            pend = False
            t = PP.search(s)
            if t and 'ArrayToPointerDecay' not in s:
                out.append((cur, line, 'subscript', t.group(1)))
            continue
        if s.startswith('BinaryOperator') and (s.endswith("'+'") or s.endswith("'-'")):
            t = PP.search(s)
            if t and "'long'" not in s:
                kind = 'binop ' + s.rsplit(' ', 1)[1]
        elif s.startswith('CompoundAssignOperator') and ("'+='" in s or "'-='" in s):
            t = PP.search(s)
            if t:
                kind = 'compound'
        elif s.startswith('UnaryOperator') and "prefix '*'" in s and re.search(r"'[^']*\*\s*\*' lvalue prefix '\*'", s):
            kind = 'deref'   # an 8-byte read / write of a `T **` lvalue through a `T ***`
            t = PP.search(s)
        elif s.startswith('UnaryOperator') and ("'++'" in s or "'--'" in s):
            t = PP.search(s)
            if t:
                kind = 'incdec'
        elif s.startswith('ArraySubscriptExpr'):
            pend = True   # the base is the next line (an lvalue T ** read: 8-byte stride)
        if kind:
            out.append((cur, line, kind, t.group(1)))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-j', type=int, default=10)
    ap.add_argument('--only')
    a = ap.parse_args()
    ents = [e for e in json.load(open(CC)) if e['file'].startswith(GEN)]
    if a.only:
        ents = [e for e in ents if re.search(a.only, e['file'])]
    with ThreadPoolExecutor(a.j) as ex:
        res = list(ex.map(scan, ents))
    seen = set()
    for r in res:
        for f, line, kind, ty in r:
            key = (f, line, kind)
            if key in seen:
                continue
            seen.add(key)
            text = ''
            try:
                text = open(os.path.join(ROOT, f) if not f.startswith('/') else f, encoding='latin-1').read().split('\n')[line - 1].strip()
            except (OSError, IndexError):
                pass
            print('%s:%d\t%s\t%s\t%s' % (f, line, kind, ty, text[:160]))


if __name__ == '__main__':
    sys.exit(main())
