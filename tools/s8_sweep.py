#!/usr/bin/env python3
"""Read signed bytes as s8 lvalues instead of casting a u8 load (equivalent functions).

  tools/s8_sweep.py [--apply] [FN ...]

`(s8)p[k]` and `(s8)*(u8 *)(e)` load the byte unsigned and sign-extend the value
(`lbz r0; extsb rN, r0`); `*(s8 *)(p + k)` loads a signed byte (`lbz rN; extsb rN, rN`, the
value built in its final register), like an s8 struct member (MATCHING.md port-prep round 9).
Each cast site is tried alone, then all of them together; scored with eqperm, checked with
classdiff (exact, or same class with fewer words); --apply writes the best OK variant.
"""
import sys, os, re, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import classdiff  # noqa: E402

apply = "--apply" in sys.argv
only = set(x for x in sys.argv[1:] if not x.startswith("--"))
# (s8)name[idx]   (s8)*(u8 *)(expr)   (s8)M2C_FIELD(x, u8 *, k)
PATS = [
    (re.compile(r"\(s8\)\s*([A-Za-z_][\w.>-]*)\[([^\[\]]+)\]"), lambda m: "*(s8 *)(%s + %s)" % (m.group(1), m.group(2))),
    (re.compile(r"\(s8\)\s*\*\s*\(u8\s*\*\)\s*(\((?:[^()]|\([^()]*\))*\))"), lambda m: "*(s8 *)%s" % m.group(1)),
    (re.compile(r"\(s8\)\s*M2C_FIELD\(([^,()]+),\s*u8\s*\*,\s*([^()]+?)\)"), lambda m: "M2C_FIELD(%s, s8 *, %s)" % (m.group(1), m.group(2))),
]


def better(lines, fn):
    mine = [x for x in lines if x.startswith(fn + " ")]
    if not mine: return False
    m0 = re.findall(r"\('(\w+)', (\d+),", mine[0])
    if len(m0) != 2: return False
    return m0[1][0] == "exact" or (m0[0][0] == m0[1][0] and int(m0[1][1]) < int(m0[0][1]))


def sites(s):
    out = []
    for pat, rep in PATS:
        for m in pat.finditer(s):
            out.append((m.start(), m.end(), rep(m)))
    out.sort()
    res = []; last = -1
    for x in out:
        if x[0] >= last: res.append(x); last = x[1]
    return res


for l in open("docs/EQUIVALENT.tsv"):
    if l.startswith("#"): continue
    fn, cls, w, sz, src = l.rstrip("\n").split("\t")
    if cls == "unplaced" or "/wip/" in src: continue
    if only and fn not in only: continue
    try: t = open(src).read()
    except Exception: continue
    d = eqperm.find_def(t, fn)
    if not d: continue
    a, b = d; s = t[a:b]
    ss = sites(s)
    if not ss: continue
    vars_ = []
    for k, (i, j, r) in enumerate(ss):
        vars_.append(("site %d %s" % (k, r), t[:a] + s[:i] + r + s[j:] + t[b:]))
    if len(ss) > 1:
        ns = s
        for i, j, r in reversed(ss): ns = ns[:i] + r + ns[j:]
        vars_.append(("all %d" % len(ss), t[:a] + ns + t[b:]))
    with tempfile.TemporaryDirectory(dir="build/tmp") as td:
        s0 = eqperm.score_fns(eqperm.compile_text(src, t, td), fn)
        scored = []
        for desc, new in vars_:
            scored.append((eqperm.score_fns(eqperm.compile_text(src, new, td), fn), desc, new))
    scored.sort(key=lambda x: x[0])
    s1, desc, new = scored[0]
    res = "%s %s %s: %d sites, best %s; score %s -> %s" % (fn, cls, w, len(ss), desc, s0, s1)
    if s1 < s0:
        dd = os.path.join(ROOT, "build/match/s8_sweep", fn)
        os.makedirs(dd, exist_ok=True); p = os.path.join(dd, os.path.basename(src)); open(p, "w").write(new)
        try:
            ok, lines = classdiff.compare(src, p, fn)
        except Exception:
            ok, lines = False, ["compile failed"]
        ok = ok and better(lines, fn)
        res += " " + ("OK" if ok else "BAD") + " " + " ; ".join(lines)
        if ok and apply:
            open(src, "w").write(new); res += " APPLIED"
    print(res, flush=True)
