#!/usr/bin/env python3
"""Link preparation of the whole-game host executable fe9_host (P2). Taken over from the RD
port (fe10-decomp port-plan tools/port/host_link.py), rank table adapted to PoR.

Input: the objects CMake compiled from every compilable src/game and src/fepor file
(tools/port/host_sources.py) and the host objects (port/dol-extra).

1. Definition selection. Several files may define the same symbol: a split unit and the
   merged fepor units that hold second copies of its functions, the equiv copy or draft
   that docs/EQUIVALENT.tsv / c_coverage.json names, wip/ drafts, region copies of helpers,
   data defined in several files ... For every game function fn_X one definition is
   selected:
       host object (port/dol-extra)                                    rank 0
       the file c_coverage.json "files" names for fn_X (non-exact      rank 1
         functions: equiv copy or draft; PORT_PREP.md "take the C
         from the file the TSV names")
       fn_X's own split unit (config/GFEE01/splits.txt; exact)         rank 2
       other non-wip copy (merged fepor unit, region copy)             rank 3
       wip/ draft                                                      rank 4
   ties: the file named after the function (fn_X.c / text_X.c), then the path. An object is
   linked when it supplies a selected game function (plus, transitively, objects that are
   the best definition of a symbol a linked object needs and nothing linked defines). Every
   other strong definition of a symbol in the linked objects is turned into a weak
   definition by setting N_WEAK_DEF in the Mach-O symbol table of a copy of the object: the
   linker then binds every reference, also those inside the object that holds the weakened
   copy, to the selected definition. No source file is edited for this. (Exception: clang
   may already have inlined a weakened copy into a caller of the same file.)
   Other duplicated symbols (C++ methods with real names, data, helpers): the best-ranked
   file's definition wins; for data the larger definition among equal ranks.
2. C++ static initialisers of game objects (__DATA,__mod_init_func) are moved to
   __DATA,__fe9_initfn; host_main.cpp runs them at the point of the GameCube's __init_cpp.
3. Data and stubs: tools/port/gen_data.py (HostGen) generates every game data object not
   defined in C and stubs for every symbol still unresolved.

Outputs (in --out-dir): objects.txt (linker -filelist), patched objects in sel/,
host_data.c, host_stubs.c, data_report.txt, selection.tsv, link_report.txt.
"""
import argparse, json, os, re, shutil, struct, subprocess, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
MAIN = os.path.join(os.path.dirname(ROOT), 'decomp')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_data  # noqa: E402

N_WEAK_DEF = 0x80
RENAMED = {'fe9_game_main': 'main'}   # host name -> game symbol (host_sources.py -Dmain=...)
INIT_SECT = b'__fe9_initfn'           # host main runs these (section$start/end$__DATA$__fe9_initfn)


def macho_symbols(path):
    """-> (defs {name: (weak, size)}, undefs set); C-level names (leading '_' removed)"""
    d = open(path, 'rb').read()
    magic, _cpu, _sub, _ft, ncmds = struct.unpack_from('<IiiII', d, 0)
    assert magic == 0xfeedfacf, path
    off, sects, symtab = 32, [None], None
    for _ in range(ncmds):
        cmd, cs = struct.unpack_from('<II', d, off)
        if cmd == 0x19:   # LC_SEGMENT_64
            nsects = struct.unpack_from('<I', d, off + 64)[0]
            for k in range(nsects):
                so = off + 72 + 80 * k
                addr, size = struct.unpack_from('<QQ', d, so + 32)
                sects.append((addr, size))
        elif cmd == 2:
            symtab = struct.unpack_from('<IIII', d, off + 8)
        off += cs
    defs, undefs, allsyms = {}, set(), []
    if not symtab:
        return defs, undefs
    symoff, nsyms, stroff, _ = symtab
    for i in range(nsyms):
        strx, typ, sect, desc, val = struct.unpack_from('<IBBHQ', d, symoff + 16 * i)
        if typ & 0xE0:   # stab
            continue
        e = d.index(b'\0', stroff + strx)
        name = d[stroff + strx:e].decode('latin-1')
        if (typ & 0x0E) == 0x0E:
            allsyms.append((sect, val, name, typ, desc))
        elif (typ & 0x0E) == 0 and (typ & 1):
            if val:   # common symbol (C tentative definition): merges with any definition
                defs.setdefault(name[1:] if name.startswith('_') else name, (True, val))
            else:
                undefs.add(name[1:] if name.startswith('_') else name)
    allsyms.sort()
    for j, (sect, val, name, typ, desc) in enumerate(allsyms):
        if not (typ & 1) or (typ & 0x10):
            continue
        end = sects[sect][0] + sects[sect][1] if sect < len(sects) else val
        for s2, v2, *_r in allsyms[j + 1:]:
            if s2 == sect and v2 > val:
                end = v2
                break
            if s2 != sect:
                break
        defs[name[1:] if name.startswith('_') else name] = (bool(desc & N_WEAK_DEF), end - val)
    return defs, undefs


