#!/usr/bin/env python3
"""Try `extern const` on the read-only data a non-matching function reads.

  tools/const_sweep.py [--apply] FN[:FILE] ...      (FILE defaults to build/c_coverage.json's)
  tools/const_sweep.py [--apply] --from-list names.txt
  CS_MODES=cvp (default c): c = const read-only data, v = volatile writable globals,
  p = `const T *` pointer parameters.  CS_J = parallel jobs (4).

MWCC may move a load from a `const` object above stores (it cannot alias anything written),
like a float literal: `extern const f32 lbl_8036ACEC;` instead of `extern f32 lbl_8036ACEC;`
schedules the `lfs` into the prologue. For each function, the .sdata2/.rodata symbols its
body names (config/GFEE01/symbols.txt) get `const` on every `extern` declaration of them in
the file: all together, then each alone. A variant counts when the function becomes exact
(tools/eqperm.py's instruction diff) and no other function of the unit gets a higher diff
(the whole file is compiled). --apply writes the first such variant.
SDK globals shared with interrupt handlers are `volatile` in the real sources: fn_802632DC
(AX DMA callback) orders `stw` of one global before the `lwz` of another only when both are.
"""
import concurrent.futures
import json
import os
import re
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_regs  # noqa: E402
import eqperm  # noqa: E402
import draft_triage as dt  # noqa: E402

ROOT = eqperm.ROOT
SECTIONS = (".sdata2", ".rodata")


def ro_symbols():
    """(read-only symbols, writable data symbols)"""
    ro, rw = set(), set()
    for l in open(os.path.join(ROOT, "config/GFEE01/symbols.txt")):
        m = re.match(r"(\w+) = (\.\w+):", l)
        if m and m.group(2) in SECTIONS:
            ro.add(m.group(1))
        elif m and m.group(2) in (".sdata", ".sbss", ".data", ".bss"):
            rw.add(m.group(1))
    return ro, rw


def volatilize(text, sym):
    """`extern T sym` -> `extern volatile T sym` (scalars only: no `[` or `(` after it)."""
    pat = re.compile(r"\bextern\s+(?!volatile\b)((?:const\s+)?[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*\s*)\b%s\b(?=\s*[;,])"
                     % re.escape(sym))
    return pat.sub(lambda m: "extern volatile " + m.group(1) + sym, text)


def const_params(text, fn, which):
    """`T *p` -> `const T *p` for the pointer parameters of fn (all, or the which-th one)."""
    d = eqperm.find_def(text, fn)
    a = d[0]
    b = text.index("{", a)
    head = text[a:b]
    m = re.search(r"\b%s\s*\((.*)\)\s*$" % re.escape(fn), head, re.S)
    if not m:
        return text
    params = m.group(1).split(",")
    if any("(" in q for q in params):
        return text
    k, out = 0, []
    for q in params:
        pm = re.match(r"^(\s*)(.*?\*+\s*)(\w+)\s*$", q, re.S)
        if pm and "const" not in q:
            if which is None or which == k:
                q = "%sconst %s%s" % (pm.group(1), pm.group(2), pm.group(3))
            k += 1
        out.append(q)
    newhead = head[:m.start(1)] + ",".join(out) + head[m.end(1):]
    if newhead == head:
        return text
    # the prototypes of fn in the file must agree
    new = text[:a] + newhead + text[b:]
    proto = head[:m.end()].strip()
    return new.replace(proto + ";", newhead[:newhead.rindex(")") + 1].strip() + ";")


def constify(text, sym):
    """`extern T sym` -> `extern const T sym` for every declaration naming sym first."""
    pat = re.compile(r"\bextern\s+(?!const\b)((?:volatile\s+)?[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*\s*\**\s*)\b%s\b"
                     % re.escape(sym))
    return pat.sub(lambda m: "extern const " + m.group(1) + sym, text)


def all_scores(src, text, tmpdir, names):
    fns = eqperm.compile_text(src, text, tmpdir)
    if fns is None:
        return None
    idx = dt.asm_index()
    return {n: eqperm.score_fns(fns, n) for n in names if n in idx and n in fns}


