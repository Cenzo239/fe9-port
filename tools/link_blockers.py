#!/usr/bin/env python3
"""Rank the unmatched functions that keep matched code from linking.

Every original translation unit that converts ints to floats has one
0x4330000080000000 (or 0x4330000000000000) constant in its .sdata2 pool. A C
unit can only own that constant when every function using it is in C and
matches, so matched functions sharing the constant with unmatched ones
can't link. For each such constant this prints the matched, unlinked bytes
that wait on it (first column) and the unmatched functions in the span of its
users (name, size, objdiff %), best ratio first.

Needs a current build (report.json). usage: tools/link_blockers.py [N]
"""
import re,json,collections
exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])
words=read_dol(DOL)
fn=[];sd2=[]
for l in open(SYMBOLS):
    m=re.match(r"(\S+) = (\S+):0x([0-9A-F]+);.*size:0x([0-9A-F]+)",l)
    if not m: continue
    a=int(m.group(3),16);sz=int(m.group(4),16)
    if m.group(2)=='.text' and 'type:function' in l: fn.append((a,sz,m.group(1)))
    if m.group(2)=='.sdata2': sd2.append((a,sz))
fn.sort()
r=json.load(open('build/GFEE01/report.json'))
st={};lk={}
for u in r['units']:
    c=u.get('metadata',{}).get('complete',False)
    for f in u.get('functions',[]): st[f['name']]=f.get('fuzzy_match_percent',0); lk[f['name']]=c
MAG={0x4330000080000000,0x4330000000000000}
magic=set(a for a,sz in sd2 if sz==8 and ((words.get(a,0)<<32)|words.get(a+4,0)) in MAG)
users=collections.defaultdict(set)
for a,sz,n in fn:
    for ia in range(a,a+sz,4):
        w=words.get(ia,0)
        if (w>>26) in (50,48,52,54) and ((w>>16)&31)==2 and R2+sext(w&0xFFFF,16) in magic: users[R2+sext(w&0xFFFF,16)].add(a)
rows=[]
for m,us in users.items():
    span=[(a,sz,n) for a,sz,n in fn if min(us)<=a<=max(us)]
    bad=[(n,sz,st.get(n,0)) for a,sz,n in span if st.get(n,0)<100]
    gain=sum(sz for a,sz,n in span if st.get(n,0)==100 and not lk.get(n))
    if bad and gain: rows.append((gain,len(bad),bad))
rows.sort(key=lambda x:-x[0]/max(1,sum(b[1] for b in x[2])))
uniq={tuple(b[0] for b in bad):(g,k) for g,k,bad in rows}
print("matched, unlinked bytes waiting:",sum(g for g,k in uniq.values()),"in",len(uniq),"translation units")
print("units blocked by one function:",sum(1 for g,k in uniq.values() if k==1),"bytes",sum(g for g,k in uniq.values() if k==1))
seen=set()
for g,k,bad in rows:
    key=tuple(b[0] for b in bad)
    if key in seen: continue
    seen.add(key)
    if len(seen)>(int(sys.argv[1]) if len(sys.argv)>1 else 40): break
    print(g, ' '.join(f"{n}({sz:#x},{p:.1f}%)" for n,sz,p in bad))