def _is_elf_file(path):
    with open(path, 'rb') as f:
        return f.read(4) == b'\x7fELF'


def _elf_sections(d):
    """-> [(name, type, flags, offset, size, link, entsize)] of an ELF64 little-endian object"""
    shoff = struct.unpack_from('<Q', d, 0x28)[0]
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x3A)
    raw = [struct.unpack_from('<IIQQQQIIQQ', d, shoff + i * shentsize) for i in range(shnum)]
    stro = raw[shstrndx][4] if shnum else 0
    out = []
    for (nm, typ, flags, _addr, off, size, link, _info, _al, ent) in raw:
        e = d.index(b'\0', stro + nm)
        out.append((bytes(d[stro + nm:e]), typ, flags, off, size, link, ent))
    return out


def elf_symbols(path):
    """-> (defs {name: (weak, size)}, undefs set); ELF64 x86-64 (Linux, RD docs/port/LINUX.md)"""
    d = open(path, 'rb').read()
    sects = _elf_sections(d)
    defs, undefs = {}, set()
    for (_n, typ, _f, off, size, link, ent) in sects:
        if typ != 2:   # SHT_SYMTAB
            continue
        stro = sects[link][3]
        for i in range(1, size // (ent or 24)):
            nm, info, _other, shndx, _val, sz = struct.unpack_from('<IBBHQQ', d, off + i * 24)
            bind = info >> 4
            if bind not in (1, 2):   # STB_GLOBAL, STB_WEAK
                continue
            e = d.index(b'\0', stro + nm)
            name = d[stro + nm:e].decode('latin-1')
            if shndx == 0:
                undefs.add(name)
            elif shndx == 0xFFF2:    # SHN_COMMON
                defs.setdefault(name, (True, sz))
            else:
                defs[name] = (bind == 2, sz)
    return defs, undefs


# ---- Windows x64: PE/COFF objects of LLVM-MinGW (RD port tools/port/host_link.py) ----
IMAGE_FILE_MACHINE_AMD64 = 0x8664
IMAGE_SYM_CLASS_EXTERNAL = 2
IMAGE_SYM_CLASS_STATIC = 3
IMAGE_SYM_CLASS_WEAK_EXTERNAL = 105
IMAGE_SCN_LNK_COMDAT = 0x1000
IMAGE_SCN_MEM_WRITE = 0x80000000
COFF_INIT_SECT = b'.fe9$m\0\0'   # PE sorts .fe9$a < .fe9$m < .fe9$z (host_main.cpp)


def _coff_sym_name(d, off, strtab):
    nb = d[off:off + 8]
    if struct.unpack_from('<I', nb, 0)[0] == 0:
        so = struct.unpack_from('<I', nb, 4)[0]
        e = d.index(b'\0', strtab + so)
        return d[strtab + so:e].decode('latin-1')
    return bytes(nb).rstrip(b'\0').decode('latin-1')


def _coff_sect_name(d, so, strtab):
    raw = bytes(d[so:so + 8]).rstrip(b'\0')
    if raw.startswith(b'/') and strtab:
        try:
            off = int(raw[1:])
            e = d.index(b'\0', strtab + off)
            return bytes(d[strtab + off:e])
        except ValueError:
            pass
    return raw


def _is_coff_init_sect(name):
    return name.startswith(b'.CRT$XCU') or name == b'.ctors' or name.startswith(b'.ctors.')


def _is_coff_file(path):
    with open(path, 'rb') as f:
        hdr = f.read(4)
    return len(hdr) == 4 and struct.unpack_from('<H', hdr, 0)[0] == IMAGE_FILE_MACHINE_AMD64 \
        and struct.unpack_from('<I', hdr, 0)[0] != 0xfeedfacf


def coff_symbols(path):
    """-> (defs {name: (weak, size)}, undefs set); COFF x86-64 (C names have no '_' prefix)"""
    d = open(path, 'rb').read()
    machine, nsects, _ts, symoff, nsyms, opthdr, _chars = struct.unpack_from('<HHIIIHH', d, 0)
    assert machine == IMAGE_FILE_MACHINE_AMD64, path
    sects = [None]
    for k in range(nsects):
        so = 20 + opthdr + 40 * k
        sects.append((struct.unpack_from('<I', d, so + 16)[0], struct.unpack_from('<I', d, so + 36)[0]))
    defs, undefs, allsyms = {}, set(), []
    if not symoff or not nsyms:
        return defs, undefs
    strtab = symoff + 18 * nsyms
    i = 0
    while i < nsyms:
        o = symoff + 18 * i
        val, sect, _typ, sc, naux = struct.unpack_from('<IhHBB', d, o + 8)
        name = _coff_sym_name(d, o, strtab)
        if sect > 0:
            allsyms.append((sect, val, name, sc))
        if sc == IMAGE_SYM_CLASS_EXTERNAL:
            if sect == 0:
                if val == 0:
                    undefs.add(name)
                else:
                    defs[name] = (True, val)   # common symbol
            elif sect == -1:
                defs[name] = (False, 0)        # absolute symbol
        elif sc == IMAGE_SYM_CLASS_WEAK_EXTERNAL:
            is_def = True
            if naux >= 1:
                tag = struct.unpack_from('<I', d, o + 18)[0]
                if tag < nsyms:
                    is_def = struct.unpack_from('<h', d, symoff + 18 * tag + 12)[0] > 0
            if is_def:
                defs[name] = (True, 0)
            else:
                undefs.add(name)
        i += 1 + naux
    allsyms.sort()
    for j, (sect, val, name, sc) in enumerate(allsyms):
        if sc != IMAGE_SYM_CLASS_EXTERNAL:
            continue
        end = sects[sect][0] if sect < len(sects) else val
        for s2, v2, *_r in allsyms[j + 1:]:
            if s2 == sect and v2 > val:
                end = v2
                break
            if s2 != sect:
                break
        weak = bool(sects[sect][1] & IMAGE_SCN_LNK_COMDAT) if sect < len(sects) else False
        defs[name] = (weak, max(0, end - val))
    return defs, undefs


def _coff_init_sects(d):
    _m, nsects, _ts, symoff, nsyms, opthdr, _c = struct.unpack_from('<HHIIIHH', d, 0)
    strtab = symoff + 18 * nsyms if symoff and nsyms else 0
    return [20 + opthdr + 40 * k for k in range(nsects)
            if _is_coff_init_sect(_coff_sect_name(d, 20 + opthdr + 40 * k, strtab))]


def coff_weaken(src, dst, names, move_init=False):
    """COFF has no weak flag on a definition: the duplicate strong definitions in `names` become
    undefined references (value 0, section 0), so lld binds them, also inside this object, to
    the selected definition; with move_init .CRT$XCU / .ctors become .fe9$m (host_main.cpp runs
    the pointers between .fe9$a and .fe9$z at the point of __init_cpp)."""
    d = bytearray(open(src, 'rb').read())
    machine, nsects, _ts, symoff, nsyms, opthdr, _chars = struct.unpack_from('<HHIIIHH', d, 0)
    assert machine == IMAGE_FILE_MACHINE_AMD64, src
    strtab = symoff + 18 * nsyms if symoff and nsyms else 0
    done = 0
    if move_init:
        for so in _coff_init_sects(d):
            d[so:so + 8] = COFF_INIT_SECT
            chars = struct.unpack_from('<I', d, so + 36)[0]
            struct.pack_into('<I', d, so + 36, chars & ~IMAGE_SCN_MEM_WRITE)   # as .fe9$a/$z (const)
            done += 1
    if names and symoff and nsyms:
        comdat = set(k + 1 for k in range(nsects)
                     if struct.unpack_from('<I', d, 20 + opthdr + 40 * k + 36)[0] & IMAGE_SCN_LNK_COMDAT)
        i = 0
        while i < nsyms:
            o = symoff + 18 * i
            _val, sect, _typ, sc, naux = struct.unpack_from('<IhHBB', d, o + 8)
            if sc == IMAGE_SYM_CLASS_EXTERNAL and sect > 0 and _coff_sym_name(d, o, strtab) in names:
                if sect in comdat:
                    d[o + 16] = IMAGE_SYM_CLASS_STATIC   # an inline copy: stays, local to this object
                else:
                    struct.pack_into('<Ih', d, o + 8, 0, 0)
                done += 1
            i += 1 + naux
    with open(dst, 'wb') as f:
        f.write(d)
    return done


def obj_symbols(path):
    if _is_coff_file(path):
        return coff_symbols(path)
    return elf_symbols(path) if _is_elf_file(path) else macho_symbols(path)


ELF_INIT_SECT = 'fe9_initfn'   # the linker defines __start_/__stop_fe9_initfn (host_main.cpp)


def _elf_init_sects(d):
    return [n for (n, typ, *_r) in _elf_sections(d)
            if typ == 14 and (n == b'.init_array' or n.startswith(b'.init_array.') or n == b'.ctors' or n.startswith(b'.ctors.'))]


def elf_weaken(src, dst, names, move_init=False):
    """ELF: STB_GLOBAL -> STB_WEAK on the definitions in `names` (in a copy of the object), and
    with move_init the .init_array sections become fe9_initfn (llvm-objcopy): a plain data
    section the host main runs at the point of __init_cpp."""
    d = bytearray(open(src, 'rb').read())
    sects = _elf_sections(d)
    done = 0
    if names:
        for (_n, typ, _f, off, size, link, ent) in sects:
            if typ != 2:
                continue
            stro = sects[link][3]
            for i in range(1, size // (ent or 24)):
                o = off + i * 24
                nm, info, _other, shndx = struct.unpack_from('<IBBH', d, o)
                if (info >> 4) != 1 or shndx == 0:
                    continue
                e = d.index(b'\0', stro + nm)
                if d[stro + nm:e].decode('latin-1') in names:
                    d[o + 4] = (2 << 4) | (info & 0xF)
                    done += 1
    with open(dst, 'wb') as f:
        f.write(d)
    if move_init:
        objcopy = os.environ.get('FE9_OBJCOPY') or shutil.which('llvm-objcopy') or 'objcopy'
        args = [objcopy]
        for n in _elf_init_sects(d):
            args += ['--rename-section', '%s=%s,alloc,load,data,contents' % (n.decode(), ELF_INIT_SECT)]
            done += 1
        subprocess.run(args + [dst], check=True)
    return done


def has_mod_init(path):
    if _is_coff_file(path):
        return bool(_coff_init_sects(open(path, 'rb').read()))
    if _is_elf_file(path):
        return bool(_elf_init_sects(open(path, 'rb').read()))
    d = open(path, 'rb').read(16384)
    return b'__mod_init_func' in d


def weaken(src, dst, names, move_init=False):
    """copy src to dst with N_WEAK_DEF on the external definitions in `names`; with
    move_init, the C++ static initialiser list (__DATA,__mod_init_func) becomes a plain
    data section __DATA,__fe9_initfn, so dyld does not run game initialisers before the
    host main (the GameCube runs them from __init_cpp after OSInit)."""
    if _is_coff_file(src):
        return coff_weaken(src, dst, names, move_init=move_init)
    if _is_elf_file(src):
        return elf_weaken(src, dst, names, move_init=move_init)
    d = bytearray(open(src, 'rb').read())
    ncmds = struct.unpack_from('<I', d, 16)[0]
    off, done = 32, 0
    for _ in range(ncmds):
        cmd, cs = struct.unpack_from('<II', d, off)
        if cmd == 0x19 and move_init:
            nsects = struct.unpack_from('<I', d, off + 64)[0]
            for k in range(nsects):
                so = off + 72 + 80 * k
                if d[so:so + 16].rstrip(b'\0') == b'__mod_init_func':
                    d[so:so + 16] = INIT_SECT.ljust(16, b'\0')
                    flags = struct.unpack_from('<I', d, so + 64)[0]
                    struct.pack_into('<I', d, so + 64, flags & ~0xFF)   # S_MOD_INIT_FUNC_POINTERS -> S_REGULAR
                    done += 1
        if cmd == 2:
            symoff, nsyms, stroff, _ = struct.unpack_from('<IIII', d, off + 8)
            for i in range(nsyms):
                o = symoff + 16 * i
                strx, typ, _sect, desc = struct.unpack_from('<IBBH', d, o)
                if (typ & 0x0F) != 0x0F or (typ & 0xE0):
                    continue
                e = d.index(b'\0', stroff + strx)
                name = d[stroff + strx:e].decode('latin-1')
                if (name[1:] if name.startswith('_') else name) in names:
                    struct.pack_into('<H', d, o + 6, desc | N_WEAK_DEF)
                    done += 1
        off += cs
    with open(dst, 'wb') as f:
        f.write(d)
    return done


def src_of(obj):
    """source path (src/...) of a game object, None for host objects"""
    i = max(obj.rfind('/src/game/'), obj.rfind('/src/fepor/'))
    if i < 0:
        return None
    rel = obj[i + 1:]
    rel = rel[:-4] if rel.endswith('.obj') else rel[:-2] if rel.endswith('.o') else rel   # COFF: .obj
    return rel[:-4] if rel.endswith('.c.cpp') else rel   # C file wrapped as C++ (cxx_wrap.py)


def file_kind(rel):
    if rel is None:
        return 'host'
    if '/wip/' in rel:
        return 'wip'
    return 'fepor' if rel.startswith('src/fepor/') else 'game'


def load_json(rel):
    for base in (ROOT, MAIN):
        p = os.path.join(base, rel)
        if os.path.exists(p):
            return json.load(open(p))
    return None


def unit_file(unit):
    """split unit -> source path"""
    if not unit:
        return None
    for ext in ('', '.c', '.cpp', '.cp'):
        cand = 'src/' + unit + ext
        if os.path.isfile(os.path.join(ROOT, cand)):
            return cand
    return 'src/' + unit


# ---- Linux x86-64: narrow return values (docs/port/LINUX.md) ----
# PowerPC (and Apple arm64) callees return a u8 / s16 ... extended to the full register; on x86-64
# clang leaves the upper bits of eax undefined (`setl %al; ret`, a signed char zero-extended).
# Game files often declare such a function with an int / s32 result, and then read garbage. The
# selected definition of every game function with a narrow integer result is renamed to
# <name>__nr in its object, and <name> becomes a thunk that calls it and extends the result as
# its type says (functions with stack arguments or by-value structs are left alone).
NARROW_EXT = {}
for _t in ('u8', 'unsigned char', 'uint8_t', 'char', 'bool', '_Bool', 'BOOL8', 'unsigned __int8', 'GXBool', 'ui8', 'M2C_UNK8U'):
    NARROW_EXT[_t] = 'movzbl %al, %eax'
for _t in ('s8', 'signed char', 'int8_t', 'M2C_UNK8'):
    NARROW_EXT[_t] = 'movsbl %al, %eax'
for _t in ('u16', 'unsigned short', 'uint16_t', 'unsigned short int', 'ui16', 'OSError'):
    NARROW_EXT[_t] = 'movzwl %ax, %eax'
for _t in ('s16', 'short', 'signed short', 'int16_t', 'short int', 'signed short int', 'M2C_UNK16'):
    NARROW_EXT[_t] = 'movswl %ax, %eax'
FP_TYPES = {'f32', 'f64', 'float', 'double', 'const f32', 'const f64', 'const float', 'const double'}
INT_WORDS = {'u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64', 'int', 'unsigned', 'signed', 'char', 'short',
             'long', 'bool', '_Bool', 'BOOL', 'BOOL8', 'size_t', 'uintptr_t', 'intptr_t', 'uint8_t', 'int8_t',
             'uint16_t', 'int16_t', 'uint32_t', 'int32_t', 'uint64_t', 'int64_t', 'const', 'volatile', 'register',
             'enum', 'UNK_TYPE', 'M2C_UNK', 's32_', 'Fn80256FF0Arg'}
_src_cache = {}


def _strip_comments(t):
    t = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), t, flags=re.S)
    return re.sub(r'//[^\n]*', '', t)


