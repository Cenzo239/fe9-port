#!/usr/bin/env python3
"""Host data generator of the PoR port (P2, fe9_host): every game data object as a host C
definition, placed at an absolute address in the 4 GB game window, plus stubs for every
symbol still unresolved. Taken over from the RD port (fe10-decomp, branch port-plan,
tools/port/gen_data.py class HostGen) and adapted to GFEE01.

Input:  the dtk asm split of the MWCC build (FE9_ASM_DIR, else build/GFEE01/asm of this
        checkout, else ../decomp/build/GFEE01/asm), config/GFEE01/symbols.txt + splits.txt,
        orig/GFEE01/sys/main.dol (objects not in the asm, .ctors).
Output: build/ only (game data must never be committed).

Called by tools/port/host_link.py with the symbol sets of the selected objects. Standalone:

    python3 -I tools/port/gen_data.py --survey [--out-dir DIR]

classifies the whole game data universe as if no object defined anything (kind counts for
docs/port/P2_LINK.md) and writes host_data.c / host_stubs.c / data_report.txt to DIR
(default build/port-host/survey).

Kinds (host forms):
  bss       zero window memory, twice the Wii size (host types may widen pointers)
  float     object made only of .float items: host float array (native byte order)
  double    object made only of .double items: host double array
  string    relocation-free C strings: bytes
  bytes     other relocation-free data: original big-endian bytes
  raw-dol   object known to symbols.txt only: bytes from main.dol, no relocations
  pointers  only relocated words (or zero words): host pointer array, 8 bytes per slot
  vtable    MWCC vtable {0, 0, fn...}: host slot array without the 8-byte header
  ptmf      MWCC pointer to non-virtual member function {delta, -1, fn} (12 bytes):
            host form {fn, 2*delta} (Itanium ABI as used on arm64)
  mixed     data words and pointer words: natural host struct, every pointer word a
            `void*` member (8-aligned), data runs as byte arrays (big-endian)
Pointers into widened objects get their addend translated to the host offset (pointer
table: slot*8, vtable: header dropped, mixed: through the member map).

Placement (RD P3 memory model, port/include/fe9/host.h): every object is an absolute symbol
at FE9_WIN_BASE + address. Objects whose host form has the GameCube size sit at their
GameCube address; widened ones (bss, pointers, vtable, ptmf, mixed) go to the widened
region 0x84000000-0x88000000. The initial contents are emitted as templates
(fe9_img_<name>) that fe9_host_init copies into the window (= __init_data).
"""
import argparse, bisect, glob, hashlib, os, re, shutil, struct, subprocess, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
# Linux x86-64 (docs/port/LINUX.md): ELF, SysV ABI, the RD Windows/Linux memory model (window at 0)
IS_LINUX = (sys.platform.startswith('linux') and not os.environ.get('FE9_TARGET_OS')) \
    or os.environ.get('FE9_TARGET_OS') == 'linux'
# Windows x64 (docs/port/WINDOWS.md): PE/COFF of LLVM-MinGW, Win64 ABI, the same memory model
IS_WIN = (sys.platform == 'win32' and not os.environ.get('FE9_TARGET_OS')) \
    or os.environ.get('FE9_TARGET_OS') == 'windows'
IS_X86 = IS_LINUX or IS_WIN
SYM_PFX = '' if IS_X86 else '_'
MAIN = os.path.join(os.path.dirname(ROOT), 'decomp')   # main checkout (read-only)
VERSION = 'GFEE01'

BARE_SECTIONS = ('.text', '.init', '.data', '.rodata', '.bss', '.sbss', '.sdata', '.sdata2', '.sbss2',
                 '.ctors', '.dtors')
DATA_SECS = ('.data', '.rodata', '.sdata', '.sdata2', '.bss', '.sbss', '.sbss2')
BSS_SECS = ('.bss', '.sbss', '.sbss2')
CIDENT = re.compile(r'^[A-Za-z_][A-Za-z0-9_]*$')
WIN_BASE = int(os.environ.get('FE9_WIN_BASE') or ('0' if IS_X86 else '0x500000000000'), 0)   # CMake option FE9_WIN_BASE
WIDE_BASE, WIDE_END = 0x84000000, 0x88000000                          # fe9/host.h FE9_WIDE_LO/HI
MEM1_LO, MEM1_HI = 0x80004000, 0x81800000
GAME_TEXT_END = 0x80201FC4    # end of the main game code block (Dolphin SDK after it)
SAME_SIZE_KINDS = ('raw-dol', 'string', 'bytes', 'float', 'double', 'wptrs', 'wmixed')
# P3: pointer tables and mixed objects in the GameCube layout at their GameCube address:
# 32-bit pointer words holding window addresses (functions: their GameCube text address,
# mapped to the host function by fe9_p32). Game code reads them through 32-bit slots
# (host_tu.py slot32 / wdecl / wstruct passes). FE9_HOST_LAYOUT=1: the P2 host forms.
WII_LAYOUT = not os.environ.get('FE9_HOST_LAYOUT')
# split units that are game code (compiled from src/game or src/fepor on the host)
GAME_UNIT_RE = re.compile(r'^(game|fepor)/')
# SDK groups (split unit path) whose stubs log once and return 0 instead of aborting:
# graphics, input, sound hardware, card, matrices, debug, GBA, THP. OS, DVD, runtime, MSL and
# game functions still abort (FE9_STUB_STRICT=1 makes the inert ones abort too).
INERT_RE = re.compile(r'^(dolphin/(gx|card|pad|si|ai|ar|dsp|mtx|vi|exi|db)/|thp/|gba/|OdemuExi2/|TRK_MINNOW_DOLPHIN/)')
# MSL functions that symbols.txt names by address (game code calls them as fn_X; the names
# are from the comments in src/MSL_C): forwarded to the host C library. fprintf
# (fn_80232058) is left a stub: the game passes MSL FILE objects (__files + n).
MSL_FORWARDS = {
    'fn_80232138': 'printf',
    'fn_802340D8': 'raise',
    'fn_80234198': 'strstr',
    'fn_80234524': 'atof',
    'fn_802355BC': 'atoi',
    'fn_80235B4C': 'acos',
    # MSL math kernels called by the game's MSL wrappers (pow, sqrt, fmod): host libm
    # (to the long double versions: the game defines its own pow/fmod wrappers, which call these)
    '__ieee754_pow': 'powl',
    '__ieee754_sqrt': 'sqrtl',
    '__ieee754_fmod': 'fmodl',
}
if sys.platform == 'win32':
    # Win64: long double is 80-bit and passed by reference, so the double arguments cannot go
    # straight to powl / fmodl: double wrappers in port/dol-extra/win_posix.cpp
    MSL_FORWARDS.update({'__ieee754_pow': 'fe9_win_pow', '__ieee754_sqrt': 'fe9_win_sqrt', '__ieee754_fmod': 'fe9_win_fmod'})


def asm_dir(root=ROOT):
    """the dtk asm split: FE9_ASM_DIR, else build/GFEE01/asm of this checkout (fresh split of
    the current splits.txt), else the main checkout's"""
    if os.environ.get('FE9_ASM_DIR'):
        return os.environ['FE9_ASM_DIR']
    for base in (root, MAIN):
        d = os.path.join(base, 'build', VERSION, 'asm')
        if os.path.isdir(d):
            return d
    raise SystemExit('gen_data: no dtk asm split (build/%s/asm): run configure.py + ninja in the main checkout' % VERSION)


def find_file(rel):
    for base in (ROOT, MAIN):
        p = os.path.join(base, rel)
        if os.path.exists(p):
            return p
    return None


