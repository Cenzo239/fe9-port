#!/usr/bin/env python3
# cmp.py out.s dol.s fname_dol fname_c : compare instructions ignoring relocation names
import re,sys
def fn(path,name):
    out=[];p=False
    for l in open(path):
        if re.match(r'\.fn '+name+r'(__\w*)?,',l): p=True; continue
        if l.startswith('.endfn '+name): break
        if p and l.startswith('/*'):
            i=l.split('*/',1)[1].strip()
            i=re.sub(r'"?@?[A-Za-z_$@0-9.]+"?@(ha|l|sda21)',r'S@\1',i)
            i=re.sub(r'\bbl \S+','bl F',i); i=re.sub(r'\.L_[0-9A-F]+','L',i)
            out.append(i)
    return out
a=fn(sys.argv[1],sys.argv[3]);b=fn(sys.argv[2],sys.argv[3])
bad=sum(1 for x,y in zip(a,b) if x!=y)+abs(len(a)-len(b))
print(sys.argv[3],len(a),len(b),'diff',bad)
if bad:
    import difflib
    for l in difflib.unified_diff(a,b,lineterm='',n=1): print(l)