def narrow_return(rel, fn):
    """extension instruction for a thunk of game function fn defined in rel, or None"""
    if rel is None:
        return None
    if rel not in _src_cache:
        path = os.path.join(ROOT, rel)
        _src_cache[rel] = _strip_comments(open(path, errors='replace').read()) if os.path.exists(path) else ''
    t = _src_cache[rel]
    m = re.search(r'(?:^|[;}\n])[ \t]*((?:(?:static|extern\s+"C"|extern|inline|__inline|asm)\s+)*)([A-Za-z_][\w \t]*?)[ \t]+'
                  + re.escape(fn) + r'\s*\(([^;{}]*)\)\s*\{', t)
    if not m or 'static' in m.group(1):
        return None
    ret = ' '.join(m.group(2).replace('const ', '').split())
    ext = NARROW_EXT.get(ret)
    if not ext:
        return None
    args = m.group(3).strip()
    if '...' in args or '(' in args:
        return None
    nint = nfp = 0
    if args and args != 'void':
        depth, cur, parts = 0, '', []
        for ch in args:
            if ch == ',' and depth == 0:
                parts.append(cur)
                cur = ''
                continue
            depth += ch in '<[' and 1 or 0
            depth -= ch in '>]' and 1 or 0
            cur += ch
        parts.append(cur)
        for q in parts:
            q = q.strip()
            words = re.findall(r'[A-Za-z_]\w*', q)
            if '*' in q or '[' in q:
                nint += 1
            elif words and (' '.join(words[:-1]) in FP_TYPES or ' '.join(words) in FP_TYPES or words[0] in ('f32', 'f64', 'float', 'double')):
                nfp += 1
            elif words and all(w in INT_WORDS for w in (words[:-1] if len(words) > 1 else words)):
                nint += 1
            else:
                return None   # a struct / unknown typedef by value
    if gen_data.IS_WIN and nint + nfp > 4:   # Win64: 4 register slots in all, then the stack
        return None
    if nint > 6 or nfp > 8:
        return None
    return ext


