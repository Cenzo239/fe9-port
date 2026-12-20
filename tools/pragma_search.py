#!/usr/bin/env python3
"""Try pragma settings around non-matching functions until check_regs calls them
exact or equivalent (renamed/regs/slots/sched).

For each function, every variant wraps the definition in
`#pragma push` + pragma lines ... `#pragma pop` and compiles a temporary copy of
the file next to it (same compiler and flags as the build or check_regs). The
best variant is reported; with --apply it is written into the source.

Usage:
  tools/pragma_search.py FN[:FILE] ... [--apply] [-j N] [--tsv out]
  tools/pragma_search.py --from-list names.txt ...
FILE defaults to the function's file in build/c_coverage.json.
"""
import argparse
import concurrent.futures
import json
import os
import re
import shlex
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_func as c  # noqa: E402
import check_regs  # noqa: E402
from patch_fepor import find_def  # noqa: E402

ROOT = c.ROOT
RANK = {"exact": 0, "renamed": 1, "regs": 2, "slots": 2, "sched": 3, "other": 9}
SINGLES = [
    ["global_optimizer off"],
    ["global_optimizer on", "optimization_level 4"],
    ["global_optimizer on", "optimization_level 3"],
    ["global_optimizer on", "optimization_level 2"],
    ["opt_strength_reduction off"],
    ["opt_common_subs off"],
    ["opt_propagation off"],
    ["opt_loop_invariants off"],
    ["opt_lifetimes off"],
    ["opt_lifetimes on"],
    ["scheduling off"],
    ["peephole off"],
    ["use_lmw_stmw on"],
    ["use_lmw_stmw off"],
    ["fp_contract off"],
    ["opt_dead_code off"],
]


DEFAULTS = ["global_optimizer on", "optimization_level 4", "scheduling on", "peephole on",
            "opt_strength_reduction on", "opt_common_subs on", "opt_loop_invariants on",
            "opt_propagation on", "opt_lifetimes on", "opt_dead_code on", "opt_dead_assignments on"]
ONS = ["peephole on", "scheduling on", "opt_strength_reduction on", "opt_common_subs on",
       "opt_propagation on", "opt_loop_invariants on", "opt_dead_code on", "opt_dead_assignments off",
       "opt_dead_assignments on", "use_lmw_stmw off", "use_lmw_stmw on"]


def variants2():
    """Second set (PS_SET=2, for functions inside the units' own pragma hacks): switch the
    surrounding settings back on, alone and with the global optimizer on/off; all defaults."""
    out = [list(DEFAULTS)]
    for v in ONS:
        out.append([v])
        out.append(["global_optimizer on", "optimization_level 4", v])
        out.append(["global_optimizer off", v])
    for v in SINGLES[4:]:
        out.append(DEFAULTS + [v])
    return out


EXTRAS = ["optimize_for_size on", "opt_strength_reduction_strict on", "opt_pointer_analysis off",
          "opt_unroll_loops on", "opt_unroll_loops off", "opt_vectorize_loops on"]


def variants3():
    """Third set (PS_SET=3, round 2): the remaining optimizer switches and pairs of the first
    set's singles. (`#pragma scheduling 601/603/604/8240` give other schedules too, but 601
    loops forever on GC/1.3.2 and 821 on GC/2.6: a wibo_guard hang marker that stops every
    compile on the machine, so they are not tried.)"""
    out = [[e] for e in EXTRAS]
    singles = SINGLES[4:]
    for i in range(len(singles)):
        for j in range(i + 1, len(singles)):
            out.append(singles[i] + singles[j])
    for e in EXTRAS[:3]:
        out.append(["global_optimizer on", "optimization_level 4", e])
        out.append(["global_optimizer off", e])
    return out


def variants():
    if os.environ.get("PS_SET") == "2":
        return variants2()
    if os.environ.get("PS_SET") == "3":
        return variants3()
    out = [list(v) for v in SINGLES]
    base = ["global_optimizer on", "optimization_level 4"]
    for v in SINGLES[4:]:
        out.append(["global_optimizer off"] + v)
        out.append(base + v)
    out.append(["global_optimizer off", "use_lmw_stmw on", "opt_strength_reduction off"])
    out.append(["global_optimizer on", "optimization_level 3", "opt_strength_reduction off"])
    out.append(["global_optimizer on", "optimization_level 3", "opt_common_subs off"])
    return out


def flags_for(src):
    nf = check_regs.ninja_flags(src)
    if nf:
        return nf
    if check_regs.is_fepor(src):
        return "GC/2.6", c.FEPOR_FLAGS
    return "GC/2.6", c.DEFAULT_FLAGS


def wrap(code, name, prag):
    d = find_def(code, name)
    if not d:
        return None
    a, b = d
    # include a preceding comment-free line start
    pre = "#pragma push\n" + "".join(f"#pragma {p}\n" for p in prag)
    return code[:a] + pre + code[a:b] + ("" if code[b - 1:b] == "\n" else "\n") + "#pragma pop\n" + code[b:]


DEF_RE = re.compile(r"^[A-Za-z_][^;{}#=]*?\b(\w+)\s*\([^;{}]*\)\s*\{", re.M)


def _match_brace(code, i):
    """Index after the `}` closing the block whose `{` is just before i."""
    depth, n = 1, len(code)
    while depth and i < n:
        ch = code[i]
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
        elif ch in "\"'":
            j = i + 1
            while j < n and code[j] != ch:
                j += 2 if code[j] == "\\" else 1
            i = j
        elif code.startswith("/*", i):
            i = code.find("*/", i)
            if i < 0:
                return None
            i += 1
        elif code.startswith("//", i):
            i = code.find("\n", i)
            if i < 0:
                return None
        i += 1
    if depth:
        return None
    if code[i:i + 1] == "\n":
        i += 1
    return i


