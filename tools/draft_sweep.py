#!/usr/bin/env python3
"""Run one of the equivalent-function sweeps over the drafts instead.

  tools/draft_sweep.py tmp|sig|s8|alias [--apply] [FN ...]

Loads tools/<name>_sweep.py, swaps its EQUIVALENT.tsv loop for the drafts of
build/c_coverage.json (tools/fnrows.py, wip files skipped) and its acceptance test for
fnrows.better (exact, a better class, or the same class with fewer classdiff words), and puts
its variants under build/match/draft_<name>/ instead of build/match/<name>_sweep/. The sweep
files themselves are not changed. Check every applied change with obj_baseline afterwards: the
fuzzy score of a draft can still drop when its word count falls.
Variants are scored by objdiff's fuzzy match of the function (fnrows.use_fuzzy; `score a -> b`
is (100 - match %) * 1000, lower is better); --eqperm keeps eqperm's instruction count.
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
name = sys.argv.pop(1)
sys.argv.append("--drafts")
path = os.path.join(HERE, "%s_sweep.py" % name)
src = open(path).read()
loop = re.compile(r'for l in open\("docs/EQUIVALENT.tsv"\):\n(\s+)if l.startswith\("#"\): continue\n\s+fn, cls, w, sz, src = l.rstrip\("\\n"\).split\("\\t"\)\n')
src, n = loop.subn(lambda m: "for fn, cls, w, sz, src in fnrows.rows():\n", src)
assert n == 1, "loop not found in " + path
src = src.replace('"build/match/%s_sweep"' % name, '"build/match/draft_%s"' % name)
src = re.sub(r"\nimport classdiff[^\n]*\n", "\nimport classdiff  # noqa: E402\nimport fnrows  # noqa: E402\n", src, count=1)
src = src.replace("ok = ok and better(lines, fn)", "ok = ok and fnrows.better(lines, fn)")
if name == "alias":
    # its inline test: replace with fnrows.better
    src = re.sub(r"mine = \[x for x in lines if x.startswith\(fn \+ \" \"\)\]\n\s+if ok and mine and[^\n]*\n[^\n]*\n[^\n]*\n[^\n]*\n",
                 "ok = ok and fnrows.better(lines, fn)\n", src)
for w in ('open(src, "w").write(new)',):
    assert w in src, w
src = src.replace('open(src, "w").write(new)', 'fnrows.safe_write(src, t, new)')
sys.path.insert(0, HERE)
if "--eqperm" not in sys.argv:  # drafts: score by objdiff fuzzy (fnrows.use_fuzzy), not eqperm rows
    src = src.replace("import eqperm  # noqa: E402\n", "import eqperm  # noqa: E402\nimport fnrows as _fr; _fr.use_fuzzy(eqperm)\n", 1)
    assert "_fr.use_fuzzy" in src
    src = src.replace("s1 < 9999", "s1 < 9999999")
sys.argv[0] = path
exec(compile(src, path, "exec"), {"__name__": "__main__", "__file__": path})
