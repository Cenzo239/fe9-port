#!/usr/bin/env python3
"""tools/vt.py FILE FN OLD NEW1 [NEW2 ...]: try textual variants of a draft.
Replaces OLD by each NEW in FILE (a temp copy next to it), runs check_func and
prints "OK" or the number of differing words for FN. --fepor is passed for
src/fepor files. The first variant that matches is written back with -w."""
import sys, os, re, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = [a for a in sys.argv[1:] if a != "-w"]
write = "-w" in sys.argv
path, fn, old = args[0], args[1], args[2]
src = open(path).read()
assert old in src, "OLD not found"
ext = os.path.splitext(path)[1]
tmp = os.path.join(os.path.dirname(path), "vt_tmp" + ext)
for new in args[3:]:
    open(tmp, "w").write(src.replace(old, new))
    cmd = [sys.executable, os.path.join(ROOT, "tools/check_func.py"), tmp, "--only", fn]
    if "/fepor/" in os.path.abspath(path):
        cmd.append("--fepor")
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    m = re.search(r"^  (OK   %s|DIFF %s: (\d+ of \d+) words|DIFF %s: size.*)" % (fn, fn, fn), r.stdout, re.M)
    res = "COMPILE FAILED" if "COMPILE FAILED" in r.stdout else (m.group(0).strip() if m else r.stdout[-200:])
    m2 = re.search(r"DIFF %s: (\d+ of \d+) words" % fn, r.stdout)
    if m2 and "size" in res:
        res += " / " + m2.group(1)
    print("%-28s | %s" % (res[:28], new[:120].replace("\n", " ")))
    if res.startswith("OK") and write:
        open(path, "w").write(src.replace(old, new))
        print("written")
        break
os.remove(tmp)