def search(job):
    fn, src = job
    os.chdir(ROOT)
    check_regs.ninja_flags("build.ninja")
    text = open(src).read()
    d = eqperm.find_def(text, fn)
    if not d:
        return fn, src, "nodef", None
    body = text[d[0]:d[1]]
    ro, rw = RO
    used = set(re.findall(r"\blbl_[0-9A-F]{8}\b", body))
    syms = sorted(used & ro)
    wsyms = sorted(used & rw)
    names = set(re.findall(r"\b(fn_[0-9A-F]{8})\s*\(", text))
    with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, "build/tmp")) as tmp:
        base = all_scores(src, text, tmp, names)
        if base is None or fn not in base:
            return fn, src, "basefail", None
        if base[fn] == 0:
            return fn, src, "already", None
        variants = []
        if syms:
            variants += [("c", v) for v in subsets(syms)]
        if wsyms and "v" in MODES:
            variants += [("v", v) for v in subsets(wsyms)]
        if "p" in MODES:
            variants += [("p", [None])] + [("p", [k]) for k in range(4)]
        best = (base[fn], None)
        for v in variants:
            new = make(text, fn, v)
            if new == text:
                continue
            sc = all_scores(src, new, tmp, names)
            if sc is None or fn not in sc:
                continue
            worse = [n for n in sc if n in base and sc[n] > base[n]]
            if sc[fn] < best[0] and not worse:
                best = (sc[fn], v)
                if sc[fn] == 0:
                    break
        return fn, src, "%d->%d" % (base[fn], best[0]), best[1]


def copy_files(fn):
    pat = re.compile(r"^[A-Za-z_][^;{}#=\n]*\b%s\s*\([^;{}]*\)\s*\{" % re.escape(fn), re.M)
    out = []
    for d, _, fs in os.walk(os.path.join(ROOT, "src")):
        for f in fs:
            if f.endswith((".c", ".cpp")) and not f.startswith("."):
                path = os.path.join(d, f)
                try:
                    t = open(path).read()
                except UnicodeDecodeError:
                    continue
                if fn in t and pat.search(t):
                    out.append(os.path.relpath(path, ROOT))
    return out


def apply_copies(fn, v, skip):
    """Write variant v into every other file defining fn where nothing gets worse."""
    for src in copy_files(fn):
        if src == skip:
            continue
        text = open(src).read()
        new = make(text, fn, v)
        if new == text:
            print("  copy %s: unchanged" % src)
            continue
        names = set(re.findall(r"\b(fn_[0-9A-F]{8})\s*\(", text))
        with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, "build/tmp")) as tmp:
            a = all_scores(src, text, tmp, names)
            b = all_scores(src, new, tmp, names)
        if a is None or b is None:
            print("  copy %s: compile failed" % src)
            continue
        worse = [n for n in b if n in a and b[n] > a[n]]
        if worse:
            print("  copy %s: worse %s" % (src, worse[:4]))
            continue
        open(src, "w").write(new)
        print("  copy %s: %s -> %s" % (src, a.get(fn), b.get(fn)), flush=True)


def subsets(xs):
    """all, each alone, each pair (up to 10), all but one."""
    out = [list(xs)]
    if len(xs) > 1:
        out += [[x] for x in xs]
    if 2 < len(xs) <= 10:
        out += [[a, b] for i, a in enumerate(xs) for b in xs[i + 1:]]
    if len(xs) > 2:
        out += [[y for y in xs if y != x] for x in xs]
    return out


def make(text, fn, v):
    kind, items = v
    for s in items:
        if kind == "c":
            text = constify(text, s)
        elif kind == "v":
            text = volatilize(text, s)
        else:
            text = const_params(text, fn, s)
    return text


def vstr(v):
    return "%s:%s" % (v[0], ",".join(str(x) for x in v[1])) if v else ""


RO = None
MODES = os.environ.get("CS_MODES", "c")


def main():
    global RO
    args = sys.argv[1:]
    apply = "--apply" in args
    partial = "--partial" in args   # with --apply: also write variants that only lower the diff
    args = [a for a in args if a not in ("--apply", "--partial")]
    items = []
    if args and args[0] == "--from-list":
        items = [l.split()[0] for l in open(args[1]) if l.strip()]
        args = args[2:]
    items += args
    os.chdir(ROOT)
    os.makedirs("build/tmp", exist_ok=True)
    global RO
    RO = ro_symbols()
    if args and args[0] == "--copies":   # --copies FN KIND ITEMS: only sync the copies
        fn, kind, items = args[1], args[2], args[3].split(",")
        items = [None if x == "None" else (int(x) if x.isdigit() else x) for x in items]
        apply_copies(fn, (kind, items), None)
        return
    files = json.load(open("build/c_coverage.json"))["files"]
    jobs = []
    for it in items:
        name, _, src = it.partition(":")
        jobs.append((name, src or files.get(name)))
    RO = ro_symbols()
    j = int(os.environ.get("CS_J", "4"))
    with concurrent.futures.ProcessPoolExecutor(j, initializer=_init, initargs=(RO,)) as ex:
        for fn, src, res, v in ex.map(search, jobs):
            print("%s\t%s\t%s\t%s" % (fn, src, res, vstr(v)), flush=True)
            if apply and v and (res.endswith("->0") or partial):
                new = make(open(src).read(), fn, v)
                open(src, "w").write(new)
                print("APPLIED", fn, flush=True)
                apply_copies(fn, v, src)


def _init(ro):
    global RO
    RO = ro


if __name__ == "__main__":
    main()
