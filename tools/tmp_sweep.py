#!/usr/bin/env python3
"""Fold call results kept in temporaries back into the call that uses them (equivalent functions).

  tools/tmp_sweep.py [--apply] [FN ...]

m2c writes `t = fn_A(x); fn_B(..., fn_C(y), t, ...);` where the original source had
`fn_B(..., fn_C(y), fn_A(x), ...)`: MWCC evaluates call arguments right to left, so the
calls come out in the same order, but the temporary changes the register allocation
(fn_80091518 and its four siblings: the result of fn_8001D2C8 was coalesced with the
parameter's register). For each statement `v = <expression with a call>;` whose variable is
used exactly once afterwards, inside the next statement, the expression is substituted
there and the assignment removed (the declaration stays); then all of them at once. Scored with eqperm, checked with
classdiff (the function must become exact or keep its class with fewer words); --apply writes.
"""
import sys, os, re, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import classdiff  # noqa: E402

apply = "--apply" in sys.argv
only = set(x for x in sys.argv[1:] if not x.startswith("--"))
STMT = re.compile(r"\n([ \t]*)([A-Za-z_]\w*)\s*=\s*([^;{}]*\b\w+\s*\([^;{}]*\))\s*;[ \t]*(?=\n)")


def variants(t, fn):
    d = eqperm.find_def(t, fn)
    if not d: return
    a, b = d; s = t[a:b]
    for m in STMT.finditer(s):
        v, expr = m.group(2), m.group(3)
        if v in ("return",): continue
        rest = s[m.end():]
        # the next statement: up to the next ';' at depth 0 that is not inside parentheses
        nm = re.match(r"\s*([^;{}]*;)", rest)
        if not nm: continue
        nxt = nm.group(1)
        if len(re.findall(r"\b%s\b" % re.escape(v), nxt)) != 1: continue
        after = rest[nm.end():]
        if re.search(r"\b%s\b" % re.escape(v), after): continue
        if re.search(r"\b%s\b" % re.escape(v), expr): continue
        # v must be used as a whole argument / operand, not assigned
        um = re.search(r"\b%s\b" % re.escape(v), nxt)
        pre_c = nxt[:um.start()].rstrip()[-1:] if nxt[:um.start()].strip() else ""
        post_c = nxt[um.end():].lstrip()[:1]
        if not ((pre_c in ("(", ",") and post_c in (")", ",")) or (pre_c == "=" and post_c == ";" and not re.search(r"[-+*/%&|^<>!]=\s*$", nxt[:um.start()]))):
            continue
        newnxt = nxt[:um.start()] + expr + nxt[um.end():]
        ns = s[:m.start()] + "\n" + m.group(1) + rest[:nm.start(1)].lstrip(" \t\n") + newnxt + rest[nm.end():]
        # keep the original leading whitespace of the next statement
        ns = s[:m.start()] + rest[:nm.start(1)] + newnxt + rest[nm.end():]
        yield "%s = %s -> into next" % (v, " ".join(expr.split())[:60]), t[:a] + ns + t[b:]


def chain(t, fn):
    """Fold every foldable temporary, again and again (t1 = f(); t2 = g(); h(t2, t1) -> h(g(), f()))."""
    n = 0
    while n < 12:
        nxt = next(variants(t, fn), None)
        if not nxt: break
        t = nxt[1]; n += 1
    return n, t


def better(lines, fn):
    mine = [x for x in lines if x.startswith(fn + " ")]
    if not mine: return False
    m0 = re.findall(r"\('(\w+)', (\d+),", mine[0])
    if len(m0) != 2: return False
    return m0[1][0] == "exact" or (m0[0][0] == m0[1][0] and int(m0[1][1]) < int(m0[0][1]))


for l in open("docs/EQUIVALENT.tsv"):
    if l.startswith("#"): continue
    fn, cls, w, sz, src = l.rstrip("\n").split("\t")
    if cls == "unplaced" or "/wip/" in src: continue
    if only and fn not in only: continue
    try: t = open(src).read()
    except Exception: continue
    vs = list(variants(t, fn))
    if len(vs) > 1:
        n, ct = chain(t, fn)
        if n > 1: vs.append(("all %d folds" % n, ct))
    for desc, new in vs:
        with tempfile.TemporaryDirectory(dir="build/tmp") as td:
            s0 = eqperm.score_fns(eqperm.compile_text(src, t, td), fn)
            s1 = eqperm.score_fns(eqperm.compile_text(src, new, td), fn)
        res = "%s %s %s: %s; score %s -> %s" % (fn, cls, w, desc, s0, s1)
        if s1 < s0:
            dd = os.path.join(ROOT, "build/match/tmp_sweep", fn)
            os.makedirs(dd, exist_ok=True); p = os.path.join(dd, os.path.basename(src)); open(p, "w").write(new)
            try:
                ok, lines = classdiff.compare(src, p, fn)
            except Exception:
                ok, lines = False, ["compile failed"]
            ok = ok and better(lines, fn)
            res += " " + ("OK" if ok else "BAD") + " " + " ; ".join(lines)
            if ok and apply:
                open(src, "w").write(new); t = new; res += " APPLIED"
        print(res, flush=True)
        if res.endswith("APPLIED"): break  # later variants were built from the old text
