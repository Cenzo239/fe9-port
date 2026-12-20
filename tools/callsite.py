#!/usr/bin/env python3
"""Show the code before each call whose argument registers differ (check_equiv --args).

Usage: tools/callsite.py FILE FN [N]   (N instructions of context, default 10; ours on the right)
"""
import sys, os, re, subprocess, shlex, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_func as cf, check_equiv as ce, check_regs
src, fn = sys.argv[1], sys.argv[2]
N = int(sys.argv[3]) if len(sys.argv) > 3 else 10
nf = check_regs.ninja_flags(src)
if nf: ccname, flags = nf
else: ccname, flags = "GC/2.6", (cf.FEPOR_FLAGS if "src/fepor" in os.path.abspath(src) else cf.DEFAULT_FLAGS)
cc = os.path.join(cf.ROOT, "build/compilers", ccname, "mwcceppc.exe")
tmp = tempfile.mkdtemp()
obj = tmp + "/o.o"
r = subprocess.run([cf.WIBO, cc, *shlex.split(flags), "-c", src, "-o", obj], capture_output=True, text=True)
if not os.path.exists(obj): print(r.stdout, r.stderr); sys.exit(1)
subprocess.run([ce.DTK, "elf", "disasm", obj, tmp + "/o.s"], capture_output=True)
text = open(tmp + "/o.s").read()
m = re.search(r"^\.fn %s, \w+\n(.*?)^\.endfn %s$" % (fn, fn), text, re.M | re.S)
ours = m.group(1); orig = ce.asm_index()[fn]
badu = ce.compare_args(ours, orig); tg={b.split()[0].rsplit("#",1)[0] for b in badu}; bad = [b for b in ce.compare_args(ours, orig, True) if b.split()[0].rsplit("#",1)[0] in tg]
print("bad:", bad)
def sites(body):
    lines = [ce.STRIP_RE.sub("", l).strip() for l in body.split("\n")]
    lines = [l for l in lines if l and not l.startswith((".", "#"))]
    res = {}
    for i, l in enumerate(lines):
        p = l.replace(",", " ").split()
        if p[0] == "bctrl" or (p[0] == "bl" and len(p) > 1):
            t = "<indirect>" if p[0] == "bctrl" else p[1]
            res.setdefault(t, []).append(lines[max(0, i - N):i + 1])
    return res
so, sr = sites(ours), sites(orig)
for b in bad:
    t, k = b.split()[0].rsplit("#", 1); k = int(k) - 1
    print("=====", b)
    a = sr[t][k]; o = so.get(t, [[]] * (k + 1))[k]
    w = max(len(x) for x in a + ["x"]) + 2
    for i in range(max(len(a), len(o))):
        x = a[len(a) - max(len(a), len(o)) + i] if len(a) - max(len(a), len(o)) + i >= 0 else ""
        y = o[len(o) - max(len(a), len(o)) + i] if len(o) - max(len(a), len(o)) + i >= 0 else ""
        print(f"{x:<{w}}| {y}")
