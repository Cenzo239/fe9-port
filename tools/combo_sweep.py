#!/usr/bin/env python3
"""const x fold x pragma-strip (x decl order) combinations for equivalent functions.

  tools/combo_sweep.py [-j N] [--decl] [--only2] [FN ...]

For every read-only symbol (.sdata2/.rodata) the function uses, all declarations of it in the
file become `extern const` (comma lists are split, unlike const_sweep.constify); on top of each
const variant (single symbols, then all) it tries every fold of fold_sweep (with --far), the
fold chain and the pragma_strip removals; --decl climbs the declaration order from the best
one. Round 6: const alone was a no-op or worse for fn_8009A76C / fn_801F0718, the combination
made them exact. Variants go to build/match/combo/<fn>/ (OK/BAD with the classdiff words rule);
nothing is applied. --only2 skips the variants const_sweep.constify already produces.
"""
import sys, os, re, tempfile, concurrent.futures
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
os.chdir(ROOT)
import eqperm, classdiff, const_sweep, fold_sweep, decl_sweep, pragma_strip
fold_sweep.FAR = True
EQ = {"renamed", "regs", "slots", "sched", "remat"}
RO = None
DECL_RE = re.compile(r"\bextern\s+(?!const\b)((?:volatile\s+)?[A-Za-z_]\w*)\s+([^;(){}=]*?)\s*;")
def _name(p):
    m = re.search(r"[A-Za-z_]\w*", p)
    return m.group(0) if m else None
def constify(text, sym):
    def rep(m):
        ty, names = m.group(1), m.group(2)
        parts = [p.strip() for p in names.split(",")]
        if len(parts) < 2 or sym not in [_name(p) for p in parts]:
            return m.group(0)
        keep = [p for p in parts if _name(p) != sym]
        mine = [p for p in parts if _name(p) == sym]
        return "extern %s %s; extern const %s %s;" % (ty, ", ".join(keep), ty, ", ".join(mine))
    text = DECL_RE.sub(rep, text)
    return const_sweep.constify(text, sym)

DECL = "--decl" in sys.argv

def sc(src, t, fn, td):
    d = eqperm.find_def(t, fn)
    if not d: return 9999
    return eqperm.score_fns(eqperm.compile_text(src, t[:d[1]] + "\n", td), fn)

def work(job):
    fn, cls, w, src = job
    os.chdir(ROOT)
    try: t = open(src).read()
    except Exception: return []
    d = eqperm.find_def(t, fn)
    if not d: return []
    body = t[d[0]:d[1]]
    used = sorted(set(re.findall(r"\blbl_[0-9A-F]{8}\b", body)) & RO)
    cands = []
    ONLY2 = "--only2" in sys.argv
    for s in used:
        v = constify(t, s)
        if v != t and not (ONLY2 and v == const_sweep.constify(t, s)): cands.append(("const " + s, v))
    if len(used) > 1:
        v = t; v1 = t
        for s in used: v = constify(v, s); v1 = const_sweep.constify(v1, s)
        if v != t and not (ONLY2 and v == v1): cands.append(("const all", v))
    out = []
    os.makedirs("build/tmp", exist_ok=True)
    with tempfile.TemporaryDirectory(dir="build/tmp") as td:
        s0 = sc(src, t, fn, td)
        best = (s0, None, None)
        base_c = list(cands)
        for cd, ct in base_c:
            for pd, pt in pragma_strip.variants(ct, fn):
                cands.append((cd + "; strip " + pd, pt))
        for cd, ct in cands:
            vs = [(cd, ct)]
            for fd, ft in fold_sweep.variants(ct, fn):
                vs.append((cd + "; fold " + fd, ft))
            n, ch = fold_sweep.chain(ct, fn)
            if n > 1: vs.append((cd + "; chain %d" % n, ch))
            for desc, vt in vs:
                s = sc(src, vt, fn, td)
                if s < best[0]: best = (s, desc, vt)
                if s == 0: break
            if best[0] == 0: break
        if DECL and best[0] > 0 and best[2] is not None:
            r = decl_sweep.climb(best[2], fn, src, td, 12)
            if r and r[1] < best[0]:
                best = (r[1], best[1] + "; decl " + ",".join(r[2]), r[3])
        res = "%s %s %s: %s -> %s (%s)" % (fn, cls, w, s0, best[0], best[1])
        if best[2] is not None and best[0] < s0:
            dd = os.path.join(ROOT, "build/match/combo", fn); os.makedirs(dd, exist_ok=True)
            p = os.path.join(dd, os.path.basename(src)); open(p, "w").write(best[2])
            try: ok, lines = classdiff.compare(src, p, fn)
            except Exception: ok, lines = False, ["compile failed"]
            ok = bool(ok) and fold_sweep.better(lines, fn)
            res += " " + ("OK" if ok else "BAD") + " " + " ; ".join(lines) + " FILE " + p
        return [res]

def _init(ro):
    global RO; RO = ro

if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    jn = 8
    if "-j" in args:
        k = args.index("-j"); jn = int(args[k+1]); del args[k:k+2]
    ro, rw = const_sweep.ro_symbols()
    RO = ro
    jobs = []
    for l in open("docs/EQUIVALENT.tsv"):
        if l.startswith("#"): continue
        p = l.rstrip("\n").split("\t")
        if p[1] not in EQ: continue
        if args and p[0] not in args: continue
        jobs.append((p[0], p[1], p[2], p[4]))
    with concurrent.futures.ProcessPoolExecutor(jn, initializer=_init, initargs=(ro,)) as ex:
        for r in ex.map(work, jobs):
            for x in r: print(x, flush=True)
