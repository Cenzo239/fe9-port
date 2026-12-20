#!/usr/bin/env python3
"""Try one regex substitution inside the definition of every equivalent function.

  tools/sub_sweep.py [-j N] [--each] PATTERN REPLACEMENT [FN ...]

PATTERN / REPLACEMENT are Python re.sub arguments, applied to the function's text only. With
--each every match is also tried alone (besides all matches together). A variant counts when
classdiff says the function became exact or kept its class with fewer words and nothing else
in the unit got worse; it goes to build/match/sub_sweep/<fn>/. Example: drop `register`:
  tools/sub_sweep.py --each '\\bregister\\s+' ''
"""
import sys, os, re, tempfile, concurrent.futures
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import classdiff  # noqa: E402
import decl_sweep  # noqa: E402


def work(job):
    fn, cls, w, src, pat, rep, each = job
    try:
        t = open(src).read()
    except Exception:
        return []
    d = eqperm.find_def(t, fn)
    if not d:
        return []
    a, b = d
    body = t[a:b]
    ms = list(re.finditer(pat, body))
    if not ms:
        return []
    vs = [("all %d" % len(ms), re.sub(pat, rep, body))]
    if each and len(ms) > 1:
        for k, m in enumerate(ms):
            vs.append(("#%d %s" % (k, m.group(0)[:40]), body[:m.start()] + m.expand(rep) + body[m.end():]))
    out = []
    os.makedirs("build/tmp", exist_ok=True)
    with tempfile.TemporaryDirectory(dir="build/tmp") as td:
        s0 = eqperm.score_fns(eqperm.compile_text(src, t[:b] + "\n", td), fn)
        for k, (desc, nb) in enumerate(vs):
            if nb == body:
                continue
            s1 = eqperm.score_fns(eqperm.compile_text(src, t[:a] + nb + "\n", td), fn)
            res = "%s %s %s: %s; score %s -> %s" % (fn, cls, w, desc, s0, s1)
            if s1 < s0:
                dd = os.path.join(ROOT, "build/match/sub_sweep", fn)
                os.makedirs(dd, exist_ok=True)
                p = os.path.join(dd, "%d_%s" % (k, os.path.basename(src)))
                open(p, "w").write(t[:a] + nb + t[b:])
                try:
                    ok, lines = classdiff.compare(src, p, fn)
                except Exception:
                    ok, lines = False, ["compile failed"]
                ok = bool(ok) and decl_sweep.better(lines, fn)
                res += " " + ("OK" if ok else "BAD") + " " + " ; ".join(lines) + " FILE " + p
            out.append(res)
    return out


if __name__ == "__main__":
    args = sys.argv[1:]
    jn = 8
    if "-j" in args:
        k = args.index("-j"); jn = int(args[k + 1]); del args[k:k + 2]
    each = "--each" in args
    args = [x for x in args if x != "--each"]
    pat, rep = args[0], args[1]
    only = set(args[2:])
    jobs = []
    for l in open("docs/EQUIVALENT.tsv"):
        if l.startswith("#"):
            continue
        fn, cls, w, sz, src = l.rstrip("\n").split("\t")
        if cls == "unplaced" or "/wip/" in src:
            continue
        if only and fn not in only:
            continue
        jobs.append((fn, cls, w, src, pat, rep, each))
    with concurrent.futures.ProcessPoolExecutor(jn) as ex:
        for out in ex.map(work, jobs):
            for r in out:
                print(r, flush=True)
