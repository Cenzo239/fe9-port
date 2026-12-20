# pool.py ADDR LEN : dump string pool as C literals (one per NUL-terminated string)
import sys
sys.path.insert(0,'tools')
from check_func import dol_reader
read=dol_reader()
a=int(sys.argv[1],16); n=int(sys.argv[2],16)
d=read(a,n)
i=0
while i<n:
    j=d.index(b'\0',i) if b'\0' in d[i:] else n
    s=d[i:j]
    # padding: strings are 4-aligned? print offset
    esc=''.join(chr(c) if 32<=c<127 and c not in (34,92) else '\\x%02x""'%c for c in s)
    print('/* +0x%03X */ "%s",'%(i,esc))
    i=j+1
