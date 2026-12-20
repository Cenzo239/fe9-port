#!/usr/bin/env python3
"""Classify every function of main.dol by how much C/C++ source it has.

  exact  the build's objdiff report says 100 % (byte-exact C in a unit)
  equiv  not exact, but listed in docs/EQUIVALENT.tsv with a check_regs.py
         class renamed/regs/slots/sched/remat (same instructions modulo register
         allocation, stack slots, scheduling or constant copies); the C is in its unit or in
         an equiv/ directory
  draft  has C that compiles but differs: a non-matching function in a
         unit, or a definition in a src/**/wip/ or src/**/equiv/ file
  none   only exists as assembly (auto_* split objects)

Symbols in NOT_CODE (data the analyzer split as functions: a TRK string blob, zero
padding) are not functions; they are reported separately as "not code" and left out of the
total, so the denominator counts real functions only (9,250 instead of 9,252).

Reads build/GFEE01/report.json (run ./build.sh first), writes
build/c_coverage.json and prints a one-line summary.

Usage: tools/c_coverage.py [-v] [--list none|draft|equiv|exact]
"""
import argparse
import csv
import glob
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REPORT = os.path.join(ROOT, "build/GFEE01/report.json")
EQUIV_TSV = os.path.join(ROOT, "docs/EQUIVALENT.tsv")
OUT = os.path.join(ROOT, "build/c_coverage.json")
# "unplaced": byte-exact C in a wip/ file that is not linked yet (its unit
# has a source file that lacks the function); counted with equiv.
EQUIV_CLASSES = {"renamed", "regs", "slots", "sched", "remat", "unplaced"}
# Not functions: the TRK string blob at 0x800034AC (.init) and zero padding at 0x8022A4D4.
NOT_CODE = {"pad_00_800034AC_init", "pad_03_8022A4D4_text"}
NAME_RE = re.compile(r"\b([A-Za-z_][\w$]*)\s*\(")


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    return re.sub(r"//[^\n]*", " ", text)


def definitions(path, _cache={}):
    """Names of the functions defined (with a body) in one source file."""
    if path in _cache:
        return _cache[path]
    try:
        text = strip_comments(open(path, errors="replace").read())
    except OSError:
        _cache[path] = set()
        return _cache[path]
    out = set()
    for m in NAME_RE.finditer(text):
        i, depth = m.end(), 1
        while i < len(text) and depth:
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            i += 1
        j = i
        while j < len(text) and text[j] in " \t\r\n":
            j += 1
        if text[j:j + 1] == "{":
            out.add(m.group(1))
    _cache[path] = out
    return out


def draft_files():
    """function -> file for every definition under src/**/wip and src/**/equiv."""
    out = {}
    for pat in ("src/**/wip/*.c", "src/**/wip/*.cpp", "src/**/equiv/*.c", "src/**/equiv/*.cpp"):
        for path in sorted(glob.glob(os.path.join(ROOT, pat), recursive=True)):
            rel = os.path.relpath(path, ROOT)
            for name in definitions(path):
                out.setdefault(name, rel)
    return out


def equiv_list():
    out = {}
    if not os.path.exists(EQUIV_TSV):
        return out
    with open(EQUIV_TSV) as f:
        for row in csv.reader(f, delimiter="\t"):
            if not row or row[0].startswith("#") or len(row) < 2:
                continue
            if row[1] in EQUIV_CLASSES:
                out[row[0]] = row
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("--list", choices=["none", "draft", "equiv", "exact"])
    args = ap.parse_args()

    report = json.load(open(REPORT))
    equiv = equiv_list()
    drafts = draft_files()
    lists = {k: [] for k in ("exact", "equiv", "draft", "none")}
    not_code = []
    where = {}
    for unit in report["units"]:
        md = unit.get("metadata", {})
        src = md.get("source_path")
        auto = md.get("auto_generated") or "/auto_" in unit["name"] or not src
        for fn in unit.get("functions", []):
            name, fz = fn["name"], fn.get("fuzzy_match_percent")
            if name in NOT_CODE:
                not_code.append(name)
                continue
            if fz == 100:
                cls = "exact"
            elif name in equiv:
                cls = "equiv"
                where[name] = equiv[name][4] if len(equiv[name]) > 4 else src
            elif not auto and (fz is not None or name in definitions(os.path.join(ROOT, src))):
                cls = "draft"
                where[name] = src
            elif name in drafts:
                cls = "draft"
                where[name] = drafts[name]
            else:
                cls = "none"
            lists[cls].append(name)
    for v in lists.values():
        v.sort()
    total = sum(len(v) for v in lists.values())
    res = {"total": total, **{k: len(v) for k, v in lists.items()},
           "with_c": total - len(lists["none"]), "not_code": sorted(not_code),
           "functions": lists, "files": {k: where[k] for k in sorted(where)}}
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, "w") as f:
        json.dump(res, f, indent=1)

    def pct(n):
        return f"{100 * n / total:.1f} %"
    print(f"{res['with_c']}/{total} functions have C ({pct(res['with_c'])}): "
          f"exact {res['exact']} ({pct(res['exact'])}), equiv {res['equiv']} ({pct(res['equiv'])}), "
          f"draft {res['draft']} ({pct(res['draft'])}), none {res['none']}; "
          f"not code (excluded) {len(not_code)}")
    if args.list:
        for name in lists[args.list]:
            print(name, where.get(name, ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