def parse_asm_objects(adir):
    """name -> dict(section, items=[(kind, value)], file)  kind: bytes / float / double /
    reloc(target, addend); `.rel sym, .L_addr` words become ('reloc', (sym, '.L_addr'))
    (addend resolved by the caller from the label address). The first definition of a name
    wins."""
    objs = {}
    for path in sorted(glob.glob(os.path.join(adir, '**', '*.s'), recursive=True)):
        cur = None
        sec = None
        rel = os.path.relpath(path, adir)
        with open(path, encoding='utf-8', errors='replace') as f:
            for line in f:
                s = line.strip()
                if s.startswith('.section'):
                    sec = s.split()[1].rstrip(',')
                    continue
                if s in BARE_SECTIONS:
                    sec = s
                    continue
                if s.startswith('.rel ') and cur is not None:
                    t, lab = [x.strip() for x in s[5:].split(',')]
                    cur['items'].append(('reloc', (t, lab)))
                    continue
                if s.startswith('.obj '):
                    name = s.split()[1].rstrip(',')
                    cur = None if name in objs else {'section': sec, 'items': [], 'file': rel}
                    if cur is not None:
                        objs[name] = cur
                    continue
                if s.startswith('.endobj'):
                    cur = None
                    continue
                if cur is None or not s.startswith('.'):
                    continue
                d, _, arg = s.partition(' ')
                if d not in ('.string', '.ascii', '.asciz'):
                    arg = arg.split('#')[0]
                arg = arg.strip()
                if d == '.4byte':
                    for a in arg.split(','):
                        a = a.strip()
                        if re.match(r'^-?(0x[0-9A-Fa-f]+|\d+)$', a):
                            cur['items'].append(('bytes', struct.pack('>I', int(a, 0) & 0xFFFFFFFF)))
                        else:
                            a = a.replace('"', '')
                            m = re.match(r'^(\S+?)([+-](0x[0-9A-Fa-f]+|\d+))?$', a)
                            add = int(m.group(2).replace(' ', ''), 0) if m.group(2) else 0
                            cur['items'].append(('reloc', (m.group(1), add)))
                elif d == '.2byte':
                    for a in arg.split(','):
                        cur['items'].append(('bytes', struct.pack('>H', int(a.strip(), 0) & 0xFFFF)))
                elif d == '.byte':
                    cur['items'].append(('bytes', bytes(int(a.strip(), 0) & 0xFF for a in arg.split(','))))
                elif d in ('.string', '.asciz'):
                    cur['items'].append(('bytes', parse_cstring(arg) + b'\0'))
                elif d == '.ascii':
                    cur['items'].append(('bytes', parse_cstring(arg)))
                elif d == '.float':
                    cur['items'].append(('float', struct.pack('>f', float(arg))))
                elif d == '.double':
                    cur['items'].append(('double', struct.pack('>d', float(arg))))
                elif d == '.skip':
                    cur['items'].append(('bytes', b'\0' * int(arg.split(',')[0], 0)))
                elif d == '.string16':
                    cur['items'].append(('bytes', parse_cstring(arg).decode('latin-1').encode('utf-16-be') + b'\0\0'))
    return objs


def parse_cstring(arg):
    s = arg.strip()
    assert s[0] == '"' and s[-1] == '"', arg
    s = s[1:-1]
    out = bytearray()
    i = 0
    while i < len(s):
        c = s[i]
        if c == '\\':
            n = s[i + 1]
            if n in '01234567':
                j = i + 1
                while j < len(s) and j < i + 4 and s[j] in '01234567':
                    j += 1
                out.append(int(s[i + 1:j], 8))
                i = j
                continue
            if n == 'x':
                j = i + 2
                while j < len(s) and s[j] in '0123456789abcdefABCDEF':
                    j += 1
                out.append(int(s[i + 2:j], 16) & 0xFF)
                i = j
                continue
            out += {'n': b'\n', 't': b'\t', 'r': b'\r', '"': b'"', '\\': b'\\', 'b': b'\b', 'f': b'\f'}.get(n, n.encode())
            i += 2
            continue
        out += c.encode('latin-1')
        i += 1
    return bytes(out)


def load_symbols(path=None):
    """name -> (section, address, type, size)"""
    syms = {}
    for line in open(path or os.path.join(ROOT, 'config', VERSION, 'symbols.txt')):
        m = re.match(r'(\S+) = \.(\w+):0x([0-9A-Fa-f]+); // type:(\w+)(?: size:0x([0-9A-Fa-f]+))?', line)
        if m:
            syms[m.group(1)] = (m.group(2), int(m.group(3), 16), m.group(4), int(m.group(5) or '0', 16))
    return syms


def load_units():
    """[(start, end, section, unit)] of config/GFEE01/splits.txt, sorted"""
    out, unit = [], None
    for line in open(os.path.join(ROOT, 'config', VERSION, 'splits.txt')):
        if line and not line[0].isspace() and line.rstrip().endswith(':'):
            unit = line.strip()[:-1]
            continue
        m = re.match(r'\s+(\S+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)', line)
        if m and unit and unit != 'Sections':
            out.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1), unit))
    out.sort()
    return out


class UnitMap:
    def __init__(self):
        self.units = load_units()
        self.starts = [u[0] for u in self.units]

    def unit_of(self, addr):
        i = bisect.bisect_right(self.starts, addr) - 1
        if i >= 0 and self.units[i][0] <= addr < self.units[i][1]:
            return self.units[i][3]
        return None


def game_functions(syms=None, units=None):
    """game function names: symbols.txt functions inside a game/ or fepor/ split unit, plus the
    functions of the game code range that no unit covers yet (dtk auto_*_text, ~170; their C
    is in merged fepor units)"""
    syms = syms or load_symbols()
    units = units or UnitMap()
    out = set()
    for n, v in syms.items():
        if v[2] == 'function':
            u = units.unit_of(v[1])
            if (u and GAME_UNIT_RE.match(u)) or (u is None and v[1] < GAME_TEXT_END):
                out.add(n)
    return out


def dol_reader(path):
    d = open(path, 'rb').read()
    offs = struct.unpack('>18I', d[0:72]); addrs = struct.unpack('>18I', d[72:144]); sizes = struct.unpack('>18I', d[144:216])

    def rd(a, n):
        for i in range(18):
            if sizes[i] and addrs[i] <= a < addrs[i] + sizes[i]:
                o = offs[i] + a - addrs[i]
                return d[o:o + n]
        return None
    return rd


# Data from the player's disc (release builds, docs/port/RELEASE.md): the program holds no bytes
# of main.dol. For every same-size object the generator emits copy ops (window address, GameCube
# address, length, swap width) that fe9_data_from_disc (dol_data.cpp) runs at start on the
# player's main.dol; the template keeps only what main.dol does not hold (window addresses in
# pointer words). FE9_DATA_EMBED=1: the old full templates (for comparisons).
DATA_EMBED = bool(os.environ.get('FE9_DATA_EMBED'))


def swap_run(b, w):
    if w == 1:
        return bytes(b)
    return b''.join(bytes(reversed(b[i:i + w])) for i in range(0, len(b), w))


def dol_ops(H, D, kind):
    """ops (offset, length, width) that rebuild H from D (main.dol bytes at the object's
    address), and the residual template R (H with every op-covered byte zeroed). Chunks whose
    bytes are zero need no op (window memory starts zeroed)."""
    n = len(H)
    cov = [0] * n           # width per byte, 0 = residual
    i = 0

    def same(o, ln, w):
        return o + ln <= len(D) and H[o:o + ln] == swap_run(D[o:o + ln], w)
    while i < n:
        # 8-byte units: doubles, and 8-byte fields of data_layouts.txt (e.g. u64 flag tables)
        if i + 8 <= n and H[i:i + 8] != D[i:i + 8] and same(i, 8, 8) and not same(i, 4, 4):
            cov[i:i + 8] = [8] * 8
            i += 8
            continue
        if i + 4 <= n:
            if same(i, 4, 1):
                cov[i:i + 4] = [1] * 4
            elif same(i, 4, 4):
                cov[i:i + 4] = [4] * 4
            else:
                for h in (i, i + 2):
                    if same(h, 2, 1):
                        cov[h:h + 2] = [1, 1]
                    elif same(h, 2, 2):
                        cov[h:h + 2] = [2, 2]
                    else:
                        for q in (h, h + 1):
                            if same(q, 1, 1):
                                cov[q] = 1
            i += 4
            continue
        # tail shorter than 4 bytes (also whole 2-byte objects): a 2-byte unit first
        if i + 2 <= n and same(i, 2, 1):
            cov[i:i + 2] = [1, 1]
            i += 2
            continue
        if i + 2 <= n and same(i, 2, 2):
            cov[i:i + 2] = [2, 2]
            i += 2
            continue
        if same(i, 1, 1):
            cov[i] = 1
        i += 1
    R = bytearray(H)
    for q in range(n):
        if cov[q]:
            R[q] = 0
    # runs of one width; units of w bytes, zero units dropped
    ops, q = [], 0
    while q < n:
        w = cov[q]
        if not w:
            q += 1
            continue
        if not any(D[q:q + w]):
            q += w
            continue
        s = q
        while q < n and cov[q] == w and any(D[q:q + w]):
            q += w
        if ops and ops[-1][2] == w and ops[-1][0] + ops[-1][1] == s:
            ops[-1] = (ops[-1][0], ops[-1][1] + q - s, w)
        else:
            ops.append((s, q - s, w))
    return ops, R


def cbytes(b):
    return ', '.join('0x%02X' % x for x in b)


