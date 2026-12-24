#!/usr/bin/env python3
"""vcallargs.py: virtual calls of the game C that pass fewer arguments than the console code.

    python3 -I tools/port/vcallargs.py [BINARY]        (default build/port-gfx-poison/fe9_host)

BINARY is an arm64 build with -DFE9_VCALL_POISON (port/include/fe9/vcall.h): every virtual call
there carries its slot and its number of integer arguments. They are compared per function and
slot with the asm split (../decomp/build/GFEE01/asm). A register the C does not pass counts when
  SET    the console code wrote it before the bctrl and nothing else read it (a sure argument);
  PARAM  it still holds the function's own argument, and a function at that slot reads it;
  THRU   the same, but the C function has no such parameter (its own caller may drop it too).
SAME CLASS: the function sits in a vtable and calls through its own r3, so the callee is known.
Without it, "read a/b" says how many of all functions at that slot read the register: PARAM and
THRU hits must then be read by hand; a low share does not make a hit wrong (fn_801439F0, 17/59).
RAW    slots the asm calls but the binary does not (C that calls a pointer without fe9_vcall).
Run it from the repo root after host_build.sh (build/port-host/tu/defs.tsv)."""
import re,sys,glob,collections,subprocess
A="../decomp/build/GFEE01/asm"
BIN=sys.argv[1] if len(sys.argv)>1 else "build/port-gfx-poison/fe9_host"
fn={}; vt={}
for f in glob.glob(A+"/**/*.s",recursive=True):
    cur=None; ob=None
    for l in open(f,errors="replace"):
        if l.startswith(".fn "): cur=l.split()[1].rstrip(","); body=[]; continue
        if l.startswith(".endfn"):
            if cur not in fn: fn[cur]=body
            cur=None; continue
        if l.startswith(".obj "): ob=l.split()[1].rstrip(","); ol=[]; continue
        if l.startswith(".endobj"):
            if ob and any(x.startswith("fn_") for x in ol): vt[ob]=ol
            ob=None; continue
        if cur:
            l=re.sub(r"/\*.*?\*/","",l).strip()
            if l: body.append(l)
        elif ob:
            m=re.match(r"\s*\.4byte (\S+)",l)
            if m: ol.append(m[1])
regs=lambda s:[int(x) for x in re.findall(r"\br(\d+)\b",s)]
STORE=re.compile(r"^(st|psq_st|cmp|mt|dcb|b|tw)")
def rw(l):
    p=l.split(None,1); op=p[0]; a=regs(p[1]) if len(p)>1 else []
    if op.endswith(":") or not a: return set(),set()
    if op=="lmw": return set(a[1:]),set(range(a[0],32))
    if STORE.match(op):
        w=set()
        if re.match(r"st\w*u(x)?$",op) and op not in("stfdu",): w={a[-1]} if not op.endswith("x") else {a[1]}
        return set(a),w
    return set(a[1:]) , ({a[0]} if not op.startswith("lf") and not op.startswith("psq_l") else set())
memo={}
def live(f,d=0):
    "integer argument registers f reads (straight on to its first call on every path)"
    if f in memo: return memo[f]
    memo[f]=set(); b=fn.get(f)
    if b is None or d>6: return set()
    lab={l[:-1]:i for i,l in enumerate(b) if l.endswith(":")}
    out=set(); seen={}
    st=[(0,frozenset())]
    while st:
        i,w=st.pop()
        while i<len(b):
            if seen.get(i) is not None and seen[i]<=w: break
            seen[i]=w if i not in seen else seen[i]&w
            l=b[i]
            if l.endswith(":"): i+=1; continue
            op=l.split()[0]
            if op=="bl":
                t=l.split()[1]; out|={r for r in live(t,d+1) if r not in w}; w=w|set(range(3,13)); i+=1; continue
            if op in("bctrl","blrl"): w=w|set(range(3,13)); i+=1; continue
            if op=="blr" or op=="bctr": break
            r,ww=rw(l); out|={x for x in r if 3<=x<=10 and x not in w and not (op.startswith("st") and l.endswith("(r1)") )} if not re.match(r"b",op) else set()
            if op.startswith("st") and l.endswith("(r1)"): out|={x for x in r if 3<=x<=10 and x not in w}
            w=w|frozenset(ww)
            if op[0]=="b":
                t=l.split()[-1]
                if t in lab: st.append((lab[t],w))
                if op=="b": break
            i+=1
    memo[f]=out; return out
inv=collections.defaultdict(list)
for v,ol in vt.items():
    for k,x in enumerate(ol):
        if x.startswith("fn_"): inv[x].append((v,k*4))
slotf=collections.defaultdict(set)
for v,ol in vt.items():
    if len(ol)>2 and ol[0]=="0x00000000" and ol[1]=="0x00000000":
        for k,x in enumerate(ol):
            if x.startswith("fn_"): slotf[k*4].add(x)
