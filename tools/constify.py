#!/usr/bin/env python3
"""tools/constify.py [--dry] unit.c...: try pointer-to-const parameters on every function of
a fepor unit that does not match. A parameter declared `const T *` lets MWCC schedule loads
through it ahead of stores (e.g. `lwz r31, 0x40(r3)` before `stw r30, 0x18(r1)` in the
prologue); the parameter is renamed `x_c` and the body gets a plain `T *x = (T *)x_c;` alias. Passes: all pointer parameters, then
each one alone. A change is kept only where the function now matches and nothing that
matched before breaks."""
import sys, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from patch_fepor import find_def, results

def header(code, name):
    d = find_def(code, name)
    if not d:
        return None
    a = d[0]
    b = code.index("{", a)
    return a, b

def constify(code, name, which):
    h = header(code, name)
    if not h:
        return code
    a, b = h
    head = code[a:b]
    m = re.search(r"\b%s\s*\((.*)\)\s*$" % re.escape(name), head, re.S)
    if not m:
        return code
    params = m.group(1).split(",")
    if any("(" in p for p in params):
        return code
    k = 0
    out = []
    decls = []
    for p in params:
        pm = re.match(r"^(\s*)(register\s+)?(.*?\*+\s*)(\w+)\s*$", p, re.S)
        if pm and "const" not in p:
            if which is None or which == k:
                ty, nm = pm.group(3), pm.group(4)
                p = "%sconst %s%s_c" % (pm.group(1), ty, nm)
                decls.append(" %s%s = (%s)%s_c;" % (ty, nm, ty.strip(), nm))
            k += 1
        out.append(p)
    if not decls:
        return code
    newhead = head[:m.start(1)] + ",".join(out) + head[m.end(1):]
    return code[:a] + newhead + "{" + "".join(decls) + code[b + 1:]

def attempt(path, code, names, which):
    new = code
    for n in names:
        new = constify(new, n, which)
    if new == code:
        return []
    open(path, "w").write(new)
    ok, out = results(path)
    open(path, "w").write(code)
    if "COMPILE FAILED" in out:
        if len(names) == 1:
            return []
        h = len(names) // 2
        return attempt(path, code, names[:h], which) + attempt(path, code, names[h:], which)
    return [n for n in names if n in ok]

dry = "--dry" in sys.argv
for path in [a for a in sys.argv[1:] if not a.startswith("--")]:
    code = open(path).read()
    base_ok, out = results(path)
    bad = [b for b in dict.fromkeys(re.findall(r"^  DIFF (\S+): ", out, re.M)) if b not in base_ok]
    good = {}
    for which in (None, 0, 1, 2, 3):
        rest = [b for b in bad if b not in good]
        if not rest:
            break
        for n in attempt(path, code, rest, which):
            good[n] = which
    if not good:
        print(os.path.basename(path), "0 of", len(bad)); continue
    new = code
    for n, w in good.items():
        new = constify(new, n, w)
    open(path, "w").write(new)
    ok, out = results(path)
    lost = base_ok - ok
    if "COMPILE FAILED" in out or lost or dry:
        open(path, "w").write(code)
        print(os.path.basename(path), "would fix" if dry and not lost else "reverted", sorted(good), sorted(lost)[:5])
    else:
        print(os.path.basename(path), "+%d of %d" % (len(ok - base_ok), len(bad)), sorted(ok - base_ok))
