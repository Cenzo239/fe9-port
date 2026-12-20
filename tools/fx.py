#!/usr/bin/env python3
"""tools/fx.py fn_X [-s] [-n]: locate fn_X in src/ (fepor or game unit), print its
source (with line numbers, plus the pragma lines in force just before it) and the
check_func -d diff. -s: source only, -n: diff only."""
import sys, os, re, subprocess, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from patch_fepor import find_def
name = sys.argv[1]
opts = sys.argv[2:]
hit = None
for f in glob.glob(ROOT + "/src/fepor/**/*.c", recursive=True) + glob.glob(ROOT + "/src/game/**/*.c*", recursive=True):
    code = open(f, errors="replace").read()
    if name not in code:
        continue
    d = find_def(code, name)
    if d:
        hit = (f, code, d)
        break
if not hit:
    sys.exit("no definition of " + name)
f, code, (a, b) = hit
rel = os.path.relpath(f, ROOT)
l0 = code.count("\n", 0, a) + 1
if "-n" not in opts:
    print("==", rel, "line", l0)
    pre = code[:a].split("\n")[-12:]
    for l in pre:
        if l.startswith("#pragma"):
            print("   ", l)
    for i, l in enumerate(code[a:b].rstrip("\n").split("\n")):
        print("%5d %s" % (l0 + i, l))
if "-s" not in opts:
    cmd = ["python3", "tools/check_func.py", rel, "-d", "--only", name]
    if "/fepor/" in rel:
        cmd.insert(3, "--fepor")
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    print(r.stdout[-6000:], r.stderr[-2000:])
