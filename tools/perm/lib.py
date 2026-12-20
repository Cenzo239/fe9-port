import sys,os,re,subprocess,tempfile,shlex,glob
import os as _os
ROOT=_os.path.dirname(_os.path.dirname(_os.path.dirname(_os.path.abspath(__file__))))
# PoR game flags (cflags_game, GC/2.6); PERM_FEPOR=1 selects the fepor unit flags.
GAME_FLAGS='-nodefaults -proc gekko -fp hard -fp_contract on -Cpp_exceptions off -enum int -O4,p -inline auto -str reuse,pool,readonly -RTTI off -pragma "cats off" -pragma "warn_notinlined off" -maxerrors 1 -nosyspath -i include -i include/libc -i src/game -i src -DVERSION_GFEE01'
FEPOR_FLAGS='-nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto -pragma "cats off" -pragma "warn_notinlined off" -maxerrors 1 -nosyspath -RTTI off -fp_contract on -str reuse -multibyte -i include/fepor -i build/GFEE01/include -DBUILD_VERSION=0 -DVERSION_GFEE01 -DNDEBUG=1'
FLAGS=shlex.split(FEPOR_FLAGS if os.environ.get('PERM_FEPOR') else GAME_FLAGS)
CC=os.environ.get('PERM_CC','GC/2.6')
_cache={}
def origfn(name):
    if name in _cache: return _cache[name]
    for f in glob.glob(ROOT+"/build/GFEE01/asm/**/*.s",recursive=True):
        t=open(f).read()
        m=re.search(r"\.fn %s, .*?\n(.*?)\.endfn %s\b"%(name,name),t,re.S)
        if m:
            _cache[name]=parse(m.group(1)); return _cache[name]
    return None
def parse(txt):
    out=[]
    for l in txt.splitlines():
        m=re.match(r"\s*/\*.*?\*/\s*(.*)",l)
        n=(m.group(1) if m else l).strip()
        if not n or n.startswith('.') : continue
        n=re.sub(r"\s+"," ",n)
        n=re.sub(r"\.L_[0-9A-F]+","L",n)
        n=re.sub(r'"@\d+"','@K',n)
        n=re.sub(r'"?@?[A-Za-z_$@0-9.]+"?@(ha|l|sda21)',r'S@\1',n)
        out.append(n)
    return out
def compile_text(text,tmp=None,ext=".cpp"):
    os.makedirs(ROOT+"/build/tmp",exist_ok=True)
    tmp=tmp or tempfile.mkdtemp(dir=ROOT+"/build/tmp")
    src=tmp+"/t"+ext; open(src,"w").write(text)
    obj=tmp+"/o.o"
    if os.path.exists(obj): os.remove(obj)
    r=subprocess.run([ROOT+"/tools/wibo_guard",ROOT+"/build/compilers/"+CC+"/mwcceppc.exe",*FLAGS,"-c",src,"-o",obj],cwd=ROOT,capture_output=True,text=True,stdin=subprocess.DEVNULL)
    if not os.path.exists(obj): return None,r.stdout+r.stderr
    subprocess.run([ROOT+"/build/tools/dtk","elf","disasm",obj,tmp+"/o.s"],capture_output=True,text=True,stdin=subprocess.DEVNULL)
    return open(tmp+"/o.s").read(),None
def fn_of(s,fn):
    m=re.search(r"\.fn %s, .*?\n(.*?)\.endfn %s\b"%(fn,fn),s,re.S)
    return parse(m.group(1)) if m else None
def _unused(s,fn):
    m=re.search(r"\.fn %s, .*?\n(.*?)\.endfn %s\b"%(fn,fn),s,re.S)
    return parse(m.group(1)) if m else None
def score(s,fn):
    """Number of differing instructions (difflib alignment, so an inserted or
    missing instruction costs 1 instead of shifting everything after it)."""
    import difflib
    a=fn_of(s,fn); b=origfn(fn)
    if a is None: return 9999
    d=0
    for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
        if tag!='equal': d+=max(i2-i1,j2-j1)
    return d
