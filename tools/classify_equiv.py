#!/usr/bin/env python3
"""Run check_regs.py over source files and record equivalent functions.

Every function that check_regs.py puts into renamed/regs/slots/sched is
written to docs/EQUIVALENT.tsv (function, class, words differing, size,
file); functions re-checked into another class are removed from it.
tools/c_coverage.py counts the listed functions as `equiv`.

Usage:
  tools/classify_equiv.py FILE...          # check these files
  tools/classify_equiv.py --nonexact       # every built unit with a non-exact function
  tools/classify_equiv.py --wip            # every file under src/**/wip and src/**/equiv
Options: -j N (parallel files, default 6)
"""
import argparse
import concurrent.futures
import glob
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_regs  # noqa: E402
import c_coverage  # noqa: E402

ROOT = c_coverage.ROOT
HEADER = ("# function\tclass\twords differing\tsize\tfile\t"
          "(check_regs.py classes; written by tools/classify_equiv.py)")


def nonexact_files():
    report = json.load(open(c_coverage.REPORT))
    out = []
    for u in report["units"]:
        md = u.get("metadata", {})
        src = md.get("source_path")
        if not src or md.get("auto_generated"):
            continue
        if any(f.get("fuzzy_match_percent") not in (100, None) for f in u.get("functions", [])):
            out.append(src)
    return out


def wip_files():
    out = []
    for pat in ("src/**/wip/*.c", "src/**/wip/*.cpp", "src/**/equiv/*.c", "src/**/equiv/*.cpp"):
        out += [os.path.relpath(p, ROOT) for p in glob.glob(os.path.join(ROOT, pat), recursive=True)]
    return sorted(out)


def check(src):
    nf = check_regs.ninja_flags(src)
    extra = f"-i {os.path.dirname(src)}"
    if nf:
        return src, check_regs.check_file(src, extra, cc=nf[0], flags=nf[1])
    return src, check_regs.check_file(src, extra)


def load_table():
    rows = {}
    if os.path.exists(c_coverage.EQUIV_TSV):
        for line in open(c_coverage.EQUIV_TSV):
            if line.startswith("#") or not line.strip():
                continue
            parts = line.rstrip("\n").split("\t")
            if len(parts) > 4 and not os.path.exists(os.path.join(ROOT, parts[4])):
                continue  # file removed (function placed or renamed)
            rows[parts[0]] = parts
    return rows


def save_table(rows):
    with open(c_coverage.EQUIV_TSV, "w") as f:
        f.write(HEADER + "\n")
        for name in sorted(rows):
            f.write("\t".join(rows[name]) + "\n")


RANK = {"unplaced": 0, "renamed": 1, "regs": 2, "slots": 2, "sched": 3, "remat": 4}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="*")
    ap.add_argument("--nonexact", action="store_true")
    ap.add_argument("--wip", action="store_true")
    ap.add_argument("-j", type=int, default=6)
    args = ap.parse_args()
    files = list(args.files)
    if args.nonexact:
        files += nonexact_files()
    if args.wip:
        files += wip_files()
    os.chdir(ROOT)
    check_regs.ninja_flags("build.ninja")  # load the table before the threads start
    rows = load_table()
    try:
        really_exact = set(json.load(open(os.path.join(ROOT, "build/c_coverage.json")))["functions"]["exact"])
    except (OSError, ValueError, KeyError):
        really_exact = set()
    counts = {}
    seen = {}
    failed = []
    with concurrent.futures.ThreadPoolExecutor(args.j) as ex:
        for src, res in ex.map(check, files):
            if res is None:
                failed.append(src)
                continue
            for name, (cls, diff, size) in res.items():
                counts[cls] = counts.get(cls, 0) + 1
                seen[name] = [name, cls, str(diff), str(size), src]
                if cls == "exact" and ("/wip/" in src or "/equiv/" in src or name not in really_exact):
                    # matches, but the build doesn't link this copy (wip file, or a second
                    # copy in a merged fepor unit while the function's own unit differs)
                    cls = "unplaced"
                old = rows.get(name)
                if old and old[4] != src and RANK.get(old[1], 9) <= RANK.get(cls, 9):
                    continue  # a better copy elsewhere is already listed
                if name in really_exact:
                    rows.pop(name, None)  # the linked copy is exact; other copies don't count
                elif cls in c_coverage.EQUIV_CLASSES:
                    rows[name] = [name, cls, str(diff), str(size), src]
                elif (old or [None] * 5)[4] == src:
                    rows.pop(name, None)
    for name in [n for n in rows if n in really_exact]:
        rows.pop(name)  # exact in the build: the TSV lists only functions that are equivalent
    save_table(rows)
    # Every class of this run, for picking hand-fixing candidates.
    with open(os.path.join(ROOT, "build/check_regs_last.tsv"), "w") as f:
        for name in sorted(seen):
            f.write("\t".join(seen[name]) + "\n")
    print(f"{len(files)} files, classes: {dict(sorted(counts.items()))}; {len(rows)} functions listed")
    for src in failed:
        print(f"COMPILE FAILED: {src}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
