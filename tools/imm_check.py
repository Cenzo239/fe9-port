#!/usr/bin/env python3
"""Integer immediates a draft uses that the original does not (and the reverse).

  tools/imm_check.py [fn ...]

For every draft (or the listed functions) the set of immediate values of li, lis, cmpwi,
cmplwi, ori, oris, xori, andi., andis. and mulli (relocated operands, the 0x4330 /
xoris 0x8000 int-to-float idiom excluded) is compared with the original's; a line is printed
when a value occurs on one side only. Uses the built object when it is newer than the source
(like tools/float_check.py), else compiles the file. Over the equivalents it prints nothing,
so every line is a lead: a wrong constant, a missing case of a switch (case bounds show up as
compare immediates), an index computed from different strides (m2c f32 rows vs byte
offsets: `mulli 0xc` vs `mulli 0x30`), or a constant the original stores where the draft
computes it (fn_801BEDC4 `right - x` vs 0x130).
"""
import sys, os, json, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import float_check as fc  # noqa: E402  (chdir to the project root, object cache)
import draft_triage as dt  # noqa: E402
MN={"li","lis","cmpwi","cmplwi","ori","oris","xori","xoris","andi.","andis.","mulli"}
def imms(ins):
    c=collections.Counter()
    for _,s in ins:
        mn,_,ops=s.partition(" ")
        if mn not in MN: continue
        if "@" in ops: continue
        v=ops.split(",")[-1].strip()
        try: n=int(v,0)
        except ValueError: continue
        if mn in("xoris",) and n==0x8000: continue
        if mn=="lis" and n==0x4330: continue
        c[(mn.rstrip("."), n)]+=1
    return c
cov=json.load(open("build/c_coverage.json")); idx=dt.asm_index()
names=sys.argv[1:] or cov["functions"]["draft"]
for fn in names:
    src=cov["files"].get(fn)
    if not src or fn not in idx: continue
    t=fc.object_text(src)
    if t is None: continue
    fns=dt.parse_fns(t)
    if fn not in fns: continue
    a,b=imms(fns[fn]),imms(idx[fn])
    # compare values ignoring mnemonic, by set
    va=collections.Counter(); vb=collections.Counter()
    for (m,n),k in a.items(): va[n]+=k
    for (m,n),k in b.items(): vb[n]+=k
    oa=set(va)-set(vb); ob=set(vb)-set(va)
    if oa or ob:
        print("%s\t%s\tours-only %s\torig-only %s"%(fn,src,sorted(hex(x) for x in oa),sorted(hex(x) for x in ob)),flush=True)
