#!/usr/bin/env python3
"""Try other integer types for the top-level locals of equivalent functions.

  tools/type_sweep.py [-j N] [FN ...]

For each local declared without an initialiser at the start of the body (decl_sweep's parser)
with a plain integer type (s8 u8 s16 u16 s32 u32 int; no pointers or arrays), every other of
those types is tried alone. The variant must pass classdiff (exact, or the same class with
fewer words: a narrowing that changes the program shows up as an instruction difference);
it goes to build/match/type_sweep/<fn>/.
"""
import sys, os, re, tempfile, concurrent.futures
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import classdiff  # noqa: E402
import fnrows  # noqa: E402
DRAFTS = "--drafts" in sys.argv  # drafts of build/c_coverage.json, scored by objdiff fuzzy
if DRAFTS:
    fnrows.use_fuzzy(eqperm)
import decl_sweep  # noqa: E402

INTS = ("s8", "u8", "s16", "u16", "s32", "u32", "int")


def variants(t, fn):
    df = eqperm.find_def(t, fn)
    if not df:
        return
    a, b = df
    body = t[a:b]
    try:
        pre, order, rest = decl_sweep.parse(body)
    except Exception:
        return
    head = body[:len(body) - len(rest)]
    for i, (k, x) in enumerate(order):
        if k != "decl":
            continue
        ind, ty, d = x
        base = ty.replace("register", "").strip()
        if base not in INTS or not re.fullmatch(r"[A-Za-z_]\w*", d):
            continue
        for nt in INTS:
            if nt == base:
                continue
            # rewrite only this declarator: split it off its line
            m = None
            for mm in re.finditer(r"^([ \t]*)" + re.escape(ty) + r"\s+([^;(){}=]+?);[ \t]*\n", head, re.M):
                parts = [p.strip() for p in mm.group(2).split(",")]
                if d in parts:
                    m = mm
                    break
            if not m:
                continue
            parts = [p.strip() for p in m.group(2).split(",")]
            parts.remove(d)
            ntxt = "%s%s %s;\n" % (m.group(1), ty.replace(base, nt), d)
            if parts:
                ntxt = "%s%s %s;\n" % (m.group(1), ty, ", ".join(parts)) + ntxt
            nh = head[:m.start()] + ntxt + head[m.end():]
            yield "%s %s -> %s" % (d, base, nt), t[:a] + nh + rest + t[b:]


def work(job):
    fn, cls, w, src = job
    try:
        t = open(src).read()
    except Exception:
        return []
    vs = list(variants(t, fn))
    if not vs:
        return []
    out = []
    os.makedirs("build/tmp", exist_ok=True)
    with tempfile.TemporaryDirectory(dir="build/tmp") as td:
        cut = (lambda x: x) if DRAFTS else (lambda x: x[:eqperm.find_def(x, fn)[1]] + "\n")
        s0 = eqperm.score_fns(eqperm.compile_text(src, cut(t), td), fn)
        for k, (desc, new) in enumerate(vs):
            s1 = eqperm.score_fns(eqperm.compile_text(src, cut(new), td), fn)
            if s1 >= s0:
                continue
            res = "%s %s %s: %s; score %s -> %s" % (fn, cls, w, desc, s0, s1)
            dd = os.path.join(ROOT, ("build/match/draft_type" if DRAFTS else "build/match/type_sweep"), fn)
            os.makedirs(dd, exist_ok=True)
            p = os.path.join(dd, "%d_%s" % (k, os.path.basename(src)))
            open(p, "w").write(new)
            try:
                ok, lines = classdiff.compare(src, p, fn)
            except Exception:
                ok, lines = False, ["compile failed"]
            ok = bool(ok) and (fnrows.better if DRAFTS else decl_sweep.better)(lines, fn)
            res += " " + ("OK" if ok else "BAD") + " " + " ; ".join(lines) + " FILE " + p
            out.append(res)
    return out


if __name__ == "__main__":
    args = sys.argv[1:]
    jn = 8
    if "-j" in args:
        k = args.index("-j"); jn = int(args[k + 1]); del args[k:k + 2]
    only = set(x for x in args if not x.startswith("--"))
    jobs = []
    for fn, cls, w, sz, src in fnrows.rows():
        if cls == "unplaced" or "/wip/" in src:
            continue
        if only and fn not in only:
            continue
        jobs.append((fn, cls, w, src))
    with concurrent.futures.ProcessPoolExecutor(jn) as ex:
        for out in ex.map(work, jobs):
            for r in out:
                print(r, flush=True)
