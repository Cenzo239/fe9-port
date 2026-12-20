#!/usr/bin/env python3
"""Pairs of small source changes for equivalent functions (exact results only).

  tools/pair_sweep.py [-j N] [--max-words W] [--max-singles K] [FN ...]

Round 7 found two functions that needed two changes at once, where neither change alone lowered
the score: fn_80089F00 (store order AND an implicit float-to-u16 conversion instead of `(s32)`)
and fn_802590E0 (two loads swapped AND declarations moved). The greedy sweeps (decl_sweep,
fold_sweep, eqperm perm) only keep a step that helps by itself. This tool lists single edits of
the definition, scores each one, then tries every pair of them:
  - swap two adjacent simple statements (one per line, no control flow, outside the declarations,
    not both with a call)
  - one integer cast in front of a parenthesised expression dropped or made `(s32)` (round 7: the
    cast type of a float-to-int conversion changes the schedule; fn_80089F00 wanted none,
    fn_801C1AC8 / fn_801C1C64 wanted `(s32)` where the drafts had `(s16)`)
  - move one top-level declaration to the front or the back (decl_sweep's parser)
  - `x op= y` <-> `x = x op y`
A statement swap can change the meaning, so only a byte-exact result counts (eqperm score 0
proves itself). From the best pair, single edits are added greedily while they help. The
result is written to build/match/pair_sweep/<fn>/ and never applied.
"""
import concurrent.futures
import itertools
import os
import re
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import decl_sweep as ds  # noqa: E402
import fnrows  # noqa: E402

CALL = re.compile(r"\b(?!if\b|while\b|for\b|switch\b|return\b|sizeof\b)[A-Za-z_]\w*\s*\(")
CAST = re.compile(r"\((?:s8|u8|s16|u16|s32|u32|int|long)\)\s*(?=\()")
COMPOUND = re.compile(r"^(\s*)([A-Za-z_][\w.\->\[\]]*)\s*([-+*/|&^]|<<|>>)=\s*([^;]+);\s*$")
EXPAND = re.compile(r"^(\s*)([A-Za-z_][\w.\->\[\]]*)\s*=\s*\2\s*([-+*/|&^]|<<|>>)\s*([^;]+);\s*$")


def move_decl(b, nm, where):
    """Move the top-level declaration of nm (relative to the current order of b)."""
    try:
        pre, order, rest = ds.parse(b)
    except Exception:
        return None
    idx = [i for i, (k, _) in enumerate(order) if k == "decl"]
    decls = [order[i] for i in idx]
    pos = [j for j, d in enumerate(decls) if d[1][2] == nm]
    if not pos:
        return None
    j = pos[0]
    new = list(decls)
    e = new.pop(j)
    tgt = {"front": 0, "back": len(new), "up": j - 1, "down": j + 1}[where]
    if tgt < 0 or tgt > len(new) or tgt == j:
        return None
    new.insert(tgt, e)
    o = list(order)
    for i, d in zip(idx, new):
        o[i] = d
    return ds.render(pre, o, rest)


def edits(body):
    """List of (description, function(body) -> body) single edits."""
    out = []
    try:
        pre, order, rest = ds.parse(body)
        head = ds.render(pre, order, "")
    except Exception:
        pre, order, rest, head = None, None, None, None
    if head is not None:
        body = head + rest
        # declaration moves (on the split form; the split itself is a no-op for the compiler)
        names = [x[2] for k, x in order if k == "decl"]
        for nm in names:
            for where in ("front", "back", "up", "down"):
                out.append(("decl %s %s" % (nm, where), lambda b, nm=nm, where=where: move_decl(b, nm, where)))
        start = len(head)
    else:
        start = body.find("{") + 1
    lines = body[start:].split("\n")
    ok = [bool(ds.SIMPLE.match(l)) and not ds.CTRL.search(l) and not ds.LINE.match(l) for l in lines]
    for i in range(len(lines) - 1):
        if ok[i] and ok[i + 1] and lines[i].strip() != lines[i + 1].strip() and not (
                CALL.search(lines[i]) and CALL.search(lines[i + 1])):
            def sw(b, i=i):
                ls = b[start:].split("\n")
                if len(ls) != len(lines) or ls[i] != lines[i]:
                    return None
                ls[i], ls[i + 1] = ls[i + 1], ls[i]
                return b[:start] + "\n".join(ls)
            out.append(("swap %d %s|%s" % (i, lines[i].strip()[:25], lines[i + 1].strip()[:25]), sw))
    for k, m in enumerate(CAST.finditer(body)):
        for rep in ("", "(s32)"):
            if rep == m.group(0).strip():
                continue
            def dc(b, k=k, rep=rep):
                ms = list(CAST.finditer(b))
                if k >= len(ms):
                    return None
                m = ms[k]
                return b[:m.start()] + rep + b[m.end():]
            out.append(("cast %d %s->%s" % (k, m.group(0).strip(), rep or "none"), dc))
    bl = body.split("\n")
    for i, l in enumerate(bl):
        m = COMPOUND.match(l)
        n = EXPAND.match(l)
        if m:
            r = "%s%s = %s %s %s;" % (m.group(1), m.group(2), m.group(2), m.group(3), m.group(4))
        elif n:
            r = "%s%s %s= %s;" % (n.group(1), n.group(2), n.group(3), n.group(4))
        else:
            continue
        def cp(b, l=l, r=r):
            return b.replace(l, r, 1) if l in b else None
        out.append(("compound %d" % i, cp))
    return body, out


