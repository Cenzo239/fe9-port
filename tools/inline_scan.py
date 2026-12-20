#!/usr/bin/env python3
"""Token-overlap scan: drafts and equivalents that write out an inline defined somewhere else.

  tools/inline_scan.py [--proven] [--min N]

Collects every `static inline` in src/ and include/ with its distinctive tokens (fn_/lbl_
names, Capitalised_names, hex constants of 2+ digits, minus a few common ones), then lists
each draft / equivalent function (build/c_coverage.json, run tools/c_coverage.py first) whose
own definition contains at least N (default 3) and 80 % of an inline's tokens without calling
it. `*` marks an inline of the function's own file. --proven keeps only inlines that a
function at 100 % in build/GFEE01/report.json calls (an inline copied out of the draft itself
is a frequent false hit). Output: class, function, file, then up to four
inline(common/tokens file) entries.
"""
import glob
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import eqperm  # noqa: E402

INL = re.compile(r"^\s*static\s+inline\s+[^;{(]*?\b(\w+)\s*\(([^)]*)\)\s*\{", re.M)
TOK = re.compile(r"\b(fn_[0-9A-F]{8}|lbl_[0-9A-F]{8}|[A-Z][A-Za-z]+_\w+|0x[0-9A-Fa-f]{2,})\b")
COMMON = {"0x10", "0xff", "0x20", "0x80", "0x100", "0x40"}
DEF = re.compile(r"^[A-Za-z_][^;\n]*?\b(\w+)\s*\([^;]*\)\s*\{?\s*$")


def body_at(t, i):
    d = 0
    for j in range(i, len(t)):
        if t[j] == "{":
            d += 1
        elif t[j] == "}":
            d -= 1
            if d == 0:
                return t[i:j + 1]
    return t[i:]


def main():
    os.chdir(ROOT)
    proven_only = "--proven" in sys.argv
    mn = int(sys.argv[sys.argv.index("--min") + 1]) if "--min" in sys.argv else 3
    cov = json.load(open("build/c_coverage.json"))
    targets = {fn: "draft" for fn in cov["functions"]["draft"]}
    targets.update({fn: "equiv" for fn in cov["functions"]["equiv"]})
    srcs = [f for p in ("src/**/*.c", "src/**/*.cpp", "src/**/*.h", "include/**/*.h")
            for f in glob.glob(p, recursive=True)]
    texts = {f: open(f, errors="replace").read() for f in srcs}
    inlines = {}
    for f, t in texts.items():
        for m in INL.finditer(t):
            toks = {x for x in TOK.findall(body_at(t, m.end() - 1)) if x.lower() not in COMMON}
            toks.discard(m.group(1))
            key = (m.group(1), frozenset(toks))
            if len(toks) >= mn and key not in inlines:
                inlines[key] = f
    proven = None
    if proven_only:
        r = json.load(open("build/GFEE01/report.json"))
        exact = {fn["name"] for u in r["units"] for fn in u.get("functions", [])
                 if fn.get("fuzzy_match_percent") == 100.0}
        names = {k[0] for k in inlines}
        call = re.compile(r"\b(%s)\s*\(" % "|".join(sorted(names)))
        proven = set()
        for f, t in texts.items():
            cur = None
            for ln in t.split("\n"):
                if ln.lstrip().startswith("static inline"):
                    cur = None
                    continue
                m = DEF.match(ln)
                if m and not ln.startswith(("if", "for", "while", "return")):
                    cur = m.group(1)
                if cur in exact:
                    proven.update(c.group(1) for c in call.finditer(ln))
    for fn, cls in sorted(targets.items()):
        f = cov["files"].get(fn)
        if not f or f not in texts:
            continue
        se = eqperm.find_def(texts[f], fn)
        if not se:
            continue
        b = texts[f][se[0]:se[1]]
        ft = set(TOK.findall(b))
        calls = set(re.findall(r"\b(\w+)\s*\(", b))
        hits = {}
        for (name, toks), src in inlines.items():
            if name in calls or fn in toks or (proven is not None and name not in proven):
                continue
            common = len(toks & ft)
            if common >= mn and common >= 0.8 * len(toks):
                h = (common, len(toks), name, os.path.basename(src), src == f)
                if name not in hits or h > hits[name]:
                    hits[name] = h
        if hits:
            out = sorted(hits.values(), reverse=True)[:4]
            print(cls, fn, os.path.basename(f),
                  ";".join("%s(%d/%d %s%s)" % (h[2], h[0], h[1], h[3], "*" if h[4] else "") for h in out))


if __name__ == "__main__":
    main()
