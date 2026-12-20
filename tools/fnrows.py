"""Function lists for the sweeps (tmp_sweep, sig_sweep, s8_sweep, alias_sweep).

Default: the equivalent functions of docs/EQUIVALENT.tsv. With `--drafts` on the command line:
the draft functions of build/c_coverage.json (run tools/c_coverage.py first), wip files
skipped. rows() yields (fn, cls, words, size, src); better() is the per-function acceptance
test on classdiff's lines (exact, or the same class with fewer words; for drafts also a better
class: other -> regs/sched/remat, or still 'other' with a lower eqperm score).
"""
import json
import re
import sys

DRAFTS = "--drafts" in sys.argv
EQ = {"renamed", "regs", "slots", "sched", "remat"}


def rows():
    if DRAFTS:
        cov = json.load(open("build/c_coverage.json"))
        for fn in cov["functions"]["draft"]:
            src = cov["files"].get(fn)
            if not src or "/wip/" in src: continue
            yield fn, "draft", "-", "-", src
        return
    for l in open("docs/EQUIVALENT.tsv"):
        if l.startswith("#"): continue
        fn, cls, w, sz, src = l.rstrip("\n").split("\t")
        if cls == "unplaced" or "/wip/" in src: continue
        yield fn, cls, w, sz, src


def _rank(c):
    return 0 if c == "exact" else 1 if c in EQ else 2


def better(lines, fn):
    mine = [x for x in lines if x.startswith(fn + " ")]
    if not mine: return DRAFTS  # class and words unchanged: for a draft ('other', 0) the eqperm score decides
    m0 = re.findall(r"\('(\w+)', (\d+),", mine[0])
    if len(m0) != 2: return False
    (c0, w0), (c1, w1) = m0
    if c1 == "exact": return True
    if DRAFTS and _rank(c1) < _rank(c0): return True
    # classdiff gives no word count for class 'other': the caller's eqperm score decides
    if DRAFTS and c0 == c1 == "other": return True
    return c0 == c1 and int(w1) < int(w0)


def safe_write(src, old, new):
    """Write new over src only if src still holds old (another agent may edit the same file)."""
    cur = open(src).read()
    if cur != old:
        print("STALE %s: changed since the variant was built; not written" % src, flush=True)
        raise SystemExit(3)
    open(src, "w").write(new)


# --- objdiff fuzzy score for drafts -------------------------------------------------------
# For drafts the eqperm instruction count is a poor proxy (round 11: about a third of the
# variants it scored better dropped in the objdiff report). With --drafts the sweeps score a
# variant by objdiff's fuzzy match of the function against the original object instead:
# score = round((100 - match_percent) * 1000), lower is better, 9999999 when it fails.
import os as _os
import shutil as _shutil
import subprocess as _sp

_TARGET = None


def _target(src):
    global _TARGET
    if _TARGET is None:
        _TARGET = {}
        for u in json.load(open("objdiff.json"))["units"]:
            sp = u.get("metadata", {}).get("source_path")
            if sp and u.get("target_path"): _TARGET[sp] = u["target_path"]
    return _TARGET.get(src)


def fuzzy(obj, fn, src):
    tgt = _target(src)
    if not obj or not tgt or not _os.path.exists(tgt): return None
    # functionRelocDiffs=none: the setting report.json's fuzzy_match_percent is computed with
    r = _sp.run(["build/tools/objdiff-cli", "diff", "-c", "functionRelocDiffs=none", "-1", tgt, "-2", obj, "-o", "-", fn],
                capture_output=True, text=True)
    try:
        for s in json.loads(r.stdout)["right"]["symbols"]:
            if s.get("name") == fn: return float(s.get("match_percent", 0.0))
    except Exception:
        return None
    return None


class _Asm(dict):
    pass


def use_fuzzy(eqperm):
    orig_compile = eqperm.compile_text
    n = [0]

    def compile_text(src, text, tmpdir):
        d = orig_compile(src, text, tmpdir)
        if d is None: return None
        n[0] += 1
        o = _os.path.join(tmpdir, "keep_%d.o" % n[0])
        _shutil.copy(_os.path.join(tmpdir, "out.o"), o)
        a = _Asm(d); a.obj = o; a.src = src
        return a

    def score_fns(d, fn):
        p = fuzzy(getattr(d, "obj", None), fn, getattr(d, "src", None)) if d is not None else None
        return 9999999 if p is None else int(round((100.0 - p) * 1000))

    eqperm.compile_text = compile_text
    eqperm.score_fns = score_fns