def work(job):
    fn, cls, w, src, maxs = job
    try:
        t = open(src).read()
    except Exception:
        return ["%s: unreadable" % fn]
    d = eqperm.find_def(t, fn)
    if not d:
        return ["%s: no definition" % fn]
    a, b = d
    body = t[a:b]
    body0 = body
    body, es = edits(body)
    os.makedirs("build/tmp", exist_ok=True)
    with tempfile.TemporaryDirectory(dir="build/tmp") as td:
        sc = lambda nb: eqperm.score_fns(eqperm.compile_text(src, t[:a] + nb + "\n", td), fn)
        s0 = sc(body0)
        singles = []
        for desc, f in es:
            nb = f(body)
            if nb is None or nb == body:
                continue
            s = sc(nb)
            if s >= 9999:
                continue
            singles.append((s, desc, f, nb))
            if s == 0:
                return [save(fn, src, t, a, b, nb, "%s %s %s: score %d -> 0 (%s)" % (fn, cls, w, s0, desc))]
        singles.sort(key=lambda x: x[0])
        singles = singles[:maxs]
        best = (s0, "", body)
        for (s1, d1, f1, b1), (s2, d2, f2, b2) in itertools.combinations(singles, 2):
            nb = f2(b1)
            if nb is None or nb == b1 or nb == body:
                continue
            s = sc(nb)
            if s < best[0]:
                best = (s, d1 + " + " + d2, nb)
            if s == 0:
                return [save(fn, src, t, a, b, nb, "%s %s %s: score %d -> 0 (%s + %s)" % (fn, cls, w, s0, d1, d2))]
        # then greedy single edits on top of the best pair
        for _ in range(4):
            if best[0] >= min([s0] + [x[0] for x in singles]):
                break
            step = None
            for s1, d1, f1, b1 in singles:
                nb = f1(best[2])
                if nb is None or nb == best[2]:
                    continue
                s = sc(nb)
                if s < best[0] and (step is None or s < step[0]):
                    step = (s, best[1] + " + " + d1, nb)
            if step is None:
                break
            best = step
            if best[0] == 0:
                return [save(fn, src, t, a, b, best[2], "%s %s %s: score %d -> 0 (%s)" % (fn, cls, w, s0, best[1]))]
    return ["%s %s %s: score %d, %d singles, best pair %d (%s)" % (fn, cls, w, s0, len(singles), best[0], best[1])]


def save(fn, src, t, a, b, nb, msg):
    dd = os.path.join(ROOT, "build/match/pair_sweep", fn)
    os.makedirs(dd, exist_ok=True)
    p = os.path.join(dd, os.path.basename(src))
    open(p, "w").write(t[:a] + nb + t[b:])
    return msg + " EXACT FILE " + p


if __name__ == "__main__":
    args = sys.argv[1:]
    jn, maxw, maxs = 8, 10 ** 9, 40
    if "-j" in args:
        k = args.index("-j"); jn = int(args[k + 1]); del args[k:k + 2]
    if "--max-words" in args:
        k = args.index("--max-words"); maxw = int(args[k + 1]); del args[k:k + 2]
    if "--max-singles" in args:
        k = args.index("--max-singles"); maxs = int(args[k + 1]); del args[k:k + 2]
    only = set(args)
    jobs = []
    for fn, cls, w, sz, src in fnrows.rows():
        if only and fn not in only:
            continue
        if w.isdigit() and int(w) > maxw:
            continue
        jobs.append((fn, cls, w, src, maxs))
    with concurrent.futures.ProcessPoolExecutor(jn) as ex:
        for out in ex.map(work, jobs):
            for r in out:
                print(r, flush=True)