def _linux_system_symbols():
    """dynamic symbols of the shared libraries the Linux build links (glibc, libstdc++, libgcc,
    SDL3 and the libraries Aurora/Dawn use), so that they are not turned into stubs"""
    nm = os.environ.get('FE9_NM') or shutil.which('llvm-nm') or 'nm'
    cc = os.environ.get('FE9_CC') or 'cc'
    names = ['libc.so.6', 'libm.so.6', 'libstdc++.so.6', 'libgcc_s.so.1', 'libpthread.so.0', 'libdl.so.2',
             'librt.so.1', 'libSDL3.so.0', 'libpng16.so.16', 'libz.so.1']
    paths = []
    for n in names:
        try:
            p = subprocess.run([cc, '-print-file-name=' + n], capture_output=True, text=True).stdout.strip()
        except Exception:
            p = ''
        if not p or not os.path.isabs(p):
            for d in ('/usr/lib', '/usr/lib64', '/lib/x86_64-linux-gnu', '/usr/lib/x86_64-linux-gnu'):
                if os.path.exists(os.path.join(d, n)):
                    p = os.path.join(d, n)
                    break
        if p and os.path.exists(p):
            paths.append(os.path.realpath(p))
    for a in ['/usr/lib/libc_nonshared.a', '/usr/lib64/libc_nonshared.a', '/usr/lib/x86_64-linux-gnu/libc_nonshared.a']:
        if os.path.exists(a):   # atexit, stat64, ... live in the static part of glibc
            paths.append(a)
    for a in glob.glob('/usr/lib/gcc/x86_64-*linux*/*/libgcc.a') + glob.glob('/usr/lib/clang/*/lib/*linux*/libclang_rt.builtins*.a'):
        paths.append(a)
    out = set()
    for p in paths:
        args = [nm, '--defined-only', '-g'] + (['-D'] if '.so' in os.path.basename(p) else []) + [p]
        res = subprocess.run(args, capture_output=True, text=True, errors='replace')
        for line in res.stdout.splitlines():
            parts = line.split()
            if len(parts) >= 3 and parts[1] in ('T', 'D', 'B', 'R', 'W', 'V', 'i', 'u', 'A', 'C', 'S'):
                out.add(parts[2].split('@')[0])
    return out


def _win_system_symbols():
    """C/C++/Win32 names exported by LLVM-MinGW's UCRT, libc++, runtime, and system import libs."""
    out = {
        '__ImageBase', '__image_base__', '__chkstk', '___chkstk_ms',
        '_tls_index', '_tls_used', '_CRT_MT', '__dso_handle', '_GLOBAL_OFFSET_TABLE_',
    }
    cc = os.environ.get('FE9_CC') or shutil.which('clang') or 'clang'
    nm = os.environ.get('FE9_NM')
    if not nm:
        cc_dir = os.path.dirname(shutil.which(cc) or cc)
        cand = os.path.join(cc_dir, 'llvm-nm.exe' if sys.platform == 'win32' else 'llvm-nm') if cc_dir else ''
        nm = cand if cand and os.path.exists(cand) else (shutil.which('llvm-nm') or 'llvm-nm')
    lib_dirs = []
    try:
        r = subprocess.run([cc, '-print-search-dirs'], capture_output=True, text=True, check=True)
        for line in r.stdout.splitlines():
            if line.startswith('libraries:'):
                raw = line.split('=', 1)[-1].strip()
                for d in raw.split(os.pathsep):
                    d = d.strip()
                    if d and os.path.isdir(d) and d not in lib_dirs:
                        lib_dirs.append(d)
    except Exception:
        pass
    cc_path = shutil.which(cc) or (cc if os.path.exists(cc) else '')
    if cc_path:
        tc_root = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(cc_path)), '..'))
        for sub in (os.path.join(tc_root, 'x86_64-w64-mingw32', 'lib'), os.path.join(tc_root, 'lib')):
            if os.path.isdir(sub) and sub not in lib_dirs:
                lib_dirs.append(sub)
        for p in glob.glob(os.path.join(tc_root, 'lib', 'clang', '*', 'lib', 'windows')):
            if os.path.isdir(p) and p not in lib_dirs:
                lib_dirs.append(p)
    wanted = (
        'libucrt.a', 'libucrtbase.a', 'libmingwex.a', 'libmingw32.a', 'libmoldname.a', 'libm.a',
        'libc++.a', 'libc++.dll.a', 'libc++abi.a', 'libunwind.a', 'libunwind.dll.a',
        'libwinpthread.a', 'libwinpthread.dll.a', 'libpthread.a',
        'crt2.o', 'crtbegin.o', 'crtend.o',
        'libkernel32.a', 'libuser32.a', 'libgdi32.a', 'libadvapi32.a',
        'libshell32.a', 'libole32.a', 'liboleaut32.a', 'libuuid.a',
        'libwinmm.a', 'libdbghelp.a', 'libshlwapi.a', 'libws2_32.a',
        'libbcrypt.a', 'libversion.a', 'libimm32.a', 'libsetupapi.a',
        'libd3d12.a', 'libd3d11.a', 'libdxgi.a', 'libdxguid.a', 'libd3dcompiler.a',
        'libopengl32.a', 'libxinput.a', 'libxaudio2_8.a', 'libxaudio2_9.a',
        'libdsound.a', 'libcomdlg32.a', 'libpsapi.a', 'libuserenv.a', 'libshcore.a',
        'libdwmapi.a', 'libuxtheme.a', 'libcfgmgr32.a', 'libhid.a', 'libpowrprof.a',
        'libmmdevapi.a', 'libavrt.a', 'libksuser.a', 'libntdll.a',
        'libclang_rt.builtins-x86_64.a',
    )
    paths, seen = [], set()
    for d in lib_dirs:
        for name in wanted:
            p = os.path.join(d, name)
            if os.path.exists(p) and name not in seen:
                seen.add(name)
                paths.append(p)
        for p in glob.glob(os.path.join(d, 'lib', 'windows', 'libclang_rt.builtins-x86_64.a')):
            if os.path.exists(p) and 'libclang_rt.builtins-x86_64.a' not in seen:
                seen.add('libclang_rt.builtins-x86_64.a')
                paths.append(p)
    if not paths:
        return out
    try:
        res = subprocess.run([nm, '--defined-only', '-g', '--no-sort'] + paths,
                             capture_output=True, text=True, errors='replace')
        for line in res.stdout.splitlines():
            parts = line.split()
            if len(parts) == 3 and parts[1] in ('T', 'D', 'B', 'R', 'W', 'C', 'A', 'S', 'V'):
                out.add(parts[2])
            elif len(parts) == 2 and parts[0] in ('T', 'D', 'B', 'R', 'W', 'C', 'A', 'S', 'V'):
                out.add(parts[1])
    except Exception:
        pass
    return out


def system_symbols():
    """C-level names exported by libSystem / libc++ / libc++abi of the macOS SDK (.tbd),
    on Linux the shared libraries' dynamic symbols."""
    if IS_WIN:
        return _win_system_symbols()
    if IS_LINUX:
        return _linux_system_symbols()
    try:
        sdk = subprocess.run(['xcrun', '--show-sdk-path'], capture_output=True, text=True, check=True).stdout.strip()
    except Exception:
        return set()
    paths = glob.glob(os.path.join(sdk, 'usr/lib/system/*.tbd')) + \
        [os.path.join(sdk, 'usr/lib', n) for n in ('libc++.tbd', 'libc++abi.tbd', 'libSystem.B.tbd')] + \
        [os.path.join(sdk, 'System/Library/Frameworks/%s.framework/%s.tbd' % (f, f))
         for f in ('AudioToolbox', 'CoreFoundation', 'CoreAudio')]   # P5 audio output (snd_output.cpp)
    out = set()
    for p in paths:
        if os.path.exists(p):
            for m in re.finditer(r"(?<![\w$'])_([A-Za-z_][\w$.]*)", open(p, errors='replace').read()):
                out.add(m.group(1))
    return out


def fmt_float(v, suffix):
    if v != v:
        return '__builtin_nan%s("")' % suffix
    if v in (float('inf'), float('-inf')):
        return '%s__builtin_inf%s()' % ('-' if v < 0 else '', suffix)
    return repr(float(v)) + suffix

# P3 (RD gen_data.py): process scripts (interpreter fn_8000CAF0: command word = group
# (bits 8-10) / command (bits 0-7), length in words in bits 12-15) are read through native
# u32 words: their non-relocation words are emitted in host byte order.
def script_false_relocs(blob, relocs, addr_of, is_func):
    """command words of a process script that dtk took for a relocation: a group-2 jump such
    as 0x80011200 (`if lbl_802EF4C8[8] == 0x80 goto label 1`, lbl_80297C14, the Award Exp /
    Skills screen of the base) reads as fn_800111FC+0x4; one in the Outfit script
    lbl_80294604 as GXSetDispCopySrc+0x30. Walking the script grammar from the
    start, a relocation at a command position that points into a function (non-zero addend)
    and parses as a command is such a word: {offsets}, emitted as a plain native word"""
    out = set()
    if len(blob) % 4 or len(blob) < 8 or not relocs:
        return out
    pos = 0
    while pos + 4 <= len(blob):
        w = struct.unpack('>I', bytes(blob[pos:pos + 4]))[0]
        if pos in relocs:
            t, add = relocs[pos]
            ta = addr_of(t)
            if not (is_func(t) and add and ta is not None):
                return out
            w = (ta + add) & 0xFFFFFFFF
            out.add(pos)
        elif w == 0:
            return out
        n = (w >> 12) & 0xF
        if n == 0 or (w & 0xFF) > 0x40 or pos + 4 * n > len(blob):
            return set()
        pos += 4 * n
    return out


