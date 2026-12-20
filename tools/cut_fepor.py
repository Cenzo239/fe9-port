#!/usr/bin/env python3
"""Cut functions out of a fepor-decomp unit file into a standalone C file.

Every top-level declaration of the unit is kept in its original order (types,
externs, statics, pragmas, inline helpers); the definitions of other DOL
functions (names with a .text entry in symbols.txt) are reduced to
prototypes. With --extern, file-scope data definitions become extern
declarations (for files that get placed in the build).

usage: tools/cut_fepor.py UNIT.c -o OUT.c [--extern] FUNC...
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
src = open("tools/carve.py").read()
src = src.split("\ndef main")[0]
# carve.py parses its own argv at import time; give it none.
_argv, sys.argv = sys.argv, [sys.argv[0]]
exec(src)
sys.argv = _argv


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("funcs", nargs="+")
    ap.add_argument("-o", "--out", required=True)
    ap.add_argument("--extern", action="store_true")
    ap.add_argument("--no-hoist", action="store_true",
                    help="don't hoist block-scope declarations of removed bodies to file scope")
    a = ap.parse_args()
    text = open(a.unit, encoding="latin1").read()
    # carve.chunks strips // comments with re.S (eats the rest of the chunk):
    # turn whole-line // comments into /* */ first
    text = re.sub(r"^([ \t]*)//([^\n]*)$",
                  lambda m: m.group(0) if "*/" in m.group(2) else f"{m.group(1)}/*{m.group(2)}*/", text, flags=re.M)
    ch = chunks(text)
    syms = load_symbols()
    dolfn = {n: ad for n, s, ad in syms if s == ".text"}
    mine = set(a.funcs)
    missing = mine - {n for k, t, n in ch if k == "func"}
    if missing:
        raise SystemExit(f"not defined in {a.unit}: {' '.join(sorted(missing))}")
    kept = "".join(t for k, t, n in ch if not (k == "func" and n in dolfn and n not in mine))
    words = set(re.findall(r"\w+", kept))
    declared = {m.group(3) for m in LOCAL_DECL.finditer(kept)} | {n for k, t, n in ch if k == "func"}
    queue = sorted((dolfn[n], i) for i, (k, t, n) in enumerate(ch) if k == "func" and n in mine)
    queue = [ch[i][1] for _a, i in queue]
    out = [f"// Cut from fepor-decomp unit {os.path.basename(a.unit)} (tools/cut_fepor.py).\n"]
    for k, t, n in ch:
        if k == "func" and n in mine:
            out.append(queue.pop(0))
        elif k == "func" and n in dolfn:
            p, hoist = prototype(t)
            out.append(p)
            for nm, d in ([] if a.no_hoist else hoist):
                if nm not in declared and nm in words and not re.search(
                    rf"(?:\b(?!return\b|else\b|case\b)[A-Za-z_]\w*|\*|\"C\")[\s\*]*\s\**\b{nm}\s*\(", kept
                ):
                    declared.add(nm)
                    out.append("#pragma cplusplus off\n" + d + "\n#pragma cplusplus reset\n")
        elif k == "decl" and a.extern:
            out.append(externize(t))
        else:
            out.append(t)
    open(a.out, "w", encoding="latin1").write("".join(out))


main()