def reduce_file(code, name):
    """The file with every function definition except `name` and the functions
    it (transitively) mentions turned into a prototype: much faster to compile,
    same code for `name` in nearly all cases (verified again on apply)."""
    defs = {}
    for m in DEF_RE.finditer(code):
        fn = m.group(1)
        if fn in ("if", "while", "for", "switch", "return", "sizeof") or fn in defs:
            continue
        end = _match_brace(code, m.end())
        if end:
            defs[fn] = (m.start(), end, m.end() - 1)
    if name not in defs:
        return code
    keep, todo = set(), [name]
    while todo:
        fn = todo.pop()
        if fn in keep:
            continue
        keep.add(fn)
        a, b, _ = defs[fn]
        body = code[a:b]
        todo += [g for g in defs if g not in keep and re.search(r"\b%s\b" % re.escape(g), body)]
    out, pos = [], 0
    for fn, (a, b, brace) in sorted(defs.items(), key=lambda kv: kv[1][0]):
        if a < pos:
            continue
        if fn in keep:
            continue
        out.append(code[pos:a])
        out.append(code[a:brace].rstrip() + ";\n")
        pos = b
    out.append(code[pos:])
    return "".join(out)


def classify(src_path, name, cc, flags, extra):
    res = check_regs.check_file(src_path, extra, cc=cc, flags=flags)
    if res is None or name not in res:
        return None
    return res[name]


def search(name, src, reduce=True):
    code = open(os.path.join(ROOT, src)).read()
    cc, flags = flags_for(src)
    extra = f"-i {shlex.quote(os.path.dirname(src))}"
    d = os.path.dirname(os.path.join(ROOT, src))
    ext = os.path.splitext(src)[1]
    tmp = os.path.join(d, f".ps_{name}{ext}")
    base = None
    if reduce:
        small = reduce_file(code, name)
        if small != code:
            open(tmp, "w").write(small)
            base = classify(os.path.relpath(tmp, ROOT), name, cc, flags, extra)
            if base is not None:
                code = small
    if base is None:
        base = classify(src, name, cc, flags, extra)
    best = (RANK.get(base[0], 9) if base else 99, base, None)
    try:
        for prag in variants():
            new = wrap(code, name, prag)
            if new is None:
                break
            open(tmp, "w").write(new)
            r = classify(os.path.relpath(tmp, ROOT), name, cc, flags, extra)
            if r is None:
                continue
            k = RANK.get(r[0], 9)
            if k < best[0] or (k == best[0] == 9 and False):
                best = (k, r, prag)
                if k == 0:
                    break
    finally:
        if os.path.exists(tmp):
            os.remove(tmp)
    return name, src, base, best


def _search_job(job):
    os.chdir(ROOT)
    check_regs.ninja_flags("build.ninja")
    return search(*job)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("fns", nargs="*")
    ap.add_argument("--from-list")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("-j", type=int, default=12)
    ap.add_argument("--tsv")
    ap.add_argument("--apply-from", help="apply the winners of an earlier --tsv run")
    a = ap.parse_args()
    os.chdir(ROOT)
    check_regs.ninja_flags("build.ninja")
    files = json.load(open("build/c_coverage.json"))["files"]
    if a.apply_from:
        wins = []
        for l in open(a.apply_from):
            p = l.rstrip("\n").split("\t")
            if len(p) >= 5 and p[4] and RANK.get(p[3], 9) <= 3 and RANK.get(p[3], 9) < RANK.get(p[2], 9):
                wins.append((p[0], p[1], p[4].split(";"), p[3]))
        apply(wins)
        return
    items = list(a.fns)
    if a.from_list:
        items += [l.split()[0] for l in open(a.from_list) if l.strip()]
    jobs = []
    for it in items:
        name, _, src = it.partition(":")
        jobs.append((name, src or files.get(name)))
    # one job per file at a time: temp files are per function, but --apply edits files
    out = open(a.tsv, "a") if a.tsv else None
    wins = []
    with concurrent.futures.ProcessPoolExecutor(a.j) as ex:
        for name, src, base, best in ex.map(_search_job, jobs):
            k, r, prag = best
            line = f"{name}\t{src}\t{base[0] if base else 'FAIL'}\t{r[0] if r else '-'}\t{';'.join(prag) if prag else ''}"
            print(line, flush=True)
            if out:
                out.write(line + "\n")
                out.flush()
            if prag and k <= 3:
                wins.append((name, src, prag, r[0]))
    if a.apply:
        apply(wins)


def apply(wins):
    # sequentially, re-checking each file after the edit
    if True:
        for name, src, prag, cls in wins:
            path = os.path.join(ROOT, src)
            old = open(path).read()
            new = wrap(old, name, prag)
            if new is None:
                print(f"NOT FOUND {name}")
                continue
            open(path, "w").write(new)
            cc, flags = flags_for(src)
            r = classify(src, name, cc, flags, f"-i {shlex.quote(os.path.dirname(src))}")
            if r is None or RANK.get(r[0], 9) > RANK[cls]:
                open(path, "w").write(old)
                print(f"REVERTED {name}: {r}")
            else:
                print(f"APPLIED {name}: {r[0]} with {';'.join(prag)}")


if __name__ == "__main__":
    main()
