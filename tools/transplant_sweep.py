#!/usr/bin/env python3
"""Try every merged copy of an equivalent function in the function's primary file.

  tools/transplant_sweep.py [-j N] [FN ...]

Merged fepor units keep their own copies of many functions, and some copies are closer to the
original than the primary definition (round 5: fn_801959FC's copy in text_80198CA4.c, sched
32 -> 9 words when transplanted). For each function of docs/EQUIVALENT.tsv and each other
non-wip file that defines it, the copy's definition replaces the primary's (only the
definition; helpers the copy needs must already exist in the primary unit, else it fails to
compile and is skipped). A variant counts when classdiff says the function became exact or
kept its class with fewer words; it goes to build/match/transplant/<fn>/.
"""
import sys, os, re, subprocess, tempfile, concurrent.futures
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


def defs(fn, prim):
    r = subprocess.run(["grep", "-rl", "--include=*.c", "--include=*.cpp", fn + "(", "src"], capture_output=True, text=True)
    out = []
    for f in r.stdout.split():
        if os.path.abspath(f) == os.path.abspath(prim) or "/wip/" in f:
            continue
        s = open(f).read()
        d = eqperm.find_def(s, fn)
        if not d or d[1] <= d[0] or ";" in s[d[0]:s.find("{", d[0])]:
            continue
        out.append((f, s[d[0]:d[1]]))
    return out


def work(job):
    fn, cls, w, src = job
    try:
        t = open(src).read()
    except Exception:
        return []
    d = eqperm.find_def(t, fn)
    if not d:
        return []
    a, b = d
    cur = t[a:b]
    seen = {cur}
    out = []
    os.makedirs("build/tmp", exist_ok=True)
    with tempfile.TemporaryDirectory(dir="build/tmp") as td:
        s0 = None
        for f, body in defs(fn, src):
            if body in seen:
                continue
            seen.add(body)
            if s0 is None:
                s0 = eqperm.score_fns(eqperm.compile_text(src, t if DRAFTS else t[:b] + "\n", td), fn)
            s1 = eqperm.score_fns(eqperm.compile_text(src, t[:a] + body + (t[b:] if DRAFTS else "\n"), td), fn)
            res = "%s %s %s: copy %s; score %s -> %s" % (fn, cls, w, f, s0, s1)
            if s1 < (s0 if DRAFTS else 9999):  # drafts: only variants with a better fuzzy score  # the eqperm score and the classifier words can disagree: always classify
                dd = os.path.join(ROOT, ("build/match/draft_transplant" if DRAFTS else "build/match/transplant"), fn)
                os.makedirs(dd, exist_ok=True)
                p = os.path.join(dd, "%s_%s" % (os.path.basename(f).split(".")[0], os.path.basename(src)))
                open(p, "w").write(t[:a] + body + t[b:])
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