def narrow_thunks(pairs):
    out = ['/* GENERATED by host_link.py: narrow-return thunks (x86-64) */']
    if gen_data.IS_WIN:   # COFF symbol directives; 32 bytes of shadow space for the callee
        for fn, ext in sorted(pairs):
            out.append('__asm__(\".text\\n.globl %s\\n.def %s; .scl 2; .type 32; .endef\\n.p2align 4\\n%s:\\n'
                       '\\tsubq $40, %%rsp\\n\\tcall %s__nr\\n\\t%s\\n\\taddq $40, %%rsp\\n\\tret\\n\");' % (fn, fn, fn, fn, ext))
        return '\n'.join(out) + '\n'
    for fn, ext in sorted(pairs):
        out.append('__asm__(".text\\n.globl %s\\n.type %s,@function\\n.p2align 4\\n%s:\\n'
                   '\\tsubq $8, %%rsp\\n\\tcall %s__nr\\n\\t%s\\n\\taddq $8, %%rsp\\n\\tret\\n'
                   '.size %s, .-%s\\n");' % (fn, fn, fn, fn, ext, fn, fn))
    return '\n'.join(out) + '\n'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--objects-list', required=True, help='file with the game object paths (one per line)')
    ap.add_argument('--host', nargs='*', default=[], help='host objects (always linked, their definitions win)')
    ap.add_argument('--extern-libs', nargs='*', default=[],
                    help='static libraries linked after the objects (P4: Aurora); their global '
                         'definitions count as defined (SDK names -> forwards instead of stubs)')
    ap.add_argument('--out-dir', required=True)
    a = ap.parse_args()
    out = a.out_dir
    seld = os.path.join(out, 'sel')
    os.makedirs(seld, exist_ok=True)

    objs = [l.strip() for l in open(a.objects_list) if l.strip()]
    syms = gen_data.load_symbols()
    units = gen_data.UnitMap()
    game_funcs = gen_data.game_functions(syms, units)
    cov = load_json('build/c_coverage.json') or {'files': {}, 'functions': {}}
    tsv_file = cov.get('files', {})
    klass = {f: k for k, lst in cov.get('functions', {}).items() for f in lst}
    own_unit = {fn: unit_file(units.unit_of(syms[fn][1])) for fn in game_funcs}

    info = {}
    for o in objs + a.host:
        info[o] = obj_symbols(o)
    host = set(a.host)

    def game_name(n):
        return RENAMED.get(n, n)

    def rank(o, n):
        if o in host:
            return (0, 0, o)
        rel = src_of(o)
        gn = game_name(n)
        if rel is not None and rel == tsv_file.get(gn):
            r = 1
        elif rel is not None and rel == own_unit.get(gn):
            r = 2
        elif file_kind(rel) == 'wip':
            r = 4
        else:
            r = 3
        m = re.search(r'([0-9A-F]{8})$', gn)
        base = os.path.basename(rel or '')
        named = 0 if (base.startswith(gn + '.') or (m and base.startswith('text_' + m.group(1) + '.'))) else 1
        return (r, named, rel or o)

    # definitions per symbol (strong only; weak ones coalesce on their own)
    strong = {}
    for o, (defs, _u) in info.items():
        for n, (weak, _size) in defs.items():
            if not weak:
                strong.setdefault(n, []).append(o)
    chosen = {}
    for n, os_ in strong.items():
        if game_name(n) in game_funcs or n.startswith('fn_'):
            chosen[n] = min(os_, key=lambda o: rank(o, n))
    linked = set(host) | set(chosen.values())
    # objects that are the only (best) definition of something a linked object needs
    while True:
        need, have = set(), set()
        for o in linked:
            need |= info[o][1]
            have |= set(info[o][0])
        add = set()
        for n in need - have:
            if n in strong:
                add.add(min(strong[n], key=lambda o: rank(o, n)))
        add -= linked
        if not add:
            break
        linked |= add
    # resolve every multiply-defined strong symbol among the linked objects
    to_weaken = {}
    for n, os_ in strong.items():
        cand = [o for o in os_ if o in linked]
        if len(cand) < 2:
            if cand and n not in chosen:
                chosen[n] = cand[0]
            continue
        if n in chosen and chosen[n] in linked:
            best = chosen[n]
        else:
            best = min(cand, key=lambda o: (rank(o, n)[0], -info[o][0][n][1], rank(o, n)[1:]))
            chosen[n] = best
        for o in cand:
            if o != best:
                to_weaken.setdefault(o, set()).add(n)
    # COFF: an inline copy (COMDAT) next to a strong definition in another object is a
    # duplicate for lld (ELF: weak, it coalesces); coff_weaken makes such a copy local
    if gen_data.IS_WIN:
        for o in linked - host:
            for n, (weak, _size) in info[o][0].items():
                if weak and any(c != o and c in linked for c in strong.get(n, ())):
                    to_weaken.setdefault(o, set()).add(n)
    # Linux: narrow-return thunks (see narrow_return)
    renames, thunks = {}, []
    if gen_data.IS_X86 and not os.environ.get('FE9_NO_NARROW_THUNKS'):
        for n, o in chosen.items():
            if o in host or n not in game_funcs or not n.startswith('fn_') or n not in info[o][0]:
                continue
            ext = narrow_return(src_of(o), n)
            if ext:
                renames.setdefault(o, []).append(n)
                thunks.append((n, ext))
    # write objects (patched copies where needed)
    files, ninit = [], 0
    for i, o in enumerate(sorted(linked - host)):
        mi = has_mod_init(o)
        ninit += mi
        if o in to_weaken or mi or o in renames:
            dst = os.path.join(seld, '%04d_%s' % (i, os.path.basename(o)))
            weaken(o, dst, to_weaken.get(o, set()), move_init=mi)
            if o in renames:
                objcopy = os.environ.get('FE9_OBJCOPY') or shutil.which('llvm-objcopy') or 'objcopy'
                args = [objcopy]
                for n in renames[o]:
                    args += ['--redefine-sym', '%s=%s__nr' % (n, n)]
                subprocess.run(args + [dst], check=True)
                if gen_data.IS_WIN:   # COFF: a call and an address both use REL32, no check
                    files.append(dst.replace('\\', '/'))
                    continue
                # an address taken inside the object (a handler table, a callback) names the
                # unextended definition, not the thunk: report it (fix: return an int under TARGET_PC)
                rel = subprocess.run([shutil.which('llvm-readelf') or 'readelf', '-r', dst], capture_output=True, text=True).stdout
                for ln in rel.splitlines():
                    if '__nr' in ln and 'PLT32' not in ln:
                        print('host_link: warning: address of a narrow-return function taken in %s: %s'
                              % (src_of(o), ln.split()[-1] if ln.split() else ln))
            files.append(dst.replace('\\', '/'))
        else:
            files.append(o)
    # markers around the game objects (ld64 lays __text out in input order)
    marks = []
    for nm_ in ('fe9_game_text_begin', 'fe9_game_text_end'):
        src = os.path.join(out, nm_ + '.c')
        obj = os.path.join(out, nm_ + '.o')
        with open(src, 'w') as f:
            f.write('/* GENERATED by host_link.py */\nvoid %s(void) {}\n' % nm_)
        flags = ['-fPIE'] if gen_data.IS_LINUX else [] if gen_data.IS_WIN else ['-arch', 'arm64']
        subprocess.run([os.environ.get('FE9_CC') or ('clang' if gen_data.IS_X86 else 'cc'), '-c', '-O0'] + flags + [src, '-o', obj], check=True)
        marks.append(obj.replace('\\', '/'))
    files = [marks[0]] + files + [marks[1]]
    with open(os.path.join(out, 'objects.txt'), 'w') as f:
        if gen_data.IS_X86:   # a response file (@objects.txt): quote paths with spaces
            f.write('\n'.join('"%s"' % p if ' ' in p else p for p in files) + '\n')
        else:
            f.write('\n'.join(files) + '\n')

    # symbol sets of what is linked -> data + stubs
    defined, undefined = set(), set()
    for o in linked:
        defined |= set(info[o][0])
        undefined |= info[o][1]
    defined |= {game_name(n) for n in defined if n in RENAMED}
    for lib in a.extern_libs:
        if gen_data.IS_X86:
            nm_args = [os.environ.get('FE9_NM') or 'llvm-nm', '--defined-only', '-g'] + (['-D'] if '.so' in os.path.basename(lib) else []) + [lib]
        else:
            nm_args = ['nm', '-gU', lib]
        out_ = subprocess.run(nm_args, capture_output=True, text=True).stdout
        for line in out_.splitlines():
            parts = line.split()
            if gen_data.IS_X86:
                if len(parts) == 3 and parts[1] in ('T', 'D', 'S', 'B', 'R', 'W', 'V', 'i'):
                    defined.add(parts[2].split('@')[0])   # versioned (libSDL3.so: SDL_SetHint@@SDL3_0.0.0)
                elif len(parts) == 2 and parts[0] in ('T', 'D', 'S', 'B', 'R', 'W', 'V', 'i'):
                    defined.add(parts[1].split('@')[0])
            elif len(parts) == 3 and parts[1] in ('T', 'D', 'S', 'B'):
                defined.add(parts[2][1:] if parts[2].startswith('_') else parts[2])
    g = gen_data.HostGen(defined, undefined - defined)
    res = g.run(os.path.join(out, 'host_data.c'), os.path.join(out, 'host_stubs.c'), os.path.join(out, 'data_report.txt'))
    if thunks:
        with open(os.path.join(out, 'host_stubs.c'), 'a') as f:
            f.write(narrow_thunks(thunks))
    print('narrow-return thunks: %d' % len(thunks))
    if True:   # written on every platform (a CMake output); only the Linux link uses it
        # ELF symbol interposition: with -rdynamic every global of the executable is exported, and
        # a shared library's call to a C library function the game also defines (MSL sprintf, pow,
        # sqrt, sinf ...) would bind to the game's version (the NVIDIA shader compiler crashed on
        # it). Those names stay local to the executable (version script; macOS has two-level
        # namespaces). The executable's own references still bind to them, as on the Mac.
        objdefs = set().union(*(set(info[o][0]) for o in linked)) | set(g.objs) | set(g.stubs)   # also generated data (the game's MSL errno!) and stubs
        hidden = sorted(n for n in objdefs if n in g.sysyms and re.match(r'^[A-Za-z_][A-Za-z0-9_]*$', n)
                        and not n.startswith('_Z')) if gen_data.IS_LINUX else []
        with open(os.path.join(out, 'exports.ver'), 'w') as f:
            f.write('/* GENERATED by host_link.py: C library names the game defines, not exported */\n{\n  global: *;\n')
            if hidden:
                f.write('  local:\n' + ''.join('    %s;\n' % n for n in hidden))
            f.write('};\n')

    # selection table + statistics
    by_func = {}
    for n, o in chosen.items():
        if n in RENAMED.values():      # the host's own main(), not the game's
            continue
        gn = game_name(n)
        if gn in game_funcs:
            by_func[gn] = o
    inv_ren = {v: k for k, v in RENAMED.items()}
    cnt = {}
    with open(os.path.join(out, 'selection.tsv'), 'w') as f:
        f.write('# function\tclass (c_coverage)\tselected\tsource\tcandidates\n')
        for fn in sorted(game_funcs, key=lambda n: syms[n][1]):
            o = by_func.get(fn)
            cands = len(strong.get(inv_ren.get(fn, fn), []))
            if o is None:
                k = 'stub' if fn in res['stubs'] else 'missing-unreferenced'
                src = '-'
            elif o in host:
                k, src = 'host', os.path.basename(o)
            else:
                src = src_of(o)
                r = rank(o, inv_ren.get(fn, fn))[0]
                k = {1: 'tsv-file', 2: 'own-unit', 3: 'other-copy', 4: 'wip'}[r]
                if r == 1:
                    k += '-' + klass.get(fn, '?')          # tsv-file-equiv / tsv-file-draft
                elif r == 2 and klass.get(fn) != 'exact':
                    k += '-' + klass.get(fn, 'nonexact')   # own unit, but not the C the TSV names
            cnt[k] = cnt.get(k, 0) + 1
            f.write('%s\t%s\t%s\t%s\t%d\n' % (fn, klass.get(fn, '?'), k, src, cands))
    nweak = sum(len(v) for v in to_weaken.values())
    lk = {}
    for o in linked - host:
        k = file_kind(src_of(o))
        lk[k] = lk.get(k, 0) + 1
    with open(os.path.join(out, 'link_report.txt'), 'w') as f:
        f.write('objects compiled: %d; linked: %d %s; host objects: %d\n' % (len(objs), len(linked - host),
                                                                          sorted(lk.items()), len(host)))
        f.write('game functions: %d; by definition: %s\n' % (len(game_funcs), sorted(cnt.items(), key=lambda x: -x[1])))
        f.write('weakened duplicate definitions: %d in %d objects\n' % (nweak, len(to_weaken)))
        f.write('objects with C++ static initialisers (moved to __fe9_initfn): %d\n' % ninit)
        f.write('data: %d generated %s; %d game data objects defined in C\n' % (
            sum(res['kinds'].values()), sorted(res['kinds'].items(), key=lambda x: -x[1]), len(res['in_c'])))
        f.write('stubs: %d (forwards %d, inert %d); groups %s\n' % (
            len(res['stubs']), len(res['forwards']), len(res['inert']), sorted(res['groups'].items(), key=lambda x: -x[1])))
        f.write('ctors: %d game (%d library, %d without definition skipped)\n' % (
            len(res['ctors']), len(res['ctors_lib']), len(res['ctors_undef'])))
    print(open(os.path.join(out, 'link_report.txt')).read(), end='')


if __name__ == '__main__':
    main()
