#!/usr/bin/env python3
"""tools/pd.py FILE FN: permute the `;`-separated declarations between /*ORDER*/ and
/*END*/ in FILE until FN matches (check_func, --fepor for src/fepor files). The
winning order is written back without the markers; otherwise the best scores are
printed. At most 720 orders (6 declarations)."""
import sys, os, re, itertools, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
path, fn = sys.argv[1], sys.argv[2]
src = open(path).read()
a = src.index("/*ORDER*/"); b = src.index("/*END*/")
decls = [d.strip() + ";" for d in src[a + 9:b].split(";") if d.strip()]
tmp = os.path.join(os.path.dirname(path), "pd_tmp" + os.path.splitext(path)[1])
res = []
for p in itertools.permutations(decls):
    new = src[:a] + " ".join(p) + src[b + 7:]
    open(tmp, "w").write(new)
    cmd = [sys.executable, os.path.join(ROOT, "tools/check_func.py"), tmp, "--only", fn]
    if "/fepor/" in os.path.abspath(path):
        cmd.append("--fepor")
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    if re.search(r"^  OK   %s\b" % fn, r.stdout, re.M):
        open(path, "w").write(new)
        print("OK:", " ".join(p))
        break
    m = re.search(r"DIFF %s: (\d+) of" % fn, r.stdout)
    res.append((int(m.group(1)) if m else 999, " ".join(p)))
else:
    for s in sorted(res)[:5]:
        print(*s)
os.remove(tmp)