def calls(f):
    b=fn[f]; res=[]; state={r:"entry" for r in range(3,11)}; ent3={3}; vtreg={}; slot=None; selfobj=False; jumped=False
    for l in b:
        if l.endswith(":"): continue
        op=l.split()[0]
        m=re.match(r"lwz r(\d+), (0x[0-9a-f]+|\d+)\(r(\d+)\)",l)
        if m:
            d,o,s=int(m[1]),int(m[2],0),int(m[3])
            if d==12 and s==12: slot=o
            elif d==12: selfobj=s in ent3
        if op in("bctrl","blrl"):
            if slot is not None: res.append((slot,dict(state),selfobj and 3 in ent3))
            for r in range(3,11): state[r]="stale"
            ent3-=set(range(3,13)); slot=None; continue
        if op=="bl":
            for r in range(3,11): state[r]="stale"
            ent3-=set(range(3,13)); continue
        mm=re.match(r"mr\.? r(\d+), r(\d+)$",l)
        r,w=rw(l)
        for x in r:
            if state.get(x)=="ARG": state[x]="set"
        for x in w:
            if 3<=x<=10: state[x]="ARG"
            if mm and int(mm[2]) in ent3: ent3.add(x)
            else: ent3.discard(x)
    return res
# a callee that only hands its own register on to another virtual reads it too: fixpoint
allc={f:calls(f) for f in fn if any("bctrl" in l for l in fn[f])}
def cands(f,sl,selfo):
    c=set()
    if selfo:
        for v,_ in inv[f]:
            k=sl//4
            if k<len(vt[v]) and vt[v][k].startswith("fn_"): c.add(vt[v][k])
    return c or slotf.get(sl,set())
for f in list(fn): live(f)
ch=True
while ch:
    ch=False
    for f,cs in allc.items():
        for sl,st,selfo in cs:
            c=cands(f,sl,selfo)
            if not c or (not (selfo and inv[f]) and len(c)>12): continue
            for r in range(4,8):
                if st[r]=="entry" and r not in memo[f] and any(r in memo.get(x,()) for x in c):
                    memo[f]=memo[f]|{r}; ch=True
# binary: the marker pair movz x1,#slot / movz x1,#n / movz x1,#0x5a5a,lsl #48
host=collections.defaultdict(lambda: collections.defaultdict(list)); cur=None; q=[]; sub=collections.defaultdict(list)
for l in subprocess.run(["otool","-tv",BIN],capture_output=True,text=True).stdout.splitlines():
    if l.startswith("_") and l.endswith(":"): cur=l[1:-1]; q=[]; continue
    m=re.search(r"\tmovz?\tx1, #(0x[0-9a-f]{1,4}|\d+)$",l)
    if m: q=(q+[int(m[1],0)])[-2:]; continue
    if re.search(r"\tx1, #0x5a5a, lsl #48$|\tx1, #0x5a5a000000000000$|\tx1, #6510615555426900480$",l) and len(q)==2: host[cur][q[0]].append(q[1])
    m=re.search(r"\tbl?\t(__Z\w+)$",l)   # an inline method the compiler kept as a function of its own
    if m: sub[cur].append(m[1])
    q=[]
for f in [x for x in sub if not x.startswith("_Z")]:
    for t in sub[f]:
        for sl,n in host.get(t[1:],{}).items(): host[f][sl]+=n
par={}
for l in open("build/port-host/tu/defs.tsv"):
    p=l.rstrip("\n").split("\t")
    if len(p)>2 and p[1]!="?":
        ps=[x.strip() for x in p[2].split(",")] if p[2].strip() not in("","void") else []
        par[p[0]]=sum(1 for x in ps if not(re.search(r"\b(f32|f64|float|double)\b",x) and "*" not in x))
rep=[]; raw=[]; tot=0
for f in sorted(fn):
    n_b=sum(1 for l in fn[f] if l.split()[0] in("bctrl","blrl"))
    if not n_b or f not in par: continue
    per=collections.defaultdict(list); cs=allc.get(f) or calls(f)
    for sl,st,so in cs: per[sl].append((st,so))
    for sl,L in sorted(per.items()):
        tot+=len(L); have=host.get(f,{}).get(sl)
        if not have: raw.append((f,sl,[max([r-3 for r in range(4,9) if st[r]=="ARG"] or [0]) for st,_ in L])); continue
        n=min(have); reg=4+n; why=set()
        for st,so in L:
            c=cands(f,sl,so); rd=[x for x in c if reg in memo.get(x,())]
            same=" SAME CLASS" if so and inv[f] else ""
            k=("SET" if st[reg]=="ARG" else ("PARAM" if par[f]>=reg-2 else "THRU") if st[reg]=="entry" and rd else None) if reg<9 else None
            if k: why.add((k+same,len(rd),len(c)))
        # different objects can share a slot number: a hit needs more long calls in the asm than in the C
        for w,a,b in why: rep.append((w,f,sl,sorted(have),len(L),a,b))
for w,f,sl,h,l,a,b in sorted(rep): print("%s %s slot %#x: C passes %s, %d call(s) in the asm, read %d/%d"%(w,f,sl,h,l,a,b))
for f,sl,n in raw: print("RAW %s slot %#x: arguments set in the asm %s"%(f,sl,n))
print("%d virtual calls in the asm, %d marked calls in the binary"%(tot,sum(len(x) for d in host.values() for x in d.values())))
