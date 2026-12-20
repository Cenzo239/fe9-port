#!/usr/bin/env python3
"""Calls in draft functions whose argument count differs from what the callee reads.

  tools/implicit_args.py --json build/match/arity.json
  tools/call_arity.py build/match/arity.json [fn ...]

For every call `fn_X(...)` / `SDKName(...)` in a draft (build/c_coverage.json, or the listed
functions) the argument count is compared with the callee's arity from implicit_args.py:
with a prototype in scope ints and floats separately (FEW / MORE), without one (`T fn_X();`,
m2c drafts) only the total (FEW? / MORE?). For FEW lines the original asm of the caller is
read at every `bl callee`: STRONG means a missing argument register is written in the block
right before the call (the original clearly passes it), weak means it is not (the value is
already there: the caller's own parameter, a field loaded for a compare, the result of the
previous call: read the asm window and pass exactly that). Port-prep round 10 fixed 33 drafts
from this list (MATCHING.md).

Arity caveats: a callee that only forwards its arguments through `bctrl` (vtable thunks such
as fn_8005AC24) or reads them after a jump table (fn_80022DAC) or after `bl _savegpr_N`
(fn_8025A14C) is under-counted, so MORE lines for those are not fake arguments;
PSMTXMultVec and other paired-single SDK code are over-counted.
"""
import sys, os, re, json, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import eqperm  # noqa: E402
import draft_triage as dt  # noqa: E402
ROOT = dt.ROOT
os.chdir(ROOT)
cov = json.load(open("build/c_coverage.json"))
ar = json.load(open(sys.argv[1]))
NAMES = sys.argv[2:] or cov["functions"]["draft"]
def split(pl):
    out=[];d=0;cur=""
    for ch in pl:
        if ch in "([{": d+=1
        elif ch in ")]}": d-=1
        if ch=="," and d==0: out.append(cur);cur=""
        else: cur+=ch
    if cur.strip(): out.append(cur)
    return out
def isfloat(p): return bool(re.match(r"^\s*(const\s+)?(f32|f64|float|double|Mtx|Vec)\b(?!\s*\*)", p.strip()))
def protos(text, callee):
    r=[]
    for m in re.finditer(r"(?:^|[;{}\n])\s*(?:extern\s+|static\s+)?[A-Za-z_][\w \t\*]*?\b%s\s*\(([^;{}]*?)\)\s*;"%callee, text):
        r.append((m.start(), m.group(1)))
    return r
def calls(body, callee):
    for m in re.finditer(r"\b%s\s*\("%callee, body):
        # skip prototypes: preceded by type word on same statement
        pre=body[max(0,m.start()-60):m.start()]
        i=m.end();d=1
        while i<len(body) and d:
            if body[i]=="(": d+=1
            elif body[i]==")": d-=1
            i+=1
        after=body[i:i+3].lstrip()
        st=re.search(r"[;{}\n]\s*([^;{}\n]*)$", pre)
        lead=st.group(1) if st else pre
        if re.match(r"^(extern\s+|static\s+)?(const\s+)?(void|s8|u8|s16|u16|s32|u32|int|char|f32|f64|float|double|struct\s+\w+|\w+_t|BOOL|unsigned|signed|long|short)\b[\w\s\*]*$", lead) and after.startswith(";") and not re.search(r"=",lead):
            continue
        yield body[m.end():i-1]
out=[]
for fn in NAMES:
    src=cov["files"].get(fn)
    if not src or not os.path.exists(src): continue
    t=open(src).read()
    d=eqperm.find_def(t,fn)
    if not d: continue
    body=t[d[0]:d[1]]
    seen=set()
    for m in re.finditer(r"\b(fn_[0-9A-F]{8}|[A-Z][A-Za-z0-9_]+)\s*\(", body):
        c=m.group(1)
        if c in seen or c==fn or c not in ar: continue
        seen.add(c)
        need_i,need_f=ar[c]
        ps=protos(body,c) or protos(t[:d[0]],c)
        pr=None
        if ps:
            pl=ps[-1][1]; pp=split(pl)
            if pp==["void"]: pp=[]
            if any("..." in p for p in pp): continue
            if pl.strip()=="": pp=None
            pr=None if pp is None else (sum(1 for p in pp if not isfloat(p)), sum(1 for p in pp if isfloat(p))) if pp is not None else None
        for a in calls(body,c):
            args=split(a)
            n=len(args)
            if pr:
                ni,nf=pr
                if n!=ni+nf: out.append((fn,src,c,"NARG proto=%s call=%d"%(pr,n),a.strip()[:80])); continue
            else:
                if n<need_i+need_f: out.append((fn,src,c,"FEW? have=%d,0 need=%d,%d"%(n,need_i,need_f),a.strip()[:80]))
                elif n>need_i+need_f: out.append((fn,src,c,"MORE? have=%d,0 need=%d,%d"%(n,need_i,need_f),a.strip()[:80]))
                continue
            if ni<need_i or nf<need_f: out.append((fn,src,c,"FEW have=%d,%d need=%d,%d"%(ni,nf,need_i,need_f),a.strip()[:80]))
            elif ni>need_i or (pr and nf>need_f): out.append((fn,src,c,"MORE have=%d,%d need=%d,%d"%(ni,nf,need_i,need_f),a.strip()[:80]))
STORE = lambda mn: mn.startswith("st") or mn.startswith("cmp") or mn.startswith("b") or mn in ("mtctr", "mtlr")
cache = {}
for fn, src, c, info, args in out:
    m = re.search(r"have=(\d+),(\d+) need=(\d+),(\d+)", info)
    tag = ""
    if info.startswith("FEW") and m:
        hi, hf, ni, nf = map(int, m.groups())
        missing = ["r%d" % (3 + k) for k in range(hi, ni)] + ["f%d" % (1 + k) for k in range(hf, nf)]
        if fn not in cache:
            cache[fn] = subprocess.run(["python3", "tools/fnasm.py", fn], capture_output=True, text=True).stdout.splitlines()
        lines = cache[fn]
        setcnt = 0
        for i, L in enumerate(lines):
            if re.search(r"\bb(l)? %s$" % re.escape(c), L):
                wrote = set()
                for s in reversed(lines[:i]):
                    if s.startswith(".L") or s.startswith(".fn"):
                        break
                    ins = s.split("*/")[-1].strip()
                    mn, _, ops = ins.partition(" ")
                    if mn.startswith("b"):
                        break
                    regs = re.findall(r"\b([rf]\d+)\b", ops.split("#")[0])
                    if regs and not STORE(mn):
                        wrote.add(regs[0])
                if any(r in wrote for r in missing):
                    setcnt += 1
        tag = "STRONG" if setcnt else "weak"
    print("\t".join((fn, src, c, info, tag, args)))
