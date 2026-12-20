#!/usr/bin/env python3
"""Drop fake trailing arguments from callee prototypes inside equivalent functions.

  tools/implicit_args.py --json build/match/arity.json
  tools/arg_sweep.py build/match/arity.json [--apply]

For every block-scope prototype `T fn_X(params);` in an equivalent function (docs/EQUIVALENT.tsv,
wip files skipped) that declares more integer parameters than fn_X's asm reads (the arity
from implicit_args.py), the extra trailing integer parameters and the matching arguments of
every call in the function are dropped. Printed: the eqperm score before -> after and, when
not worse, tools/classdiff.py's verdict; --apply writes the OK ones. Drafts declared callees
with made-up arguments to get a value into r4-r10 (fn_800067BC's s16, fn_8009127C's third
argument); without them several equivalents became exact. A worse score means the argument
register is really set by the original (an unused parameter of the real prototype): keep it.
The opposite case (a call passing fewer arguments than the callee reads, the value sitting in
a register) needs the asm: see MATCHING.md "equivalent-to-exact round 3".
"""
import sys, os, re, json, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import classdiff as r3cls  # noqa: E402
ar = json.load(open(sys.argv[1]))
apply = "--apply" in sys.argv
def split(pl):
    out = []; d = 0; cur = ""
    for ch in pl:
        if ch in "([": d += 1
        elif ch in ")]": d -= 1
        if ch == "," and d == 0: out.append(cur); cur = ""
        else: cur += ch
    if cur.strip(): out.append(cur)
    return out
def isfloat(p): return bool(re.match(r"^\s*(const\s+)?(f32|f64|float|double)\b(?!\s*\*)", p))
def call_spans(body, callee):
    for m in re.finditer(r"\b%s\s*\(" % callee, body):
        i = m.end(); d = 1
        while i < len(body) and d:
            if body[i] == "(": d += 1
            elif body[i] == ")": d -= 1
            i += 1
        yield m.end(), i - 1
for l in open("docs/EQUIVALENT.tsv"):
    if l.startswith("#"): continue
    fn, cls, w, sz, src = l.rstrip("\n").split("\t")
    if cls == "unplaced" or "/wip/" in src: continue
    try: t = open(src).read()
    except Exception: continue
    d = eqperm.find_def(t, fn)
    if not d: continue
    a, b = d; body = t[a:b]
    for m in re.finditer(r"(\n\s*(?:extern\s+)?[A-Za-z_][\w \t\*]*?\b)(fn_[0-9A-F]{8})\s*\(([^;{}()]*)\)\s*;", body):
        callee, pl = m.group(2), m.group(3)
        if callee not in ar: continue
        ps = split(pl)
        if not ps or ps == ["void"] or any("..." in p for p in ps): continue
        ints = [k for k, p in enumerate(ps) if not isfloat(p)]
        need = ar[callee][0]
        if len(ints) <= need: continue
        # drop trailing params beyond `need` ints (keep floats before them)
        keep = ints[:need]; drop = set(k for k in ints[need:])
        if any(k < max(keep, default=-1) for k in drop): continue
        newps = [p for k, p in enumerate(ps) if k not in drop]
        nb = body[:m.start(3)] + (", ".join(x.strip() for x in newps) or "void") + body[m.end(3):]
        # calls
        protopos = m.start(2)
        spans = [sp for sp in call_spans(nb, callee) if not (protopos <= sp[0] <= protopos + len(callee) + 2)]
        okc = True
        for s, e in reversed(spans):
            args = split(nb[s:e])
            if len(args) != len(ps):
                okc = False
                break
            nargs = [x.strip() for k, x in enumerate(args) if k not in drop]
            nb = nb[:s] + ", ".join(nargs) + nb[e:]
        if not okc or not spans: continue
        new = t[:a] + nb + t[b:]
        with tempfile.TemporaryDirectory(dir="build/tmp") as td:
            s0 = eqperm.score_fns(eqperm.compile_text(src, t, td), fn)
            s1 = eqperm.score_fns(eqperm.compile_text(src, new, td), fn)
        res = "%s %s %s: %s(%s) -> %d ints; score %s -> %s" % (fn, cls, w, callee, pl, need, s0, s1)
        if s1 <= s0:
            dd = os.path.join(ROOT, "build/match/arg_sweep", fn)
            os.makedirs(dd, exist_ok=True); p = os.path.join(dd, os.path.basename(src)); open(p, "w").write(new)
            ok, lines = r3cls.compare(src, p, fn)
            res += " " + ("OK" if ok else "BAD") + " " + " ; ".join(lines)
            if ok and apply:
                open(src, "w").write(new); t = new; res += " APPLIED"
                d = eqperm.find_def(t, fn); a, b = d; body = t[a:b]
        print(res, flush=True)
