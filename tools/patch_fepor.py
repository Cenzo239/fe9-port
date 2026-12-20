#!/usr/bin/env python3
"""Replace functions in ported fepor units with matching drafts.

For each draft (a standalone C file with one function that tools/check_func.py
reports as OK, e.g. from build/m2c/match/), find the fepor unit that holds the
function (via build/GFEE01/report.json), replace the old definition with the
draft wrapped in `#pragma push`/`pop` with default optimisation settings, and
check the whole unit again with `check_func.py --fepor`. The change is kept only
if the function now matches and no function that matched before stops matching.

Usage: tools/patch_fepor.py [--dry-run] build/m2c/match/fn_*.c
"""
import argparse
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REPORT = os.path.join(ROOT, "build/GFEE01/report.json")

PRAGMAS = [
    ("cplusplus", "off"), ("global_optimizer", "on"), ("optimization_level", "4"),
    ("scheduling", "on"), ("peephole", "on"), ("opt_strength_reduction", "on"),
    ("opt_common_subs", "on"), ("opt_loop_invariants", "on"), ("opt_propagation", "on"),
    ("opt_lifetimes", "on"), ("dont_inline", "off"), ("use_lmw_stmw", "{lmw}"),
]
# Each pragma has its own stack: setting it pushes, `reset` pops. (push/pop of
# the whole state did not restore global_optimizer for later functions.)
WRAP_HEAD = "".join(f"#pragma {k} {v}\n" for k, v in PRAGMAS)
WRAP_TAIL = "".join(f"#pragma {k} reset\n" for k, _v in reversed(PRAGMAS))


def unit_sources():
    r = json.load(open(REPORT))
    res = {}
    for u in r["units"]:
        src = u.get("metadata", {}).get("source_path")
        for f in u.get("functions", []):
            res[f["name"]] = src
    return res


def find_def(code, name):
    """(start, end) of the definition of `name` in C source, or None."""
    m = re.search(r"^[^\n;#]*\b%s\s*\([^;{]*\)\s*\{" % re.escape(name), code, re.M)
    if not m:
        return None
    i = m.end()
    depth = 1
    while depth and i < len(code):
        c = code[i]
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
        elif c in "\"'":
            j = i + 1
            while code[j] != c:
                j += 2 if code[j] == "\\" else 1
            i = j
        elif code.startswith("/*", i):
            i = code.index("*/", i) + 1
        elif code.startswith("//", i):
            i = code.index("\n", i)
        i += 1
    end = i
    if code[end:end + 1] == "\n":
        end += 1
    return m.start(), end


def strip_prelude(code):
    i = code.rfind("#endif\n")
    if i >= 0 and "M2C_MACROS_H" in code[:i]:
        code = code[i + len("#endif\n"):]
    code = re.sub(r'^#include "(?!fe_)[^\n]*\n', "", code, flags=re.M)
    # Basic typedefs of hand-written drafts; the fepor units get them from common.h.
    code = re.sub(r"^typedef (?:un)?signed (?:char|short|int|long long) [us](?:8|16|32|64);[ \t]*\n", "", code, flags=re.M)
    code = re.sub(r"^typedef (?:float|double) f(?:32|64);[ \t]*\n", "", code, flags=re.M)
    return code.strip() + "\n"


def results(src):
    r = subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools/check_func.py"), "--fepor", src],
                       capture_output=True, text=True, cwd=ROOT)
    ok = set(re.findall(r"^  OK   (\S+)", r.stdout, re.M))
    return ok, r.stdout


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("drafts", nargs="+")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()
    units = unit_sources()
    baseline = {}
    done = 0
    for p in args.drafts:
        name = os.path.splitext(os.path.basename(p))[0]
        src = units.get(name)
        if not src or "/fepor/" not in src:
            continue
        path = os.path.join(ROOT, src)
        code = open(path).read()
        span = find_def(code, name)
        if not span:
            print(f"{name}: definition not found in {src}")
            continue
        if src not in baseline:
            baseline[src] = results(path)[0]
        if name in baseline[src]:
            print(f"skip {name}: already matches in {src}")
            continue
        full = strip_prelude(open(p).read())
        # Drop the draft's top-level declarations of names the unit already
        # declares (m2c's `M2C_UNK fn_X();` would clash with real prototypes).
        # If that fails to compile (the unit's declaration was block-scoped),
        # retry with the draft's declarations kept.
        rest = code[:span[0]]
        kept = []
        for line in full.splitlines():
            m = re.match(r"^(?:extern\s+)?[\w\s\*]+?\b((?:fn|lbl)_[0-9A-F]{8})\s*(?:\(.*\)|\[[^\]]*\])?\s*;\s*$", line)
            if m and re.search(r"^[^ \t\n#/][^\n]*\b%s\b" % m.group(1), rest, re.M):
                continue
            kept.append(line)
        for draft in ("\n".join(kept) + "\n", full):
            lmw = "on" if "#pragma use_lmw_stmw on" in draft else "off"
            draft = draft.replace("#pragma use_lmw_stmw on\n", "")
            head = WRAP_HEAD.format(lmw=lmw)
            if p.endswith(".cpp"):
                # C++ drafts (classes, struct returns) need a C++ region;
                # their functions are extern "C" so names stay plain.
                head = head.replace("#pragma cplusplus off", "#pragma cplusplus on")
            new = code[:span[0]] + head + draft + WRAP_TAIL + code[span[1]:]
            open(path, "w").write(new)
            ok, out = results(path)
            if "COMPILE FAILED" not in out and name in ok:
                break
        lost = baseline[src] - ok
        if name in ok and not lost and not args.dry_run:
            baseline[src] = ok
            done += 1
            print(f"OK   {name} in {src}")
        else:
            open(path, "w").write(code)
            why = "compile failed" if "COMPILE FAILED" in out else (
                f"breaks {', '.join(sorted(lost))}" if lost else "still differs")
            if args.dry_run and name in ok and not lost:
                why = "would match"
            print(f"FAIL {name} in {src}: {why}")
            if "COMPILE FAILED" in out:
                print("     " + " | ".join([l.strip() for l in out.splitlines() if l.strip().startswith("#")][-4:]))
    print(f"{done} functions patched")


if __name__ == "__main__":
    main()