def is_proc_script(blob, relocs):
    """process-script grammar (PoR: fn_8000CAF0): command words, length in bits 12-15
    (words), relocations only in argument words, zero terminator; at least one relocation"""
    if len(blob) % 4 or len(blob) < 8 or not relocs:
        return False
    pos, ncmd = 0, 0
    while pos + 4 <= len(blob):
        if pos in relocs:
            return False
        w = struct.unpack('>I', bytes(blob[pos:pos + 4]))[0]
        if w == 0:
            if all(r < pos for r in relocs):
                return ncmd >= 1
            # a script followed by pointer tables in the same object (lbl_8038E1D0: the shop
            # Sell script, then six 0x44-byte string lists that fn_80204348 hands out): every
            # word after the terminator is a relocation or zero
            if ncmd >= 1 and all((q in relocs) or bytes(blob[q:q + 4]) == b'\0\0\0\0'
                                 for q in range(pos + 4, len(blob) - 3, 4)):
                return True
            # P4: a zero word with commands after it is a placeholder the game patches at run
            # time (lbl_803832E0 +0x43C/+0x490: `0x1E100A` stored by fn_800CDFA4)
            pos += 4
            continue
        n = (w >> 12) & 0xF
        if n == 0 or (w & 0xFF) > 0x40:
            return False
        pos += 4 * n
        ncmd += 1
    return False


def proc_script_prefix(blob, relocs):
    """process script at the start of a mixed object that is_proc_script rejects because the
    words after its terminator are a table with plain values (lbl_8038AB9C: the Hammerne
    target-select script, then the staff entries {check, 0x01000000, select, exec, x10};
    lbl_8038AA38: the IID_CHANGEGEM script, then the item entries). The interpreter reads the
    script through native u32 words, the table is read through Wii-layout structs: [offsets of
    the script's non-relocation words] (emitted native-endian like kind script), else []"""
    if len(blob) % 4 or len(blob) < 8 or not relocs:
        return []
    pos, ncmd, out = 0, 0, []
    while pos + 4 <= len(blob):
        if pos in relocs:
            return []
        w = struct.unpack('>I', bytes(blob[pos:pos + 4]))[0]
        if w == 0:
            if ncmd >= 1 and any(r < pos for r in relocs):
                return out
            return []
        n = (w >> 12) & 0xF
        if n == 0 or (w & 0xFF) > 0x40 or pos + 4 * n > len(blob):
            return []
        out += [q for q in range(pos, pos + 4 * n, 4) if q not in relocs]
        pos += 4 * n
        ncmd += 1


DECL_W = {'u32': 4, 's32': 4, 'int': 4, 'unsigned': 4, 'uint32_t': 4, 'int32_t': 4, 'BOOL': 4,
          'u16': 2, 's16': 2, 'short': 2, 'uint16_t': 2, 'int16_t': 2,
          'u8': 1, 's8': 1, 'char': 1, 'uint8_t': 1}


def decl_widths():
    """data symbol -> element width when every declaration in src/ agrees on an integer type
    (cached in build/port-host/decl_widths.tsv, refreshed when a source is newer)"""
    cache = os.path.join(ROOT, 'build', 'port-host', 'decl_widths.tsv')
    files = glob.glob(os.path.join(ROOT, 'src', 'fepor', '**', '*.c*'), recursive=True) + \
        glob.glob(os.path.join(ROOT, 'src', 'game', '**', '*.c*'), recursive=True)
    newest = max(os.path.getmtime(f) for f in files)
    if os.path.exists(cache) and os.path.getmtime(cache) >= newest:
        return {l.split('\t')[0]: int(l.split('\t')[1]) for l in open(cache)}
    rx = re.compile(r'\b(?:extern\s+)?(?:const\s+|volatile\s+)*(?:(unsigned|signed)\s+)?([A-Za-z_]\w*)\s+(lbl_[0-9A-F]{8})\s*(\[[^\]]*\])?\s*[;,=)]')
    seen = {}
    for f in files:
        for m in rx.finditer(open(f, errors='replace').read()):
            t = m.group(2)
            w = DECL_W.get(t)
            if m.group(1) and t in ('int', 'char', 'short', 'long'):
                w = DECL_W.get(t, 4 if t == 'long' else None)
            seen.setdefault(m.group(3), set()).add(w)
    out = {n: list(v)[0] for n, v in seen.items() if len(v) == 1 and list(v)[0] in (2, 4)}
    os.makedirs(os.path.dirname(cache), exist_ok=True)
    with open(cache, 'w') as fh:
        for n, w in sorted(out.items()):
            fh.write('%s\t%d\n' % (n, w))
    return out


def is_cstrings(b):
    return len(b) > 0 and b[-1] == 0 and all(c == 0 or 0x20 <= c < 0x7F or c in (9, 10, 13) or c >= 0x80 for c in b)


SDK_ASM_DIRS = ('MSL_C/', 'Runtime/', 'dolphin/', 'TRK_MINNOW_DOLPHIN/', 'thp/', 'gba/', 'OdemuExi2/')


class HostGen:
    def __init__(self, defined, undefined, root=ROOT):
        self.defined = set(defined)
        self.undefined = set(undefined)
        self.asm = parse_asm_objects(asm_dir(root))
        self.syms = load_symbols()
        # dtk access-width hints (`data:4byte` / `data:2byte`): relocation-free objects that
        # code reads as words are emitted in native byte order (RD P3 "integer words native")
        self.hints = {}
        for line in open(os.path.join(ROOT, 'config', VERSION, 'symbols.txt')):
            m = re.match(r'(\S+) = .*// .*\bdata:(4byte|2byte)\b', line)
            if m:
                self.hints[m.group(1)] = 4 if m.group(2) == '4byte' else 2
        # P3: element types the game sources declare for data symbols (`extern u32 lbl_X[]`):
        # relocation-free objects that every declaration reads as 4- or 2-byte integers are
        # emitted in host byte order (the same idea as the dtk hints)
        self.decl_width = decl_widths()
        # field layouts of objects read field by field (tools/port/data_layouts.txt)
        self.layouts = {}
        lf = os.path.join(ROOT, 'tools', 'port', 'data_layouts.txt')
        if os.path.exists(lf):
            for line in open(lf):
                line = line.split('#')[0].split()
                if len(line) == 2:
                    ws = []
                    for tok in line[1].split(','):
                        n_, _, w_ = tok.partition('*')
                        ws += [int(w_)] * int(n_) if w_ else [int(n_)]
                    self.layouts[line[0]] = ws
        dol = find_file(os.path.join('orig', VERSION, 'sys', 'main.dol'))
        if not dol:
            raise SystemExit('gen_data: orig/%s/sys/main.dol missing' % VERSION)
        self.rd = dol_reader(dol)
        self.units = UnitMap()
        self.game_funcs = game_functions(self.syms, self.units)
        self.sysyms = system_symbols()
        self.byaddr, self.faddr = {}, {}
        for k, v in self.syms.items():
            self.byaddr.setdefault(v[1], k)
            if v[2] == 'function':
                self.faddr.setdefault(v[1], k)
        self.objs = {}        # name -> dict(kind, sec, ...)
        self.refs = {}        # name -> 'func' | 'data'
        self.stubs = set()
        self.warns = []
        self.queue = []

    # --- symbol facts
    def addr_of(self, n):
        if n in self.syms:
            return self.syms[n][1]
        m = re.search(r'([0-9A-F]{8})$', n)
        return int(m.group(1), 16) if m else None

    def is_func(self, n):
        return n.startswith('fn_') or (n in self.syms and self.syms[n][2] == 'function')

    def sec_of(self, n):
        s = (self.asm.get(n) or {}).get('section')
        if n in self.syms and '.' + self.syms[n][0] in DATA_SECS:
            s = '.' + self.syms[n][0]
        return s

    def is_data(self, n):
        return not self.is_func(n) and (n in self.asm or n in self.syms) and self.sec_of(n) in DATA_SECS

    def unit_of(self, n):
        a = self.addr_of(n)
        return self.units.unit_of(a) if a is not None else None

    def is_game_data(self, n):
        """game data universe: data objects of the asm split outside the SDK libraries (by asm
        file, and by the data ranges splits.txt gives the SDK units)"""
        o = self.asm.get(n)
        if o and o['file'].startswith(SDK_ASM_DIRS):
            return False
        u = self.unit_of(n)
        return not (u and not GAME_UNIT_RE.match(u))

    @staticmethod
    def cname(n):
        return n if CIDENT.match(n) else 'fe9_sym_%s' % hashlib.sha1(n.encode()).hexdigest()[:12]

    @staticmethod
    def asm_label(n):
        return '' if CIDENT.match(n) else ' __asm__("%s%s")' % (SYM_PFX, n.replace('"', '\\"'))

    # --- pass 1: classify every object to emit, following relocations
    def want(self, t, add=0):
        """note a relocation target"""
        if self.is_func(t) or (t not in self.defined and not self.is_data(t) and t in self.syms):
            self.refs[t] = 'func'
            if t not in self.defined and t not in self.sysyms:
                self.stubs.add(t)
            return
        if t in self.defined:
            self.refs.setdefault(t, 'data')
            return
        if self.is_data(t):
            self.refs.setdefault(t, 'data')
            if t not in self.objs:
                self.queue.append(t)
            return
        self.warns.append('relocation to unknown symbol %s: NULL on the host' % t)

    def flatten(self, o):
        blob, relocs = bytearray(), {}
        for k, v in o['items']:
            if k == 'reloc':
                t, add = v
                if isinstance(add, str):      # .rel sym, .L_addr
                    ta = self.addr_of(t)
                    add = int(add[3:], 16) - ta if ta is not None else 0
                relocs[len(blob)] = (t, add)
                blob += b'\0\0\0\0'
            else:
                blob += v
        return blob, relocs

    def classify(self, n):
        o = self.asm.get(n)
        sec = self.sec_of(n) or ('.' + self.syms[n][0] if n in self.syms else '?')
        e = {'sec': sec}
        self.objs[n] = e
        if o is None:
            size = self.syms[n][3]
            e['size'] = size
            if sec in BSS_SECS:
                e['kind'] = 'bss'
            else:
                e['kind'] = 'raw-dol'
                e['blob'] = self.rd(self.syms[n][1], size) or b''
                self.warns.append('%s: taken from main.dol without relocations' % n)
            return
        blob, relocs = self.flatten(o)
        e['size'] = len(blob)
        e['blob'], e['relocs'] = blob, relocs
        if sec in BSS_SECS:
            e['kind'] = 'bss'
            return
        if not relocs:
            items = [k for k, _ in o['items']]
            if items and all(k == 'float' for k in items):
                e['kind'] = 'float'
            elif items and all(k == 'double' for k in items):
                e['kind'] = 'double'
            else:
                e['kind'] = 'string' if is_cstrings(blob) else 'bytes'
                w = self.hints.get(n)
                dw = self.decl_width.get(n)
                if n in self.layouts and self.layouts[n] == [1]:
                    pass        # data_layouts.txt `1`: bytes as on disc (string pools declared u16)
                elif n in self.layouts and e['kind'] in ('bytes', 'string'):
                    e['kind'] = 'bytes'      # a layout wins over the C-string guess (f32 tables
                    e['swap'] = self.layouts[n]   # like 0x42200000 look like "B ")
                elif w and e['kind'] == 'bytes' and len(blob) % w == 0:
                    e['swap'] = w
                elif dw and e['kind'] in ('bytes', 'string') and len(blob) % dw == 0 and \
                        not (e['kind'] == 'string' and dw == 1):
                    e['kind'] = 'bytes'
                    e['swap'] = dw
            return
        for t, add in relocs.values():
            self.want(t, add)
        size = len(blob)
        words = [blob[i:i + 4] for i in range(0, size - size % 4, 4)]
        if size % 4 == 0 and all((i * 4 in relocs) or w == b'\0\0\0\0' for i, w in enumerate(words)):
            vt = (len(words) >= 3 and words[0] == b'\0' * 4 and words[1] == b'\0' * 4 and 0 not in relocs
                  and 4 not in relocs and all(self.is_func(relocs[i * 4][0]) for i in range(2, len(words)) if i * 4 in relocs))
            # P3: MWCC vtables keep the GameCube layout too (32-bit slots, header kept): every
            # reader is game C that dispatches through raw offsets (`*(u32 *)(vt + 0x50)`,
            # slot32), and clang classes have vtables of their own. FE9_HOST_VTABLES=1: P2 form.
            if vt and WII_LAYOUT and not os.environ.get('FE9_HOST_VTABLES'):
                vt = False
            e['kind'] = 'vtable' if vt else ('wptrs' if WII_LAYOUT else 'pointers')
            e['nwords'] = len(words)
            return
        if (size == 12 or (size == 16 and blob[12:16] == b'\0\0\0\0')) and list(relocs) == [8] \
                and blob[4:8] == b'\xff\xff\xff\xff' and self.is_func(relocs[8][0]) \
                and relocs[8][1] == 0:
            # MWCC pointer to non-virtual member function {this delta, -1, function}:
            # host (Itanium/ARM64) form {function, 2 * delta}
            e['kind'] = 'ptmf'
            e['delta'] = struct.unpack('>i', bytes(blob[0:4]))[0]
            return
        members, run, run_start, pos = [], bytearray(), 0, 0
        while pos < size:
            if pos in relocs:
                if run:
                    members.append(('b', bytes(run), run_start))
                    run = bytearray()
                members.append(('p', relocs[pos], pos))
                pos += 4
            else:
                if not run:
                    run_start = pos
                run.append(blob[pos])
                pos += 1
        if run:
            members.append(('b', bytes(run), run_start))
        segs, h = [], 0
        for m in members:
            if m[0] == 'p':
                h = (h + 7) & ~7
                segs.append((m[2], 4, h))
                h += 8
            else:
                segs.append((m[2], len(m[1]), h))
                h += len(m[1])
        e['kind'] = 'wmixed' if WII_LAYOUT else 'mixed'
        e['members'], e['segs'] = members, segs

    # --- pass 2: emit
    def host_off(self, t, add):
        e = self.objs.get(t)
        if not e:
            return add
        if e['kind'] == 'pointers':
            return add // 4 * 8 + add % 4
        if e['kind'] == 'vtable':
            return (add - 8) // 4 * 8 + add % 4 if add >= 8 else add
        if e['kind'] == 'mixed':
            for wo, ln, ho in e['segs']:
                if wo <= add < wo + ln:
                    return ho + (add - wo)
        if e['kind'] == 'bss':
            return add
        return add

    def ref(self, t, add):
        r = self.refs.get(t)
        if r == 'func':
            if add:
                self.warns.append('pointer into function %s+0x%X: NULL on the host' % (t, add))
                return '0'
            return '(void*)&%s' % self.cname(t)
        if r == 'data':
            if add:
                return '(void*)((char*)&%s + 0x%X)' % (self.cname(t), self.host_off(t, add))
            return '(void*)&%s' % self.cname(t)
        return '0'

    def ref32(self, t, add, at):
        """32-bit value of a pointer word (Wii layout): window address of data, GameCube
        address of code; host-defined C data gets a fix-up at init (self.fixups)"""
        r = self.refs.get(t)
        if r == 'func':
            a = self.addr_of(t) if t in self.syms else None
            if a is None:
                m = re.match(r'^fn_([0-9A-F]{8})$', t)
                a = int(m.group(1), 16) if m else None
            if a is None:
                self.warns.append('pointer to function %s without address: 0' % t)
                return 0
            return (a + add) & 0xFFFFFFFF
        if r == 'data':
            if t in self.objs:
                return (self.place[t] + self.host_off(t, add)) & 0xFFFFFFFF
            self.fixups.append((at, t, add))
            return 0
        return 0

    def decl_type(self, n):
        e = self.objs[n]
        k = e['kind']
        if k == 'bss':
            return 'uint8_t', '[0x%X]' % max(2 * e['size'], 16)
        if k in ('raw-dol', 'string', 'bytes', 'wptrs', 'wmixed'):
            return 'uint8_t', '[0x%X]' % max(e['size'], 1)
        if k == 'float':
            return 'float', '[%d]' % (e['size'] // 4)
        if k == 'double':
            return 'double', '[%d]' % (e['size'] // 8)
        if k == 'pointers':
            return 'void*', '[%d]' % e['nwords']
        if k == 'vtable':
            return 'void*', '[%d]' % (e['nwords'] - 2)
        if k == 'ptmf':
            return 'struct fe9_ptmf', ''
        return 'struct fe9_t_%s' % self.cname(n), ''

    def body(self, n):
        e = self.objs[n]
        k, sec, size = e['kind'], e['sec'], e['size']
        ty, dim = self.decl_type(n)
        # the object itself is an absolute symbol in the game window; what is emitted here is
        # its initial content (template), copied there by fe9_host_init
        head = 'FE9_DATA %s fe9_img_%s%s' % (ty, self.cname(n), dim)
        if k == 'bss':
            return '/* %s: %s, GC size 0x%X, host size x2, zero window memory */\n' % (n, sec, size)
        if k in SAME_SIZE_KINDS:
            return self.same_size_body(n, head)
        if k in ('pointers', 'vtable'):
            rel = e['relocs']
            slots = [self.ref(*rel[i * 4]) if i * 4 in rel else '0' for i in range(e['nwords'])]
            if k == 'vtable':
                return '/* %s: %s MWCC vtable, %d slots; host vptr points at slot 0 */\n%s = { %s };\n' % (
                    n, sec, e['nwords'] - 2, head, ', '.join(slots[2:]))
            return '/* %s: %s pointer table, %d slots widened to host pointers */\n%s = { %s };\n' % (
                n, sec, e['nwords'], head, ', '.join(slots))
        if k == 'ptmf':
            # Itanium PTMF adjustment: 2*delta on arm64 (bit 0 = virtual flag lives in adj), delta on x86-64
            adj = e['delta'] if IS_X86 else 2 * e['delta']
            return ('/* %s: %s MWCC pointer to member function {%d, -1, %s}: host form {function, %s} */\n'
                    '%s = { %s, %d };\n' % (n, sec, e['delta'], e['relocs'][8][0], 'delta' if IS_X86 else '2*delta',
                                             head, self.ref(*e['relocs'][8]), adj))
        inits = [self.ref(*m[1]) if m[0] == 'p' else '{ %s }' % cbytes(m[1]) for m in e['members']]
        return ('/* %s: %s mixed object, GC size 0x%X, %d pointer word(s) widened (GC->host offsets: %s) */\n%s = { %s };\n'
                % (n, sec, size, sum(1 for m in e['members'] if m[0] == 'p'),
                   ' '.join('%X->%X' % (wo, ho) for wo, _l, ho in e['segs']), head, ', '.join(inits)))

    # --- same-size objects: host image (the bytes the window holds at start) and, unless
    # FE9_DATA_EMBED=1, the ops that take them from the player's main.dol at start
    def host_image(self, n):
        """the object's initial window bytes (host byte order where the host reads it natively,
        32-bit window addresses in pointer words); computed once (ref32 notes fix-ups)"""
        e = self.objs[n]
        if 'H' in e:
            return e['H']
        k = e['kind']
        if k in ('wptrs', 'wmixed'):
            b = bytearray(e['blob'])
            base = self.place[n]
            native = []
            relocs = e['relocs']
            fr = script_false_relocs(b, relocs, self.addr_of, self.is_func)
            for q in fr:
                t, add = relocs[q]
                b[q:q + 4] = struct.pack('>I', (self.addr_of(t) + add) & 0xFFFFFFFF)
            if fr and (is_proc_script(b, {k: v for k, v in relocs.items() if k not in fr})
                       or proc_script_prefix(b, {k: v for k, v in relocs.items() if k not in fr})):
                relocs = {k: v for k, v in relocs.items() if k not in fr}
            if is_proc_script(b, relocs):
                native = [q for q in range(0, len(b) - 3, 4) if q not in relocs]
            else:
                native = proc_script_prefix(b, relocs)
            for q in native:
                b[q:q + 4] = bytes(reversed(b[q:q + 4]))
            if native:
                self.nscripts = getattr(self, 'nscripts', 0) + 1
            elif n in self.layouts:
                # P3: data_layouts.txt for mixed objects too: the non-pointer fields in host
                # byte order (pointer words are written below)
                ws, i, j = self.layouts[n], 0, 0
                while i < len(b):
                    fw = ws[j % len(ws)]
                    if i not in relocs:
                        b[i:i + fw] = bytes(reversed(b[i:i + fw]))
                    i += fw
                    j += 1
            for off, (t, add) in sorted(relocs.items()):
                v = self.ref32(t, add, base + off)
                b[off:off + 4] = struct.pack('<I', v)
            e['what'] = 'GameCube layout, %d pointer word(s) as 32-bit window addresses' % len(relocs)
            e['ptrwords'] = sorted(relocs)
            H = bytes(b)
        elif k == 'bytes' and e.get('swap'):
            w = e['swap']
            b = e['blob']
            ws = [w] if isinstance(w, int) else w
            out, i, j = bytearray(), 0, 0
            while i < len(b):
                fw = ws[j % len(ws)]
                out += bytes(reversed(b[i:i + fw]))
                i += fw
                j += 1
            e['what'] = '%d-byte words in host byte order (dtk access hint)' % w if isinstance(w, int) else \
                'fields in host byte order (data_layouts.txt)'
            H = bytes(out[:len(b)])
        elif k in ('float', 'double'):
            # host byte order: the big-endian items byte-swapped (= the value, NaN payloads kept)
            w = 4 if k == 'float' else 8
            b = e['blob']
            H = b''.join(bytes(reversed(b[i:i + w])) for i in range(0, len(b), w))
            e['what'] = 'host byte order'
        elif k == 'raw-dol':
            H = bytes(e['blob'])
            e['what'] = 'from main.dol (no relocation info)'
        else:   # string, bytes
            H = bytes(e['blob'])
            e['what'] = 'big-endian as on disc'
        e['H'] = H
        return H

    def same_size_body(self, n, head):
        e = self.objs[n]
        H = self.host_image(n)
        if DATA_EMBED:
            e['tmpl'] = True
            # the template as bytes (H is the host image; a float/double head would take each
            # byte as one element)
            return '/* %s: %s, 0x%X bytes, %s */\nFE9_DATA uint8_t fe9_img_%s[0x%X] = { %s };\n' % (
                n, e['sec'], e['size'], e['what'], self.cname(n), max(e['size'], 1), cbytes(H))
        a = self.addr_of(n)
        D = self.rd(a, len(H)) if a is not None else None
        ops, R = dol_ops(H, D or b'', e['kind'])
        # self-check: zero memory + residual template + ops from main.dol = the host image
        sim = bytearray(R)
        for off, ln, w in ops:
            sim[off:off + ln] = swap_run(D[off:off + ln], w)
        if bytes(sim) != H:
            raise SystemExit('gen_data: data-from-disc ops of %s do not rebuild its image' % n)
        place = self.place[n]
        for off, ln, w in ops:
            self.dolops.append((place + off, a + off, ln, w))
        e['disc_bytes'] = sum(ln for _o, ln, _w in ops)
        nz = [i for i, x in enumerate(R) if x]
        pw = set()
        for q in e.get('ptrwords', ()):
            pw.update(range(q, q + 4))
        e['resid'] = len(nz)
        e['resid_data'] = [i for i in nz if i not in pw]     # residual bytes outside pointer words
        if not nz:
            e['tmpl'] = False
            return ''
        e['tmpl'] = True
        # what stays in the program: pointer words (window addresses) and bytes main.dol does
        # not hold; everything else is zero here and comes from the player's main.dol
        last = max(nz) + 1
        ty = 'uint8_t'
        return '/* %s: %s, 0x%X bytes, %s; %d byte(s) from main.dol at start */\nFE9_DATA uint8_t fe9_img_%s[0x%X] = { %s };\n' % (
            n, e['sec'], e['size'], e['what'], e['disc_bytes'], self.cname(n), max(e['size'], 1), cbytes(R[:last]))

    def host_size(self, n):
        e = self.objs[n]
        k = e['kind']
        if k == 'bss':
            return max(2 * e['size'], 16)
        if k in SAME_SIZE_KINDS:
            return max(e['size'], 1)
        if k == 'pointers':
            return 8 * e['nwords']
        if k == 'vtable':
            return 8 * (e['nwords'] - 2)
        if k == 'ptmf':
            return 16
        h = 0
        for m in e['members']:
            if m[0] == 'p':
                h = ((h + 7) & ~7) + 8
            else:
                h += len(m[1])
        return (h + 7) & ~7 if any(m[0] == 'p' for m in e['members']) else h

    def struct_def(self, n):
        e = self.objs[n]
        f = ['void* m%d;' % j if m[0] == 'p' else 'uint8_t m%d[%d];' % (j, len(m[1])) for j, m in enumerate(e['members'])]
        return 'struct fe9_t_%s { %s };\n' % (self.cname(n), ' '.join(f))

    def run(self, out_data, out_stubs, report):
        need = self.undefined - self.defined
        universe, skipped = set(), {'jumptable': 0, 'gap/anon': 0, 'sdk': 0}
        for n, o in self.asm.items():
            if self.sec_of(n) not in DATA_SECS or self.is_func(n):
                continue
            if not self.is_game_data(n):
                skipped['sdk'] += 1
                continue
            if n.startswith('jumptable_'):
                skipped['jumptable'] += 1
                continue
            if n.startswith(('gap_', 'pad_', '@', '"@')) or not CIDENT.match(n):
                skipped['gap/anon'] += 1
                continue
            universe.add(n)
        in_c = sorted(universe & self.defined)
        # aliases: lbl_X unknown to asm/symbols.txt, known under another name at that address
        for n in sorted(need):
            m = re.match(r'^lbl_([0-9A-F]{8})$', n)
            if m and n not in self.asm and n not in self.syms and int(m.group(1), 16) in self.byaddr:
                al = self.byaddr[int(m.group(1), 16)]
                self.syms[n] = self.syms[al]
                if al in self.asm:
                    self.asm[n] = self.asm[al]
        self.queue = sorted(universe - self.defined) + sorted(n for n in need if self.is_data(n))
        for n in need:
            if not self.is_data(n) and n not in self.sysyms and n not in (
                    'fe9_ctors', 'fe9_ctor_names', '__dso_handle',
                    'fe9_stubs_text_begin', 'fe9_stubs_text_end',
                    'fe9_game_text_begin', 'fe9_game_text_end') \
                    and not re.match(r'^(_+(asan|ubsan|sanitizer)|section\$|segment\$)', n) \
                    and not (IS_X86 and re.match(r'^(__real_|__start_|__stop_|__executable_start$|etext$|_etext$|__etext$|edata$|_edata$|end$|_end$|__bss_start$|__dso_handle$)', n)):
                # (sanitizer runtime; section$start$... symbols are made by the linker)
                self.stubs.add(n)
        while self.queue:
            n = self.queue.pop()
            if n in self.objs or n in self.defined:
                continue
            self.classify(n)
        # ctors (__init_cpp): .ctors from main.dol, game entries only
        ctors, ctors_lib = [], []
        if '_ctors' in self.syms:
            a = self.syms['_ctors'][1]
            while True:
                w = self.rd(a, 4)
                v = struct.unpack('>I', w)[0] if w else 0
                if v == 0:
                    break
                fn = self.faddr.get(v, 'fn_%08X' % v)
                (ctors if fn in self.game_funcs else ctors_lib).append(fn)
                a += 4
        # an entry without a definition is a MWCC __sinit that clang replaced by its own static
        # initialiser (a C++ global with a constructor, run from __fe9_initfn), or a function
        # whose file does not compile yet: not called, listed in the report
        if self.defined:
            ctors_undef = [fn for fn in ctors if fn not in self.defined]
            ctors = [fn for fn in ctors if fn in self.defined]
        else:
            ctors_undef = []
        for fn in ctors:
            self.want(fn)
        # placement: window address of every generated object. Same size on host and GC ->
        # its GC address; widened host form -> WIDE region.
        place, wide = {}, WIDE_BASE
        for n in sorted(self.objs, key=lambda n: (self.addr_of(n) or 0, n)):
            e = self.objs[n]
            a = self.addr_of(n)
            # P3: bss at its GameCube address too (identity): MWCC addresses neighbouring
            # objects of a unit through one base (fn_8000CC88 writes lbl_802A66D8 + 0x7424 =
            # lbl_802ADAFC[0]), which needs the console's contiguous layout
            if (e['kind'] in SAME_SIZE_KINDS or (WII_LAYOUT and e['kind'] == 'bss')) and a is not None \
                    and MEM1_LO <= a < MEM1_HI:
                place[n] = a
            else:
                wide = (wide + 15) & ~15
                place[n] = wide
                wide += max(self.host_size(n) + 8, 16)
        if wide > WIDE_END:
            raise SystemExit('gen_data: widened statics overflow the region')
        self.place = place
        self.fixups = []
        self.dolops = []
        bodies = [self.body(n) for n in sorted(self.objs)]
        with open(out_data, 'w') as f:
            f.write('/* GENERATED by tools/port/gen_data.py (host mode) from the dtk asm split and main.dol. '
                    'Do not commit. */\n#include <stdint.h>\n#define FE9_DATA __attribute__((aligned(16)))\n')
            f.write('struct fe9_ptmf { void* fn; intptr_t adj; };\n')
            for n in sorted(self.objs):
                if self.objs[n]['kind'] == 'mixed':
                    f.write(self.struct_def(n))
            for t in sorted(set(self.refs) | set(self.objs)):
                c = self.cname(t)
                if t in self.objs:
                    ty, dim = self.decl_type(t)
                    f.write('extern %s %s%s%s;\n' % (ty, c, dim, self.asm_label(t)))
                elif self.refs[t] == 'func':
                    f.write('extern void %s(void)%s;\n' % (c, self.asm_label(t)))
                else:
                    f.write('extern uint8_t %s[]%s;\n' % (c, self.asm_label(t)))
            f.write('\n' + '\n'.join(bodies))
            f.write('\n/* window addresses (absolute symbols, FE9_WIN_BASE 0x%X + address) */\n' % WIN_BASE)
            for n in sorted(self.objs):
                f.write('__asm__(".globl \\"%s%s\\"\\n\\"%s%s\\" = 0x%X\\n");\n' % (SYM_PFX, n, SYM_PFX, n, WIN_BASE + place[n]))
            # P3: m2c `D_XXXXXXXX` names of a game object (text_8007BC3C & co.: D_802EF4C8) are
            # the same object at the same address
            for n in sorted(self.stubs):
                m = re.match(r'^D_([0-9A-F]{8})$', n)
                if m and ('lbl_' + m.group(1)) in place:
                    f.write('__asm__(".globl \\"%s%s\\"\\n\\"%s%s\\" = 0x%X\\n");\n' % (SYM_PFX, n, SYM_PFX, n, WIN_BASE + place['lbl_' + m.group(1)]))
                    self.defined.add(n)
            f.write('\n/* templates to copy into the window (fe9_host_init, = __init_data) */\n'
                    'struct fe9_win_image { unsigned addr, size; const void* src; };\n'
                    'const struct fe9_win_image fe9_win_images[] = {\n')
            for n in sorted(self.objs):
                if self.objs[n]['kind'] != 'bss' and self.objs[n].get('tmpl', True):
                    f.write('  { 0x%08X, sizeof(fe9_img_%s), &fe9_img_%s },\n' % (place[n], self.cname(n), self.cname(n)))
            f.write('  { 0, 0, 0 } };\n')
            # data from the player's main.dol (fe9_data_from_disc, dol_data.cpp): window address,
            # GameCube address, length, swap width (1 = as on disc, 2/4/8 = byte-swapped units)
            f.write('struct fe9_dol_op { unsigned win, gc, len, width; };\n'
                    'const struct fe9_dol_op fe9_dol_ops[] = {\n')
            for w_, g_, l_, k_ in self.dolops:
                f.write('  { 0x%08X, 0x%08X, 0x%X, %d },\n' % (w_, g_, l_, k_))
            f.write('  { 0, 0, 0, 0 } };\nconst unsigned fe9_dol_nops = %d;\n' % len(self.dolops))
            # pointer words of GameCube-layout objects that point at host-defined C data: filled
            # at init with the 32-bit form of the host address (fe9_c32: image alias)
            f.write('struct fe9_win_fixup { unsigned addr; const void* p; };\n'
                    'const struct fe9_win_fixup fe9_win_fixups[] = {\n')
            for at, t, add in self.fixups:
                f.write('  { 0x%08X, (const char*)&%s + 0x%X },\n' % (at, self.cname(t), add))
            f.write('  { 0, 0 } };\n')
            # GC data address -> window placement (pooled base+offset accesses: fe9_pool)
            rows = []
            for n in self.objs:
                a = self.addr_of(n)
                if a is not None:
                    rows.append((a, place[n], self.objs[n]['size']))
            rows.sort()
            f.write('struct fe9_data_ent { unsigned wii, win, size; };\n'
                    'const struct fe9_data_ent fe9_data_table[] = {\n')
            for a, w, sz in rows:
                f.write('  { 0x%08X, 0x%08X, 0x%X },\n' % (a, w, sz))
            f.write('};\nconst unsigned fe9_data_count = %d;\n' % len(rows))
            # handle table: GC function address <-> host function (sorted by GC address)
            fns = {}
            for nm, v in self.syms.items():
                if v[2] == 'function' and 0x80003000 <= v[1] < 0x80300000 and \
                        (nm in self.defined or nm in self.stubs) and CIDENT.match(nm):
                    fns.setdefault(v[1], nm)
            for nm in self.defined | self.stubs:
                m = re.match(r'^fn_([0-9A-F]{8})$', nm)
                if m and 0x80003000 <= int(m.group(1), 16) < 0x80300000:
                    fns.setdefault(int(m.group(1), 16), nm)
            for a_, nm in sorted(fns.items()):
                if nm not in self.refs and nm not in self.objs:
                    f.write('extern void %s(void);\n' % nm)
            f.write('struct fe9_fn_ent { unsigned wii; void* fn; };\n'
                    'const struct fe9_fn_ent fe9_fn_table[] = {\n')
            for a_, nm in sorted(fns.items()):
                f.write('  { 0x%08X, (void*)&%s },\n' % (a_, nm))
            f.write('  { 0, 0 } };\nconst unsigned fe9_fn_count = %d;\n' % len(fns))
            f.write('\n/* .ctors entries of the game in DOL order (the host main runs them as __init_cpp) */\n')
            f.write('void (*const fe9_ctors[])(void) = { %s };\n' % ', '.join([self.cname(c) for c in ctors] + ['0']))
            f.write('const char* const fe9_ctor_names[] = { %s };\n' % ', '.join(['"%s"' % c for c in ctors] + ['0']))
        self.stubs -= self.defined
        self.stubs -= {'fe9_data_table', 'fe9_data_count', 'fe9_win_images', 'fe9_fn_table', 'fe9_fn_count', 'fe9_dol_ops', 'fe9_dol_nops'}
        self.mangled_defs = {}
        for d in self.defined:
            m = re.match(r'_Z(\d+)', d)
            if m:
                base = d[len(m.group(0)):len(m.group(0)) + int(m.group(1))]
                if re.match(r'^fn_[0-9A-F]{8}$', base):
                    self.mangled_defs.setdefault(base, d)
        self.forwards, self.inert = {}, set()
        with open(out_stubs, 'w') as f:
            f.write('/* GENERATED by tools/port/gen_data.py (host mode): stubs for unresolved symbols. Do not commit. */\n'
                    'void fe9_stub_called(const char* name);\nvoid fe9_stub_inert(const char* name);\n'
                    'void fe9_stubs_text_begin(void) {}\n')
            for n in sorted(self.stubs):
                a = self.addr_of(n) if n in self.syms else None
                unit = self.units.unit_of(a) if a is not None else None
                fwd = None
                if CIDENT.match(n):
                    if ('fe9_' + n) in self.defined:
                        fwd = 'fe9_' + n                 # host shim with the GC ABI
                    elif n.startswith('PS') and ('C_' + n[2:]) in self.defined:
                        fwd = 'C_' + n[2:]               # paired-single MTX/VEC -> C versions (Aurora)
                    elif n in MSL_FORWARDS and (MSL_FORWARDS[n] in self.defined or MSL_FORWARDS[n] in self.sysyms):
                        fwd = MSL_FORWARDS[n]            # MSL by address name -> host C library
                    elif n in self.mangled_defs:
                        # P3: the game function was compiled with C++ linkage (a `#pragma
                        # cplusplus` region of its file): forward the C name to it
                        fwd = self.mangled_defs[n]
                    elif n.startswith('_Z'):
                        # P3: a C function declared in a C++ TU without extern "C" (clang-mangled
                        # `_Z6strlenPKc`, `_Z11fn_800072B0PiS_S_S_`): forward to the C symbol
                        m = re.match(r'_Z(\d+)', n)
                        if m:
                            k = int(m.group(1))
                            base = n[len(m.group(0)):len(m.group(0)) + k]
                            if CIDENT.match(base) and (base in self.defined or base in self.sysyms):
                                fwd = base
                if fwd:
                    self.forwards[n] = fwd
                    if IS_X86:
                        f.write('__asm__(".text\\n.globl %s\\n.p2align 4\\n%s:\\n\\tjmp %s\\n");  /* %s */\n' % (n, n, fwd, fwd))
                    else:
                        f.write('__asm__(".text\\n.globl _%s\\n.p2align 2\\n_%s:\\n\\tb _%s\\n");  /* %s */\n' % (n, n, fwd, fwd))
                    continue
                label = ('%s (%s)' % (n, unit) if unit else n).replace('\\', '\\\\').replace('"', '\\"')
                inert = bool(unit and INERT_RE.match(unit))
                if inert:
                    self.inert.add(n)
                    f.write('unsigned long %s(void)%s;\nunsigned long %s(void) { static int s; if (!s) { s = 1; '
                            'fe9_stub_inert("%s"); } return 0; }\n'
                            % (self.cname(n), self.asm_label(n), self.cname(n), label))
                else:
                    f.write('unsigned long %s(void)%s;\nunsigned long %s(void) { fe9_stub_called("%s"); return 0; }\n'
                            % (self.cname(n), self.asm_label(n), self.cname(n), label))
            f.write('void fe9_stubs_text_end(void) {}\n')
        kinds, gkinds = {}, {}
        for n, e in self.objs.items():
            kinds[e['kind']] = kinds.get(e['kind'], 0) + 1
            if n in universe:
                gkinds[e['kind']] = gkinds.get(e['kind'], 0) + 1
        groups = {}
        for n in self.stubs:
            groups[self.stub_group(n)] = groups.get(self.stub_group(n), 0) + 1
        with open(report, 'w') as f:
            f.write('universe (named game data objects): %d; defined in C: %d; skipped: %s\n'
                    % (len(universe), len(in_c), skipped))
            f.write('generated: %d %s\n' % (len(self.objs), sorted(kinds.items())))
            f.write('generated, game range: %d %s\n' % (sum(gkinds.values()), sorted(gkinds.items())))
            f.write('widened region used: 0x%X bytes\n' % (wide - WIDE_BASE))
            if DATA_EMBED:
                f.write('data from disc: off (FE9_DATA_EMBED=1, full templates)\n')
            else:
                ss = [e for e in self.objs.values() if 'disc_bytes' in e]
                f.write('data from disc: %d objects, 0x%X bytes in %d ops; %d templates left, %d nonzero '
                        'template bytes, %d of them outside pointer words\n' % (
                            len(ss), sum(e['disc_bytes'] for e in ss), len(self.dolops),
                            sum(1 for e in ss if e['tmpl']), sum(e['resid'] for e in ss),
                            sum(len(e['resid_data']) for e in ss)))
                for n in sorted(self.objs):
                    e = self.objs[n]
                    if e.get('resid_data'):
                        f.write('template data %s %s: %d byte(s) at %s\n' % (
                            e['kind'], n, len(e['resid_data']),
                            ' '.join('+%X' % q for q in e['resid_data'][:16])))
            f.write('ctors: %d game, %d library skipped (%s), %d game without definition skipped (%s)\n' % (
                len(ctors), len(ctors_lib), ' '.join(ctors_lib), len(ctors_undef), ' '.join(ctors_undef)))
            f.write('stubs: %d (of which %d forwards to host implementations, %d inert)\n'
                    % (len(self.stubs), len(self.forwards), len(self.inert)))
            f.write('stub groups: %s\n' % sorted(groups.items(), key=lambda x: -x[1]))
            for w in sorted(set(self.warns)):
                f.write('warning: %s\n' % w)
            for n in sorted(self.objs):
                f.write('data %s %s %s\n' % (self.objs[n]['kind'], n, 'game' if n in universe else 'other'))
            for n in in_c:
                f.write('data c %s game\n' % n)
            for n in sorted(self.stubs):
                f.write('%s %s %s\n' % ('forward' if n in self.forwards else 'inert' if n in self.inert else 'stub', n,
                                        self.stub_group(n)))
        return {'universe': universe, 'in_c': in_c, 'kinds': kinds, 'gkinds': gkinds, 'stubs': self.stubs,
                'forwards': self.forwards, 'inert': self.inert, 'groups': groups,
                'ctors': ctors, 'ctors_lib': ctors_lib, 'ctors_undef': ctors_undef, 'warns': self.warns}

    def stub_group(self, n):
        """report group of a stub: the split unit's library directory, 'game' for game
        functions without a compiled definition, else a guess from the name"""
        if n in self.game_funcs:
            return 'game'
        a = self.addr_of(n) if n in self.syms else None
        u = self.units.unit_of(a) if a is not None else None
        if u:
            p = u.split('/')
            return '/'.join(p[:2]) if p[0] == 'dolphin' else p[0]
        if n.startswith('_Z'):
            return 'C++ (clang-mangled)'
        if n.startswith('fn_'):
            return 'fn_ (no symbol)'
        return 'other'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--survey', action='store_true', help='classify the whole game data universe (nothing defined)')
    ap.add_argument('--out-dir', default=os.path.join(ROOT, 'build', 'port-host', 'survey'))
    a = ap.parse_args()
    if not a.survey:
        ap.error('host_link.py drives the host mode; use --survey for a standalone run')
    os.makedirs(a.out_dir, exist_ok=True)
    g = HostGen(set(), set())
    r = g.run(os.path.join(a.out_dir, 'host_data.c'), os.path.join(a.out_dir, 'host_stubs.c'),
              os.path.join(a.out_dir, 'data_report.txt'))
    print('universe %d, generated %d (game %d)' % (len(r['universe']), sum(r['kinds'].values()), sum(r['gkinds'].values())))
    for k, v in sorted(r['kinds'].items(), key=lambda x: -x[1]):
        print('  %-9s %5d  (game %d)' % (k, v, r['gkinds'].get(k, 0)))
    print('ctors: %d game, %d library; stubs (referenced from data only): %d' % (
        len(r['ctors']), len(r['ctors_lib']), len(r['stubs'])))
    print('report: %s' % os.path.join(a.out_dir, 'data_report.txt'))


if __name__ == '__main__':
    main()
