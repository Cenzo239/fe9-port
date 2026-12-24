#!/usr/bin/env python3
"""Windows x64 calling-convention shims for the game TUs (docs/port/WIN64_ABI.md).

Modelled on the RD port's tools/port/win64_abi.py (fe10-decomp, docs/port/WINDOWS.md 3.4).
The game declares many functions in other files with a prototype that is not the one of the
definition. PowerPC, Apple arm64 and SysV x86-64 tolerate some of those differences, Win64 does
not:

  (a) parameter order: a declaration lists the int and float parameters in another order than
      the definition (`fn_X(f32, f32, void *)` for `fn_X(void *, f32, f32)`). PowerPC, arm64
      and SysV count int and float registers separately, so the call works there; Win64 shares
      four positional slots (rcx/xmm0, rdx/xmm1, r8/xmm2, r9/xmm3, then the stack).
  (b) narrow integers: a parameter declared u8/s16 where the definition takes a wider integer
      (the caller may write only cl/cx), and from the 5th argument on a 4-byte value where the
      definition takes 8 bytes (pointer, s64): the stack slot's upper half stays undefined.
  (c) narrow returns: a function defined returning u8/s16/... declared returning int. Win64
      leaves the upper bits of eax undefined (PowerPC code returns a full register).

The sources are not edited. For every game file host_sources.py selects, this pass reads the
text that is compiled (the host_tu.py TU under build/port-host/tu/gen, or the source), finds each
active (TARGET_PC=1, _WIN32) declaration of a game function fn_XXXXXXXX and compares it with the
definition host_link.py will select (same rank table). Calls of host functions (Dolphin SDK
names GX*, OS*, DVD*, CARD*, ARQ*, PSMTX*, ...) are compared the same way with the prototype the
link ends in: port/dol-extra fe9_<name> (gen_data.py's forward), else Aurora's declaration (not
renamed by port/aurora/aurora_rename.h), PS* -> C_*, port/include. Where Win64 needs it, it writes a copy of
the file to <out dir>/win64_abi/ in which every declaration of that function is followed by a
function-like macro:

  (a), (b)  #define fn_X(...) (fe9_w64_c<FE9_W64_RET(fn_X), FE9_W64_ARGS(fn_X), R2, V,
                fe9_w64_list<float, fe9_w64_word, fe9_w64_word>, 2, 0, 1>::callv(&fn_X, ##__VA_ARGS__))
            the declared parameter types come from decltype(fn_X); each argument is converted to
            its declared type (as the call did), then to the definition's slot: integers,
            pointers and small structs to a fully written 64-bit word, floats/doubles to the
            definition's type, other structs by address; the list after the slot types names
            the declared argument of each slot (-1: none, 0). The function is called through a
            pointer of the definition's slot types (R2: its result type, V: variadic). Missing
            arguments (host_tu's `s32 = 0` defaults) become 0, extra ones follow as they are.
  (c)       #define fn_X(...) ((FE9_W64_RET(fn_X))(unsigned char)(fn_X)(__VA_ARGS__))

Each macro is #undef'd in front of every declaration of the function and defined again after it
(a `#line` restores the line numbers, also mid-line declarations). The helpers live in
<out dir>/win64_abi/fe9_win64_abi.h (C++ only: every game TU is C++). Headers with such
declarations are copied (with all headers of their directory) to <out dir>/win64_abi/hdr/<path>,
and the files get an -I to the copy in front of the original directory. A file that defines a
function whose macro a copied header defines gets `#define FE9_W64_DEF_fn_X` at its top.
A function is left alone in a file that defines it, declares it inside a macro of its own, or
declares it in two different ways (report.tsv: skip).

Not covered (docs/port/WIN64_ABI.md, `--audit` estimates them): calls through function
pointers and function words of game data, virtual calls (fe9_vcall), MWCC member pointers
(fe9_ptmf_call), functions with a narrow result whose address is taken, a function that the
calling file defines itself while the link selects another copy, declarations the regular
expressions do not see.

  tools/port/win64_abi.py [--sources build/port-host/sources.cmake] [--out-dir DIR] [--dry-run] [--audit]
                          [--check CLANG [--check-flags '...'] [-j N]]
      standalone: reads the selection from sources.cmake, writes the copies and the report
      (<out dir>/win64_abi/report.tsv) and prints the counts per case; --check runs
      `CLANG -fsyntax-only` with the game's flags on every copy.
host_sources.py calls apply_win64_abi() when it builds for Windows (win32 or FE9_TARGET_OS=windows).
"""
import argparse, hashlib, json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
MAIN = os.path.join(os.path.dirname(ROOT), 'decomp')
SYM_RE = r'fn_80[0-9A-Fa-f]{6}'
# Dolphin SDK names whose definition the host provides (port/dol-extra, Aurora): GX*, OS*, ...
HOST_RE = (r'(?:__)?(?:GX|OS|DVD|PAD|VI|AXFX|AX|AI|ARQ|AR|DSP|CARD|PSMTX|PSVEC|PSQUAT|C_MTX|C_VEC|C_QUAT|'
           r'MTX|VEC|QUAT|SI|EXI|THP|GD|DTK|GBA|LC|DB)[A-Z]\w*')
ANY_RE = r'(?:' + SYM_RE + r'|' + HOST_RE + r')'

# preprocessor symbols the Windows game build defines (1) or not (0); anything else is unknown
# and both branches count as active
PP_KNOWN = {'TARGET_PC': 1, '_WIN32': 1, '_WIN64': 1, '__x86_64__': 1, '_M_X64': 1, '__cplusplus': 1,
            '__MINGW32__': 1, '__MINGW64__': 1, '__clang__': 1,
            '__MWERKS__': 0, '__APPLE__': 0, '__MACH__': 0, '__aarch64__': 0, '__arm64__': 0, '__linux__': 0,
            '__ppc__': 0, '__PPCGEKKO__': 0, 'FE9_LOWWIN': 0}


# ---------------------------------------------------------------------------------------------
# text helpers

def strip_comments(text):
    """comments (and the contents of string/char literals) -> spaces, newlines and offsets kept"""
    out = []
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if c in '"\'':
            j = i + 1
            while j < n and text[j] != c and text[j] != '\n':
                j += 2 if text[j] == '\\' else 1
            j = min(j + 1, n)
            if text[i:j] in ('"C"', '"C++"'):   # extern "C"
                out.append(text[i:j])
            else:
                out.append(c + re.sub(r'[^\n]', ' ', text[i + 1:j - 1]) + (text[j - 1] if j - 1 > i else ''))
            i = j
        elif text.startswith('//', i):
            j = text.find('\n', i)
            j = n if j < 0 else j
            out.append(' ' * (j - i))
            i = j
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r'[^\n]', ' ', text[i:j]))
            i = j
        else:
            k = i
            while k < n and text[k] not in '"\'/':
                k += 1
            if k == i:
                out.append(c)
                k = i + 1
            else:
                out.append(text[i:k])
            i = k
    return ''.join(out)


def _pp_eval(expr):
    """value of an #if expression with only known symbols, else None"""
    e = expr.strip()
    if not e:
        return None
    e = re.sub(r'\bdefined\s*\(\s*(\w+)\s*\)|\bdefined\s+(\w+)',
               lambda m: '1' if PP_KNOWN.get(m.group(1) or m.group(2)) else
               ('0' if (m.group(1) or m.group(2)) in PP_KNOWN else '__unknown__'), e)
    if '__unknown__' in e:
        return None
    toks = re.findall(r'[A-Za-z_]\w*', e)
    for t in toks:
        if t not in PP_KNOWN:
            return None
    e = re.sub(r'[A-Za-z_]\w*', lambda m: str(PP_KNOWN[m.group(0)]), e)
    e = e.replace('&&', ' and ').replace('||', ' or ')
    e = re.sub(r'!(?!=)', ' not ', e)
    e = re.sub(r'\b(\d+)[uUlL]+\b', r'\1', e)
    try:
        return bool(eval(e, {'__builtins__': {}}, {}))
    except Exception:
        return None


def active_lines(clean):
    """per line: active in the Windows build (unknown conditions: both branches active);
    directive lines themselves are inactive. `clean` has its comments stripped."""
    lines = clean.split('\n')
    act = []
    stack = []   # (on, taken, known)
    cont = False
    for line in lines:
        s = line.strip()
        if cont:
            act.append(False)
            cont = s.endswith('\\')
            continue
        m = re.match(r'#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$', s)
        if m:
            kw, ex = m.group(1), m.group(2).strip()
            parent = all(x[0] for x in stack)
            if kw in ('if', 'ifdef', 'ifndef'):
                if kw == 'if':
                    v = _pp_eval(ex)
                else:
                    v = (bool(PP_KNOWN[ex]) if ex in PP_KNOWN else None)
                    if v is not None and kw == 'ifndef':
                        v = not v
                if v is None:
                    stack.append((parent, False, False))
                else:
                    stack.append((parent and v, v, True))
            elif kw == 'elif' and stack:
                _, taken, known = stack.pop()
                parent = all(x[0] for x in stack)
                v = _pp_eval(ex)
                if known and taken:
                    stack.append((False, True, True))
                elif known and v is not None:
                    stack.append((parent and v, v, True))
                else:
                    stack.append((parent, False, False))
            elif kw == 'else' and stack:
                _, taken, known = stack.pop()
                parent = all(x[0] for x in stack)
                stack.append((parent and not taken, True, True) if known else (parent, False, False))
            elif kw == 'endif' and stack:
                stack.pop()
            act.append(False)
            cont = s.endswith('\\')
            continue
        if s.startswith('#'):
            act.append(False)
            cont = s.endswith('\\')
            continue
        act.append(all(x[0] for x in stack))
    return act


def mask(clean, act):
    lines = clean.split('\n')
    return '\n'.join(l if (i < len(act) and act[i]) else ' ' * len(l) for i, l in enumerate(lines))


def split_params(s):
    parts, cur, d = [], [], 0
    for ch in s:
        if ch in '(<[{':
            d += 1
        elif ch in ')>]}':
            d -= 1
        elif ch == ',' and d == 0:
            parts.append(''.join(cur).strip())
            cur = []
            continue
        cur.append(ch)
    t = ''.join(cur).strip()
    if t:
        parts.append(t)
    return parts


# ---------------------------------------------------------------------------------------------
# parameter classification: kind I (integer register / pointer / small struct), F (float),
# D (double) and byte width

_DBL = re.compile(r'\b(?:f64|double)\b')
_FLT = re.compile(r'\b(?:f32|float)\b')
_W1 = re.compile(r'\b(?:u8|s8|uint8_t|int8_t|char|bool|_Bool|BOOL8|GXBool)\b')
_W2 = re.compile(r'\b(?:u16|s16|uint16_t|int16_t|short)\b')
_W8 = re.compile(r'\b(?:u64|s64|uint64_t|int64_t|size_t|uintptr_t|intptr_t|ptrdiff_t|p32arg|fe9_parg|p32ret)\b|\blong\s+long\b')
_W4 = re.compile(r'\b(?:u32|s32|uint32_t|int32_t|int|BOOL|long|signed|unsigned|i32arg|be32|ptr32|fe9_rgba|'
                 r'GXColor|M2C_UNK|UNK_TYPE|FE9_RET8)\b')
_IDENT_ONLY = re.compile(r'^(?:const\s+|volatile\s+|struct\s+|enum\s+|union\s+|class\s+)*[A-Za-z_][\w:]*(?:<[^()]*>)?(?:\s+[A-Za-z_]\w*)?$')
# by-value class types the game passes: their size decides the Win64 slot, which the helper
# header handles; they count as I and 8 bytes only where known
_NARROW_RET = {}
for _t in ('u8', 'unsigned char', 'uint8_t', 'bool', '_Bool', 'BOOL8', 'GXBool', 'M2C_UNK8U', 'char'):
    _NARROW_RET[_t] = 'unsigned char'
for _t in ('s8', 'signed char', 'int8_t', 'M2C_UNK8'):
    _NARROW_RET[_t] = 'signed char'
for _t in ('u16', 'unsigned short', 'uint16_t', 'unsigned short int', 'OSError'):
    _NARROW_RET[_t] = 'unsigned short'
for _t in ('s16', 'short', 'signed short', 'int16_t', 'short int', 'signed short int', 'M2C_UNK16'):
    _NARROW_RET[_t] = 'short'
_WIDE_RET = {'int', 's32', 'u32', 'unsigned int', 'signed int', 'unsigned', 'signed', 'long', 'unsigned long',
             'BOOL', 'M2C_UNK', 'UNK_TYPE', 'int32_t', 'uint32_t', 'FE9_RET8'}


# typedefs of the host headers (Aurora): name -> (kind, width); matrices decay to pointers
TYPE_W = {t: ('I', 8) for t in ('Mtx', 'Mtx44', 'MtxPtr', 'Mtx44Ptr', 'ROMtx', 'ROMtxPtr', 'Mtx23', 'Mtx33',
                                'Mtx43', 'Mtx34', 'OSTime', 'QuaternionPtr', 'VecPtr')}
TYPE_W['OSTick'] = ('I', 4)
TYPE_BASE = {}   # scalar typedef -> its base type (narrow results: GXBool -> u8)


def load_host_types(headers):
    """typedef widths of the host headers: scalar typedefs and enums (4 bytes unless `: type`)"""
    for hp in headers:
        c = strip_comments(open(hp, encoding='utf-8', errors='replace').read())
        for m in re.finditer(r'\btypedef\s+([A-Za-z_][\w \t]*?)\s+([A-Za-z_]\w*)\s*;', c):
            base, name = ' '.join(m.group(1).split()), m.group(2)
            if name in TYPE_W or re.search(r'\b(?:struct|union|enum)\b', base):
                continue
            k, w = classify(base)
            if k:
                TYPE_W.setdefault(name, (k, w))
                TYPE_BASE.setdefault(name, base)
        # function pointer typedefs (callbacks): pointers
        for m in re.finditer(r'\btypedef\s+[\w \t\*]+\(\s*\*\s*([A-Za-z_]\w*)\s*\)\s*\(', c):
            TYPE_W.setdefault(m.group(1), ('I', 8))
        for m in re.finditer(r'\btypedef\s+enum\s*\w*\s*(?::\s*([\w ]+))?\s*\{[^{}]*\}\s*([A-Za-z_]\w*)\s*;', c):
            k, w = classify(m.group(1)) if m.group(1) else ('I', 4)
            TYPE_W.setdefault(m.group(2), (k or 'I', w or 4))


def narrow_ret(ret):
    """C type of a narrow integer result type, '' for any other"""
    r = ret_words(ret)
    seen = 0
    while r in TYPE_BASE and seen < 4:
        if r in _NARROW_RET:
            break
        r = ret_words(TYPE_BASE[r])
        seen += 1
    return _NARROW_RET.get(r, '')


def classify(p):
    """(kind, width) of one parameter, (None, 0) if unknown"""
    p = p.strip()
    if not p or p == '...':
        return None, 0
    if '=' in p:
        p = p.split('=', 1)[0].strip()   # host_tu's `(s32 = 0, f32 = 0, ...)` for unprototyped calls
        if not p:
            return None, 0
    if '(' in p or '*' in p or '[' in p or '&' in p:
        return 'I', 8
    for tok in re.findall(r'[A-Za-z_]\w*', p):
        if tok in TYPE_W:
            return TYPE_W[tok]
    if _DBL.search(p):
        return 'D', 8
    if _FLT.search(p):
        return 'F', 4
    if _W8.search(p):
        return 'I', 8
    if _W1.search(p):
        return 'I', 1
    if _W2.search(p):
        return 'I', 2
    if _W4.search(p):
        return 'I', 4
    if _IDENT_ONLY.match(p):
        return 'I', 4    # typedef (enum, ID types): 4 bytes; a struct by value is handled by size
    return None, 0


def param_list(args):
    """-> ([(kind, width)], variadic) or (None, None) when a parameter is not understood"""
    s = ' '.join(args.split())
    if s in ('', 'void'):
        return [], False
    parts = split_params(s)
    var = False
    if parts and parts[-1] == '...':
        var = True
        parts = parts[:-1]
    out = []
    for p in parts:
        k, w = classify(p)
        if k is None:
            return None, None
        out.append((k, w))
    return out, var


def ret_words(ret):
    return ' '.join(w for w in ret.replace('*', ' * ').split()
                    if w not in ('static', 'inline', 'extern', '"C"', 'const', '__inline', 'FE9_PROTO'))


# ---------------------------------------------------------------------------------------------
# declarations and definitions

_DEF_RE = re.compile(
    r'(?m)(?:^|(?<=[;{}]))[ \t]*(?P<pre>(?:(?:static|inline|__inline|extern(?:[ \t]+"C")?)[ \t]+)*)'
    r'(?P<ret>[A-Za-z_][\w \t\*&<>:,]*?)\b(?P<sym>' + ANY_RE + r')[ \t]*'
    r'\((?P<args>[^;{}]*?)\)[ \t\n]*\{')
_DECL_RE = re.compile(
    r'(?m)(?:^|(?<=[;{}]))(?P<indent>[ \t]*)(?P<pre>(?:extern(?:[ \t]+"C")?[ \t]+)?)'
    r'(?P<ret>[A-Za-z_][\w \t\*&<>:]*?)\b(?P<sym>' + ANY_RE + r'(?:__h\d+)?)[ \t]*'
    r'\((?P<args>[^;{}()]*(?:\([^;{}()]*\)[^;{}()]*)*?)\)[ \t]*'
    r'(?:__asm__[ \t]*\([^;{}()]*(?:\([^;{}()]*\)[^;{}()]*)*\)[ \t]*)?;')
# host_tu.py renames a second, different declaration in one file: fn_X__h1(...) __asm__("fn_X").
# It calls the same definition, so it is compared like fn_X; its macro has the renamed name.
_ALIAS_RE = re.compile(r'__h\d+$')


def base_sym(sym):
    return _ALIAS_RE.sub('', sym)


# definitions of host shims: fe9_<SDK name> (gen_data.py forwards an unresolved game call of
# <name> to fe9_<name>)
_SHIM_DEF_RE = re.compile(
    r'(?m)(?:^|(?<=[;{}]))[ \t]*(?P<pre>(?:(?:static|inline|__inline|extern(?:[ \t]+"C")?)[ \t]+)*)'
    r'(?P<ret>[A-Za-z_][\w \t\*&<>:,]*?)\bfe9_(?P<sym>' + HOST_RE + r')[ \t]*'
    r'\((?P<args>[^;{}]*?)\)[ \t\n]*\{')
_ANY_DECL_HINT = re.compile(r'\b' + ANY_RE + r'[ \t]*\(')
_BAD_RET = {'return', 'if', 'else', 'while', 'for', 'switch', 'case', 'goto', 'sizeof', 'typedef', 'do',
            'new', 'delete', 'throw', 'using', 'operator', 'define', 'undef'}


def valid_ret(ret):
    r = ret.strip()
    if not r or any(ch in r for ch in '=()?;{},:') or r.count('<') != r.count('>'):
        return False
    toks = re.findall(r'[A-Za-z_]\w*', r)
    return bool(toks) and not any(t in _BAD_RET for t in toks)


def brace_kinds(clean):
    """list of (open_pos, close_pos, kind) of every brace pair; kind 'ns' (extern "C" / namespace),
    'cls' (struct/class/union/enum body), 'fn' (function body, block) or 'init'"""
    pairs = []
    stack = []
    last_stmt = 0
    for i, ch in enumerate(clean):
        if ch == '{':
            head = clean[last_stmt:i]
            h = ' '.join(head.split())
            inside_fn = any(k == 'fn' for _, k in stack)
            if re.search(r'(?:^|\s)extern\s+"C"$', h) or re.search(r'\bnamespace\b[\w\s:]*$', h):
                kind = 'ns'
            elif re.search(r'\b(?:struct|class|union|enum)\b[^()=]*$', h):
                kind = 'cls'
            elif re.search(r'=\s*$', h) or (h.endswith(',') and stack and stack[-1][1] == 'init') or \
                    (stack and stack[-1][1] == 'init'):
                kind = 'init'
            elif inside_fn or re.search(r'\)\s*(?:const\s*)?(?:noexcept\s*)?(?:override\s*)?$', h) or \
                    re.search(r'\b(?:else|do|try)$', h) or h.endswith(']') or h.endswith('->'):
                kind = 'fn'
            else:
                kind = 'fn' if stack and stack[-1][1] == 'fn' else 'other'
            stack.append((i, kind))
            last_stmt = i + 1
        elif ch == '}':
            if stack:
                o, k = stack.pop()
                pairs.append((o, i, k))
            last_stmt = i + 1
        elif ch == ';':
            last_stmt = i + 1
        elif ch == '\n':
            # preprocessor lines end a statement head
            pass
    return pairs


def scope_at(pairs_sorted, pos):
    """innermost brace kind around pos ('file' outside every brace)"""
    best = None
    for o, c, k in pairs_sorted:
        if o < pos < c and (best is None or o > best[0]):
            best = (o, k)
    return best[1] if best else 'file'


class Text:
    """a file as the compiler sees it on Windows: comments stripped, inactive lines blanked"""

    def __init__(self, text):
        self.text = text
        c = strip_comments(text)
        self.act = active_lines(c)
        self.clean = mask(c, self.act)
        self._pairs = None

    def pairs(self):
        if self._pairs is None:
            self._pairs = sorted(brace_kinds(self.clean))
        return self._pairs

    def scope(self, pos):
        # fast path: binary search would need an interval tree; files are small enough
        return scope_at(self.pairs(), pos)


def macro_bodies(text):
    """the bodies of the file's #define directives (continuations joined), comments stripped"""
    c = strip_comments(text).replace('\\\n', ' ')
    return '\n'.join(m.group(1) for m in re.finditer(r'(?m)^[ \t]*#[ \t]*define[ \t]+\w+(?:\([^)]*\))?(.*)$', c))


def definitions(t, with_static=False):
    """{sym: (ret, args)} of the active definitions in a Text (static ones only with_static)"""
    out = {}
    for m in _DEF_RE.finditer(t.clean):
        if not valid_ret(m.group('ret')):
            continue
        if not with_static and ('static' in m.group('pre').split() or 'static' in m.group('ret').split()):
            continue
        out.setdefault(m.group('sym'), (m.group('ret').strip(), m.group('args')))
    return out


def declarations(t):
    """active declarations: list of (match, scope)"""
    out = []
    for m in _DECL_RE.finditer(t.clean):
        if not valid_ret(m.group('ret')):
            continue
        out.append(m)
    return out


# ---------------------------------------------------------------------------------------------
# definition selection (host_link.py's rank table)

def src_rel(path):
    """source path (src/...) of a compiled file path"""
    p = path.replace('\\', '/')
    i = max(p.rfind('/src/game/'), p.rfind('/src/fepor/'))
    if i < 0:
        return None
    rel = p[i + 1:]
    return rel[:-4] if rel.endswith('.c.cpp') else rel


class Ranker:
    def __init__(self):
        self.tsv_file, self.own_unit = {}, {}
        try:
            sys.path.insert(0, HERE)
            import gen_data
            syms = gen_data.load_symbols()
            units = gen_data.UnitMap()
            for fn in gen_data.game_functions(syms, units):
                u = units.unit_of(syms[fn][1])
                if u:
                    for ext in ('', '.c', '.cpp', '.cp'):
                        if os.path.isfile(os.path.join(ROOT, 'src', u + ext)):
                            self.own_unit[fn] = 'src/' + u + ext
                            break
        except Exception as e:   # selection falls back to the path rules
            print('win64_abi: no split units (%s)' % e)
        for base in (ROOT, MAIN):
            p = os.path.join(base, 'build', 'c_coverage.json')
            if os.path.exists(p):
                try:
                    self.tsv_file = json.load(open(p)).get('files', {})
                except ValueError:
                    pass
                break

    def rank(self, rel, sym):
        if rel is None:
            return (0, 0, '')
        if rel == self.tsv_file.get(sym):
            r = 1
        elif rel == self.own_unit.get(sym):
            r = 2
        elif '/wip/' in rel:
            r = 4
        else:
            r = 3
        base = os.path.basename(rel)
        m = re.search(r'([0-9A-F]{8})$', sym)
        named = 0 if (base.startswith(sym + '.') or (m and base.startswith('text_' + m.group(1) + '.'))) else 1
        return (r, named, rel)


def host_files():
    d = os.path.join(ROOT, 'port', 'dol-extra')
    return sorted(os.path.join(d, f) for f in os.listdir(d) if f.endswith(('.c', '.cpp'))) if os.path.isdir(d) else []


def collect_definitions(entries, texts):
    """{sym: (rel, ret, params, variadic)} of the definition the link selects"""
    hp = host_prototypes()   # also loads the host typedef widths the classification uses
    rk = Ranker()
    cands = {}
    for path in host_files():
        t = Text(open(path, encoding='utf-8', errors='replace').read())
        for sym, (ret, args) in definitions(t).items():
            cands.setdefault(sym, []).append((rk.rank(None, sym), None, ret, args))
    for rel, path, _opts in entries:
        for sym, (ret, args) in definitions(texts[path]).items():
            cands.setdefault(sym, []).append((rk.rank(rel, sym), rel, ret, args))
    canon = {}
    for sym, lst in cands.items():
        r, rel, ret, args = min(lst, key=lambda x: x[0])
        params, var = param_list(args)
        canon[sym] = (rel, ret, params, var)
    # SDK names no host or game file defines under their own name: gen_data.py's forwards
    # (fe9_<name> shims, PS* -> C_*) and Aurora's own functions
    for sym, (src, ret, args) in hp.items():
        if sym not in canon:
            params, var = param_list(args)
            canon[sym] = (src, ret, params, var)
    return canon


def aurora_dir():
    """Aurora checkout: $FE9_AURORA_DIR, the FE9_AURORA_DIR of a configured build, the RD deps"""
    cands = [os.environ.get('FE9_AURORA_DIR', '')]
    for b in ('port-host', 'port-gfx'):
        cc = os.path.join(ROOT, 'build', b, 'CMakeCache.txt')
        if os.path.exists(cc):
            m = re.search(r'^FE9_AURORA_DIR:\w+=(.*)$', open(cc, errors='replace').read(), re.M)
            if m:
                cands.append(m.group(1).strip())
    cands.append(os.path.join(os.path.expanduser('~'), 'Documents', 'Coding', 'RD decomp', 'deps', 'aurora'))
    for c in cands:
        if c and os.path.isdir(os.path.join(c, 'include', 'dolphin')):
            return c
    return None


_HOST_PROTOS = None


def host_prototypes():
    """{SDK name: (source, ret, args)} of the host functions a game call of that name ends in:
    port/dol-extra fe9_<name> (gen_data.py forward), Aurora's declaration of <name> (not renamed by
    port/aurora/aurora_rename.h), for PS* names the C_* version; port/include declarations."""
    global _HOST_PROTOS
    if _HOST_PROTOS is not None:
        return _HOST_PROTOS
    out = {}
    shims = {}
    for path in host_files():
        c = Text(open(path, encoding='utf-8', errors='replace').read()).clean
        for m in _SHIM_DEF_RE.finditer(c):
            if valid_ret(m.group('ret')) and 'static' not in m.group('pre').split():
                shims.setdefault(m.group('sym'), ('dol-extra:fe9_' + m.group('sym'), m.group('ret').strip(), m.group('args')))
    renamed = set()
    rn = os.path.join(ROOT, 'port', 'aurora', 'aurora_rename.h')
    if os.path.exists(rn):
        renamed = set(re.findall(r'(?m)^#define\s+(\w+)\s+aurora_\1\b', open(rn).read()))
    decls = {}
    hdrs = []
    ad = aurora_dir()
    if not ad and sys.platform == 'win32':
        # without its prototypes the calls of Aurora's functions stay wrong (GXProject crashes)
        sys.exit('win64_abi: no Aurora checkout (set FE9_AURORA_DIR; tools/windows/build.ps1 does)')
    if ad:
        for dp, _dn, fns in os.walk(os.path.join(ad, 'include', 'dolphin')):
            hdrs += [os.path.join(dp, f) for f in sorted(fns) if f.endswith('.h')]
    pi = os.path.join(ROOT, 'port', 'include')
    for dp, _dn, fns in os.walk(pi):
        hdrs += [os.path.join(dp, f) for f in sorted(fns) if f.endswith('.h')]
    load_host_types(hdrs)
    for hp in hdrs:
        t = Text(open(hp, encoding='utf-8', errors='replace').read())
        src = ('aurora:' if ad and hp.startswith(ad) else 'port/include:') + os.path.basename(hp)
        for m in declarations(t):
            sym = m.group('sym')
            if not sym.startswith('fn_'):
                decls.setdefault(sym, (src, m.group('ret').strip(), m.group('args')))
    names = set(shims) | set(decls)
    for sym in names:
        if sym in shims:
            out[sym] = shims[sym]
        elif sym in decls and sym not in renamed:
            out[sym] = decls[sym]
    for sym in list(decls) + list(shims):
        if sym.startswith('C_'):
            ps = 'PS' + sym[2:]
            if ps not in shims and (ps not in decls or ps in renamed):
                out[ps] = out.get(sym) or decls.get(sym)
    _HOST_PROTOS = {k: v for k, v in out.items() if v}
    return _HOST_PROTOS


# ---------------------------------------------------------------------------------------------
# the comparison

def plan_for(ret, args, canon):
    """-> (case, detail): case 'a' (order), 'b' (narrow argument), 'c' (narrow return only),
    '' (compatible) or 'skip:<why>'"""
    rel, cret, cparams, cvar = canon
    narrow = narrow_ret(cret)
    dnarrow = narrow_ret(ret)
    # an int-declared call of a narrow result, or a 2-byte declaration of a 1-byte result: the
    # bits above the result are undefined on Win64
    cast = narrow if (narrow and (ret_words(ret) in _WIDE_RET or
                                  (dnarrow and 'short' in dnarrow and 'char' in narrow))) else ''
    params, var = param_list(args)
    if params is None:
        return ('c' if cast else 'skip:parameter type'), {'cast': cast}
    if cparams is None:
        return ('c' if cast else 'skip:definition parameter type'), {'cast': cast}
    d = {'cast': cast, 'params': params, 'cparams': cparams, 'var': var, 'cvar': cvar, 'byref': '&' in args}
    dk = ''.join(k for k, _ in params)
    ck = ''.join(k for k, _ in cparams)
    if dk != ck:
        nf = lambda x: x.count('F') + x.count('D')
        if dk.count('I') != ck.count('I') or nf(dk) != nf(ck):
            n = min(len(dk), len(ck))
            if dk[:n] == ck[:n]:
                # another argument count, same order as far as both go: the slots agree
                return ('c' if cast else ''), d
        return 'a', d
    widen = [i for i, ((k, w), (_ck, cw)) in enumerate(zip(params, cparams))
             if k == 'I' and w < cw and (w < 4 or i >= 4)]
    if widen:
        d['widen'] = widen
        return 'b', d
    return ('c' if cast else ''), d


def call_macro(sym, d, case):
    """the function-like macro for one plan (helpers: RT_HEADER)"""
    cast = d.get('cast', '')
    if case == 'c':
        return '#define %s(...) ((FE9_W64_RET(%s))(%s)(%s)(__VA_ARGS__))' % (sym, sym, cast, sym)
    params, cparams = d['params'], d['cparams']
    # each slot of the definition takes the next declared argument of its kind (-1: none, 0)
    ints = [i for i, (k, _) in enumerate(params) if k == 'I']
    flts = [i for i, (k, _) in enumerate(params) if k in 'FD']
    ii = fi = 0
    slots, pmap = [], []
    for ck, _cw in cparams:
        if ck == 'I':
            slots.append('fe9_w64_word')
            pmap.append(ints[ii] if ii < len(ints) else -1)
            ii += 1
        else:
            slots.append('double' if ck == 'D' else 'float')
            pmap.append(flts[fi] if fi < len(flts) else -1)
            fi += 1
    r2 = cast or 'FE9_W64_RET(%s)' % sym
    # by value unless the declaration has a reference parameter (bit-field arguments)
    entry = 'call' if d.get('byref') else 'callv'
    return ('#define %s(...) (fe9_w64_c<FE9_W64_RET(%s), FE9_W64_ARGS(%s), %s, %d, fe9_w64_list<%s>%s>'
            '::%s(&%s, ##__VA_ARGS__))' % (
                sym, sym, sym, r2, 1 if d['cvar'] else 0, ', '.join(slots),
                ''.join(', %d' % x for x in pmap), entry, sym))


# ---------------------------------------------------------------------------------------------
# rewriting

def line_map(text):
    """per physical line (0-based): (presumed file or None, presumed line) after #line directives"""
    out = []
    f, ln = None, 1
    for line in text.split('\n'):
        out.append((f, ln))
        m = re.match(r'\s*#\s*(?:line\s+)?(\d+)(?:\s+"([^"]*)")?\s*$', line)
        if m:
            ln = int(m.group(1))
            if m.group(2) is not None:
                f = m.group(2)
        else:
            ln += 1
    return out


def rewrite(text, t, path, plans, own_defs, report, relname):
    """insert the macros around every declaration of a planned symbol; -> (new text, n)"""
    decls = [m for m in declarations(t) if m.group('sym') in plans and m.group('sym') not in own_defs]
    if not decls:
        return text, 0
    lm = line_map(text)
    pairs = t.pairs()
    edits = []
    for m in decls:
        sym = m.group('sym')
        if scope_at(pairs, m.start()) == 'cls':
            report.append((relname, lm[t.clean.count('\n', 0, m.start())][1], sym, 'skip', 'member declaration', ''))
            continue
        case, macro = plans[sym]
        start = m.start() + len(m.group('indent'))
        end_line = text.count('\n', 0, m.end())
        f, ln = lm[end_line]
        nf = f if f is not None else path.replace('\\', '/')
        edits.append((start, m.end(), sym, macro, ln + 1, nf, end_line))
        report.append((relname, lm[text.count('\n', 0, m.start())][1], sym, case, ' '.join(m.group(0).split()), macro))
    if not edits:
        return text, 0
    out, pos = [], 0
    for s, e, sym, macro, nl, nf, _ in edits:
        if s < pos:
            continue
        # the declaration starts its line (after the indent): #undef on its own line in front,
        # the macro after it; the rest of its last line follows on a line numbered as that line
        out.append(text[pos:s])
        out.append('\n#undef %s\n#line %d "%s"\n' % (sym, nl - 1 - text[s:e].count('\n'), nf))
        out.append(text[s:e])
        out.append('\n%s\n#line %d "%s"\n' % (macro, nl - 1, nf))
        pos = e
    out.append(text[pos:])
    return ''.join(out), len(edits)


RT_HEADER = r'''/* GENERATED by tools/port/win64_abi.py: helpers of the Win64 ABI macros (docs/port/WIN64_ABI.md).
   Only <type_traits> (mwcc_compat.h has it already): the game declares its own
   memcpy/strlen, and <stddef.h> would define NULL before the game does. */
#ifndef FE9_WIN64_ABI_H
#define FE9_WIN64_ABI_H
#ifdef __cplusplus
#include <type_traits>
typedef decltype(sizeof(0)) fe9_w64_size;
typedef unsigned long long fe9_w64_word;   /* an integer slot (8 bytes; fe9_w64_word on Win64) */
template <class... T> struct fe9_w64_list {};
template <fe9_w64_size... I> struct fe9_w64_iseq {};
template <fe9_w64_size N, fe9_w64_size... I> struct fe9_w64_mkseq : fe9_w64_mkseq<N - 1, N - 1, I...> {};
template <fe9_w64_size... I> struct fe9_w64_mkseq<0, I...> { typedef fe9_w64_iseq<I...> type; };
/* return and parameter types of a declaration (decltype of the function) */
template <class F> struct fe9_w64_sig;
template <class R, class... A> struct fe9_w64_sig<R(A...)> { typedef R ret; typedef fe9_w64_list<A...> args; };
template <class R, class... A> struct fe9_w64_sig<R(A..., ...)> { typedef R ret; typedef fe9_w64_list<A...> args; };
#define FE9_W64_RET(f) fe9_w64_sig<decltype(f)>::ret
#define FE9_W64_ARGS(f) fe9_w64_sig<decltype(f)>::args
/* the I-th type of a list (int for I < 0) */
template <int I, class... T> struct fe9_w64_at { typedef int type; };
template <class T0, class... T> struct fe9_w64_at<0, T0, T...> { typedef T0 type; };
template <int I, class T0, class... T> struct fe9_w64_at<I, T0, T...> {
    typedef typename std::conditional<(I > 0), typename fe9_w64_at<(I > 0 ? I - 1 : -1), T...>::type, int>::type type;
};
/* the I-th argument of a pack */
template <fe9_w64_size I, class X0, class... X> static inline decltype(auto) fe9_w64_nth(X0&& x0, X&&... x) {
    if constexpr (I == 0) return static_cast<X0&&>(x0);
    else return fe9_w64_nth<I - 1>(static_cast<X&&>(x)...);
}
/* a missing argument (host_tu's `s32 = 0` defaults) */
template <class T> static inline T fe9_w64_zero() {
    if constexpr (std::is_default_constructible<T>::value) return T();
    else return T(0);
}
/* declared argument P converted to its declared type, as the call did it (0 for P < 0, the
   zero value when the call left it to its default) */
template <int P, class... A> struct fe9_w64_arg {
    typedef typename fe9_w64_at<P, A...>::type T;
    template <class... X> static inline T get(X&&... x) {
        if constexpr (P < 0) return 0;
        else if constexpr ((fe9_w64_size)P < sizeof...(X)) {
            typedef typename std::remove_cv<typename std::remove_reference<
                typename fe9_w64_at<P, X...>::type>::type>::type XP;
            /* a literal 0 for a pointer arrives here as an int */
            if constexpr (std::is_pointer<T>::value && std::is_integral<XP>::value)
                return (T)(fe9_w64_word)fe9_w64_nth<(fe9_w64_size)P>(static_cast<X&&>(x)...);
            else
                return fe9_w64_nth<(fe9_w64_size)P>(static_cast<X&&>(x)...);
        }
        else return fe9_w64_zero<T>();
    }
};
/* the Win64 slot of a value of the declared type T. Integer slots get all 64 bits written:
   integers of 4 bytes zero-extended (a GameCube address in an int must not become
   0xFFFFFFFF8xxxxxxx), narrower ones extended as their type says, pointers as they are, structs
   of 1/2/4/8 bytes in the register, other structs and references by address (the temporary
   lives until the end of the call) */
template <class S, class T> static inline S fe9_w64_slot(const typename std::remove_reference<T>::type& v) {
    typedef typename std::remove_cv<typename std::remove_reference<T>::type>::type U;
    if constexpr (std::is_floating_point<S>::value) {
        return (S)v;
    } else {
        static_assert(!std::is_floating_point<U>::value, "win64_abi: float argument in an integer slot");
        if constexpr (std::is_reference<T>::value) {
            return (fe9_w64_word)&v;
        } else if constexpr (std::is_same<U, decltype(nullptr)>::value) {
            return 0;
        } else if constexpr (std::is_integral<U>::value || std::is_enum<U>::value) {
            if constexpr (sizeof(U) == 4) return (fe9_w64_word)(unsigned int)v;
            else return (fe9_w64_word)(long long)v;
        } else if constexpr (sizeof(U) == 1 || sizeof(U) == 2 || sizeof(U) == 4 || sizeof(U) == 8) {
            fe9_w64_word r = 0;
            __builtin_memcpy(&r, &v, sizeof(U));
            return r;
        } else {
            return (fe9_w64_word)&v;
        }
    }
}
/* a call of a function declared R(A...) whose definition takes the slots S... (R2: its return,
   V: it is variadic); P...: for each slot the declared argument (-1: none). Arguments past the
   declared ones (a variadic declaration) follow the slots as they are. */
template <class R, class AL, class R2, int V, class SL, int... P> struct fe9_w64_c;
template <class R, class... A, class R2, int V, class... S, int... P>
struct fe9_w64_c<R, fe9_w64_list<A...>, R2, V, fe9_w64_list<S...>, P...> {
    template <class F, class... X> static inline R call(F fn, X&&... x) {
        constexpr fe9_w64_size N = sizeof...(A), M = sizeof...(X);
        return call2(fn, typename fe9_w64_mkseq<(M > N ? M - N : 0)>::type(), static_cast<X&&>(x)...);
    }
    /* arguments by value: a bit-field cannot bind to a reference (declarations without reference
       parameters use this one) */
    template <class F, class... X> static inline R callv(F fn, X... x) {
        constexpr fe9_w64_size N = sizeof...(A), M = sizeof...(X);
        return call2(fn, typename fe9_w64_mkseq<(M > N ? M - N : 0)>::type(), x...);
    }
    template <class F, fe9_w64_size... E, class... X> static inline R call2(F fn, fe9_w64_iseq<E...>, X&&... x) {
        typedef typename std::conditional<(V != 0 || sizeof...(E) > 0), R2 (*)(S..., ...), R2 (*)(S...)>::type FP;
        FP f = reinterpret_cast<FP>(fn);
        if constexpr (std::is_void<R>::value)
            f(fe9_w64_slot<S, typename fe9_w64_arg<P, A...>::T>(fe9_w64_arg<P, A...>::get(static_cast<X&&>(x)...))...,
              fe9_w64_nth<sizeof...(A) + E>(static_cast<X&&>(x)...)...);
        else
            return (R)f(fe9_w64_slot<S, typename fe9_w64_arg<P, A...>::T>(fe9_w64_arg<P, A...>::get(static_cast<X&&>(x)...))...,
                        fe9_w64_nth<sizeof...(A) + E>(static_cast<X&&>(x)...)...);
    }
};
#endif
#endif
'''

def apply_win64_abi(root, entries, out_dir, write=True):
    """entries: [(rel, compiled path, [options])] of the selected files.
    -> (path_map {compiled path: copy}, opts {compiled path: its new option list},
        include dirs of the header copies, stats)"""
    abi = os.path.join(out_dir, 'win64_abi')
    texts = {}
    for rel, path, _o in entries:
        texts[path] = Text(open(path, encoding='utf-8', errors='replace').read())
    canon = collect_definitions(entries, texts)
    report = []
    stats = {'a': 0, 'b': 0, 'c': 0, 'skip': 0, 'files': 0, 'hdrs': 0, 'fns': {'a': set(), 'b': set(), 'c': set()}}

    def plans_of(t, own_defs, where):
        """{sym: (case, macro)} for the declarations of one file. A function whose declarations
        disagree, or that a macro of the file declares (the macro body would expand ours), is
        left alone."""
        found, bad = {}, {}
        for m in declarations(t):
            sym = m.group('sym')
            if sym in own_defs or base_sym(sym) not in canon:
                continue
            case, d = plan_for(m.group('ret'), m.group('args'), canon[base_sym(sym)])
            line = t.clean.count('\n', 0, m.start()) + 1
            if case.startswith('skip:'):
                bad.setdefault(sym, (line, case[5:], ' '.join(m.group(0).split())))
                continue
            p = (case, call_macro(sym, d, case) if case else '')
            if sym in found and found[sym] != p:
                bad.setdefault(sym, (line, 'declarations differ', ' '.join(m.group(0).split())))
            found.setdefault(sym, p)
        planned = [s for s, p in found.items() if p[0] and s not in bad]
        if planned:
            bodies = macro_bodies(t.text)
            for sym in planned:
                if re.search(r'[\w\*][ \t]*\b' + sym + r'[ \t]*\(', bodies):
                    bad[sym] = (0, 'declared inside a macro', '')
                elif re.search(r'(?m)^[ \t]*#[ \t]*define[ \t]+' + sym + r'\b', t.text):
                    bad[sym] = (0, 'a macro of the file has this name', '')
        for sym, (line, why, txt) in sorted(bad.items()):
            if sym in found and found[sym][0] or why != 'declarations differ':
                report.append((where, line, sym, 'skip', why, txt))
        return {s: p for s, p in found.items() if p[0] and s not in bad}

    # 1. headers on the include paths of the selected files (with their subdirectories)
    hdr_roots = []
    for _rel, _p, opts in entries:
        for o in opts:
            if o.startswith('-I'):
                d = os.path.normpath(o[2:])
                if d not in hdr_roots and os.path.isdir(d):
                    hdr_roots.append(d)
    hdr_files = []
    seen = set()
    for d in hdr_roots:
        for dp, _dn, fns in os.walk(d):
            for fn in sorted(fns):
                hp = os.path.normpath(os.path.join(dp, fn))
                if fn.endswith(('.h', '.hpp')) and hp not in seen:
                    seen.add(hp)
                    hdr_files.append(hp)
    hdr_plans = {}      # header path -> new text
    hdr_syms = set()
    for hp in hdr_files:
        text = open(hp, encoding='utf-8', errors='replace').read()
        if not _ANY_DECL_HINT.search(text):
            continue
        t = Text(text)
        pl = plans_of(t, set(definitions(t, with_static=True)), hp)
        if not pl:
            continue
        # the macro stays out of a file that defines the function (FE9_W64_DEF_<sym>)
        pl = {s: (c, '#ifndef FE9_W64_DEF_%s\n%s\n#endif' % (s, mac)) for s, (c, mac) in pl.items()}
        new, n = rewrite(text, t, hp, pl, set(), report, os.path.relpath(hp, root))
        if n:
            hdr_plans[hp] = '#line 1 "%s"\n%s' % (hp.replace('\\', '/'), new)
            hdr_syms |= set(pl)
            for s, (c, _m) in pl.items():
                stats['fns'][c].add(s)

    def mirror(path):
        """the copy of a header path: <abi>/hdr/<path relative to the checkout>"""
        rd = os.path.relpath(path, root)
        if rd.startswith('..'):
            rd = os.path.join('_ext', hashlib.sha1(os.path.dirname(path).encode()).hexdigest()[:10], os.path.basename(path))
        return os.path.join(abi, 'hdr', rd)
    copy_dirs = {}   # original dir -> copy dir (every header of a directory with a rewritten one)
    for hp in hdr_plans:
        copy_dirs[os.path.dirname(hp)] = os.path.dirname(mirror(hp))
    # include roots with copies below them -> the root's mirror, searched just before the root
    overlay = {}
    for r in hdr_roots:
        if any(d == r or d.startswith(r + os.sep) for d in copy_dirs):
            overlay[r] = mirror(os.path.join(r, 'x')).rsplit(os.sep, 1)[0]

    def put(dst, content):
        if not write:
            return
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        old = None
        if os.path.exists(dst):
            old = open(dst, encoding='utf-8', errors='replace').read()
        if old != content:
            with open(dst, 'w', encoding='utf-8', newline='\n') as f:
                f.write(content)

    rt = os.path.join(abi, 'fe9_win64_abi.h')
    # extern "C++": a header copy may be included inside the game's extern "C" { } blocks
    rt_inc = 'extern "C++" {\n#include "%s"\n}\n' % rt.replace('\\', '/')
    put(rt, RT_HEADER)
    for d, cd in copy_dirs.items():
        for fn in sorted(os.listdir(d)):
            if not fn.endswith(('.h', '.hpp')) or not os.path.isfile(os.path.join(d, fn)):
                continue
            hp = os.path.join(d, fn)
            if hp in hdr_plans:
                content = rt_inc + hdr_plans[hp]
                stats['hdrs'] += 1
            else:
                content = '#line 1 "%s"\n' % hp.replace('\\', '/') + open(hp, encoding='utf-8', errors='replace').read()
            put(os.path.join(cd, fn), content)

    # 2. the selected files
    path_map, extra = {}, {}
    for rel, path, opts in entries:
        t = texts[path]
        text = t.text
        own = set(definitions(t, with_static=True))
        need_def = sorted(own & hdr_syms)
        new, n = text, 0
        if _ANY_DECL_HINT.search(text):
            pl = plans_of(t, own, rel or path)
            if pl:
                new, n = rewrite(text, t, path, pl, own, report, rel or path)
                for s, (c, _m) in pl.items():
                    stats['fns'][c].add(base_sym(s))
        # options: each include root with header copies gets its mirror right in front of it
        nopts = []
        for o in opts:
            if o.startswith('-I') and os.path.normpath(o[2:]) in overlay:
                nopts.append('-I' + overlay[os.path.normpath(o[2:])].replace('\\', '/'))
            nopts.append(o)
        if nopts != opts:
            extra[path] = nopts
        if not n and not need_def:
            continue
        ext = '.cpp' if path.endswith(('.cpp', '.cc', '.cp')) else os.path.splitext(path)[1]
        base = (rel or os.path.basename(path))
        dst = os.path.join(abi, base if base.endswith(ext) else base + ext)
        head = ''.join('#define FE9_W64_DEF_%s 1\n' % s for s in need_def)
        lead = '#line 1 "%s"\n' % path.replace('\\', '/') if not text.startswith('#line') else ''
        put(dst, rt_inc + head + lead + new)
        path_map[path] = dst.replace('\\', '/')
        # the file's own directory: what its quoted #includes found next to it
        extra[path] = nopts + ['-I' + os.path.dirname(path).replace('\\', '/')]
        if n:
            stats['files'] += 1
    for r in report:
        if r[3] in ('a', 'b', 'c'):
            stats[r[3]] += 1
        elif r[3] == 'skip':
            stats['skip'] += 1
    if write:
        os.makedirs(abi, exist_ok=True)
        with open(os.path.join(abi, 'report.tsv'), 'w', encoding='utf-8', newline='\n') as f:
            f.write('# file\tline\tfunction\tcase\tdeclaration / reason\tmacro\n')
            for r in report:
                f.write('\t'.join(str(x).replace('\n', ' ') for x in r) + '\n')
    inc_dirs = [v.replace('\\', '/') for v in overlay.values()]
    return path_map, extra, inc_dirs, stats


_NARROW_P = re.compile(r'\b(?:u8|s8|u16|s16|char|short|bool|BOOL8|uint8_t|int8_t|uint16_t|int16_t)\b(?!\s*\*)')
_FPTR_DECL = re.compile(r'(?P<ret>[A-Za-z_][\w \t\*<>]*?)\(\s*\*\s*(?P<name>[A-Za-z_]\w*)?\s*(?:\[[^\]]*\])?\s*\)\s*\((?P<args>[^()]*)\)')
_VDISP = re.compile(r'(?P<ret>[A-Za-z_][\w \t\*<>]*?)\b(?P<name>\w+)\s*\((?P<args>[^()]*)\)\s*(?:const\s*)?\{\s*return\s+fe9_vcall(?:_vt)?\s*<')


def _risky(ret, args):
    """(narrow argument, narrow result, int and float arguments mixed) of a pointer / slot type"""
    ps = [p.strip() for p in split_params(args) if p.strip() not in ('', 'void', '...')]
    narrow = any(_NARROW_P.search(p) and '*' not in p and '&' not in p for p in ps)
    kinds = [classify(p)[0] for p in ps]
    mixed = 'I' in kinds and ('F' in kinds or 'D' in kinds)
    rn = bool(_NARROW_RET.get(ret_words(ret)))
    return narrow, rn, mixed


def audit(entries, canon):
    """estimates of the call sites the macros do not reach (docs/port/WIN64_ABI.md); prints them.
    A narrow result type of a pointer is safe (the caller reads only those bits); the risk is a
    narrow argument (the callee may take an int), ints and floats in one list (the order may
    differ from the callee's), and a function with a narrow result called through an int type."""
    c = dict.fromkeys(('fp_types', 'fp_types_narrow', 'fp_types_mixed', 'fp_calls_risky', 'cast_calls',
                       'cast_calls_risky', 'data_calls', 'data_calls_risky', 'vdisp', 'vdisp_narrow',
                       'vdisp_mixed', 'vdisp_stack', 'vsites', 'vsites_risky', 'ptmf', 'paren', 'parg_decls',
                       'addr_narrow'), 0)
    vd_seen, narrow_addr = set(), set()
    for _rel, path, _o in entries:
        t = Text(open(path, encoding='utf-8', errors='replace').read())
        cl = t.clean
        risky_names, spans = set(), []
        # function pointer types: typedefs, fields, parameters, locals
        for m in _FPTR_DECL.finditer(cl):
            spans.append((m.start(), m.end()))
            if not valid_ret(m.group('ret')) or not m.group('name'):
                continue
            n, _rn, mx = _risky(m.group('ret'), m.group('args'))
            c['fp_types'] += 1
            c['fp_types_narrow'] += n
            c['fp_types_mixed'] += mx
            if n or mx:
                risky_names.add(m.group('name'))
        # calls through such names: (*name)(..), ->name(..), .name(..), name(..)
        if risky_names:
            import bisect
            starts = [x[0] for x in spans]
            for m in re.finditer(r'(?:\(\s*\*\s*(\w+)\s*\)|\b(\w+))\s*\(', cl):
                k = bisect.bisect_right(starts, m.start()) - 1
                if k >= 0 and spans[k][0] <= m.start() < spans[k][1]:
                    continue   # the declaration itself
                c['fp_calls_risky'] += (m.group(1) or m.group(2)) in risky_names
        # calls through a cast: ((R (*)(P))x)(..); function words of game data (fe9_p32 / fe9_ld32 / fe9_vslot)
        for m in re.finditer(r'\(\s*\(\s*(?P<ret>[\w \t\*<>]+?)\s*\(\s*\*\s*\)\s*\((?P<args>[^()]*)\)\s*\)\s*'
                             r'(?P<x>fe9_(?:p32|ld32|vslot|i2p)\b)?', cl):
            n, _rn, mx = _risky(m.group('ret'), m.group('args'))
            k = 'data_calls' if m.group('x') else 'cast_calls'
            c[k] += 1
            c[k + '_risky'] += bool(n or mx)
        # virtual calls: the dispatchers (vconv) and their uses
        vnames = {}
        for m in _VDISP.finditer(cl):
            n, _rn, mx = _risky(m.group('ret'), m.group('args'))
            nargs = len([p for p in split_params(m.group('args')) if p.strip() not in ('', 'void')])
            key = ' '.join(m.group(0).split())
            if key not in vd_seen:
                vd_seen.add(key)
                c['vdisp'] += 1
                c['vdisp_narrow'] += n
                c['vdisp_mixed'] += mx
                c['vdisp_stack'] += nargs >= 4
            vnames[m.group('name')] = vnames.get(m.group('name'), False) or bool(n or mx or nargs >= 4)
        for m in re.finditer(r'(?:->|\.)\s*(\w+)\s*\(', cl):
            if m.group(1) in vnames:
                c['vsites'] += 1
                c['vsites_risky'] += vnames[m.group(1)]
        c['ptmf'] += len(re.findall(r'\bfe9_ptmf_call\s*<', cl))
        c['paren'] += len(re.findall(r'\(\s*' + SYM_RE + r'\s*\)\s*\(', cl))
        c['parg_decls'] += len([m for m in declarations(t) if 'fe9_parg' in m.group('args')])
        # functions with a narrow result whose address is taken (callback tables, script handlers)
        for m in re.finditer(r'(?<!\w)(' + SYM_RE + r')\b(?!\s*\()', cl):
            cn = canon.get(m.group(1))
            if cn and _NARROW_RET.get(ret_words(cn[1])):
                c['addr_narrow'] += 1
                narrow_addr.add(m.group(1))
    print('function pointer types (typedefs, fields, parameters): %(fp_types)d; with a narrow argument '
          '%(fp_types_narrow)d, int and float mixed %(fp_types_mixed)d; calls through those: %(fp_calls_risky)d' % c)
    print('calls through a cast pointer type: %(cast_calls)d, narrow argument or mixed: %(cast_calls_risky)d' % c)
    print('calls through a function word of game data (fe9_p32/fe9_ld32/fe9_vslot): %(data_calls)d, '
          'narrow argument or mixed: %(data_calls_risky)d' % c)
    print('addresses taken of functions with a narrow result: %d sites, %d functions' % (c['addr_narrow'], len(narrow_addr)))
    print('virtual call dispatchers (distinct): %(vdisp)d; narrow argument %(vdisp_narrow)d, int and float mixed '
          '%(vdisp_mixed)d, 4+ arguments after this %(vdisp_stack)d; dispatcher calls %(vsites)d, of those '
          'dispatchers: %(vsites_risky)d' % c)
    print('fe9_ptmf_call sites: %(ptmf)d; calls written (fn_X)(..): %(paren)d; declarations with fe9_parg '
          'parameters (handled: an 8-byte value): %(parg_decls)d' % c)
    return c, sorted(narrow_addr)


def own_copy_mismatches(entries):
    """declarations a file does not get a macro for because it defines the function itself, while the
    link selects another copy whose prototype differs for Win64"""
    texts = {p: Text(open(p, encoding='utf-8', errors='replace').read()) for _r, p, _o in entries}
    canon = collect_definitions(entries, texts)
    out = []
    for rel, path, _o in entries:
        for sym, (ret, args) in definitions(texts[path]).items():
            cn = canon.get(sym)
            if not cn or cn[0] == rel:
                continue
            case, _d = plan_for(ret, args, cn)
            if case and not case.startswith('skip'):
                out.append((rel, sym, case, cn[0]))
    return out


def summary(stats):
    f = stats['fns']
    return ('win64_abi: %d files rewritten, %d headers; declarations: (a) order %d [%d functions], '
            '(b) narrow arguments %d [%d], (c) narrow returns %d [%d]; skipped %d' % (
                stats['files'], stats['hdrs'], stats['a'], len(f['a']), stats['b'], len(f['b']),
                stats['c'], len(f['c']), stats['skip']))


def read_sources_cmake(p):
    """[(rel, path, opts)] from a sources.cmake written by host_sources.py"""
    txt = open(p, encoding='utf-8').read()
    m = re.search(r'set\(FE9_HOST_FILE_OPTS\n(.*?)\n\)', txt, re.S)
    srcs = re.search(r'set\(FE9_HOST_SOURCES\n(.*?)\n\)', txt, re.S)
    opts = {}
    for l in (m.group(1).split('\n') if m else []):
        l = l.strip()
        if l.startswith('"'):
            parts = l[1:-1].split('|')
            opts[parts[0]] = parts[1:]
    out = []
    for l in srcs.group(1).split('\n'):
        l = l.strip()
        if l.startswith('"'):
            p = l[1:-1]
            out.append((src_rel(p), p, opts.get(p, [])))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--sources', default=os.path.join(ROOT, 'build/port-host/sources.cmake'))
    ap.add_argument('--out-dir', default=os.path.join(ROOT, 'build/port-host'))
    ap.add_argument('--dry-run', action='store_true', help='report only, write no copies')
    ap.add_argument('--audit', action='store_true', help='also estimate the call sites the macros do not reach')
    ap.add_argument('--check', metavar='CLANG', help='syntax-check every copy with this clang')
    ap.add_argument('--check-flags', default='--target=x86_64-w64-mingw32', help='extra flags of --check (target, system headers)')
    ap.add_argument('-j', type=int, default=4)
    a = ap.parse_args()
    entries = read_sources_cmake(a.sources)
    if a.audit:
        texts = {p: Text(open(p, encoding='utf-8', errors='replace').read()) for _r, p, _o in entries}
        audit(entries, collect_definitions(entries, texts))
        own = own_copy_mismatches(entries)
        print('files that define a function themselves, the link selects another copy with a different Win64 '
              'prototype: %d (%d functions)' % (len(own), len(set(x[1] for x in own))))
    pm, extra, inc, stats = apply_win64_abi(ROOT, entries, a.out_dir, write=not a.dry_run)
    print(summary(stats))
    print('win64_abi: %d copies, include dirs: %s' % (len(pm), ' '.join(inc) or '-'))
    if a.check and not a.dry_run:
        sys.exit(check(entries, pm, extra, a.check, a.check_flags.split(), a.j))


def check(entries, pm, extra, clang, flags, jobs):
    """clang -fsyntax-only on every copy with the game's flags (host_sources.py) and `flags`"""
    import concurrent.futures as cf, subprocess
    sys.path.insert(0, HERE)
    import host_sources as hs
    jobs_l = []
    for _rel, path, opts in entries:
        if path in pm:
            jobs_l.append((path, [clang, '-fsyntax-only'] + flags + hs.CXX_FLAGS + hs.GAME_FLAGS + extra.get(path, opts) +
                           ['-I', os.path.join(ROOT, 'port', 'include'), pm[path]]))

    def run(j):
        r = subprocess.run(j[1], capture_output=True, text=True, errors='replace')
        return j[0], r.returncode, [l for l in r.stderr.splitlines() if 'error' in l]
    bad = 0
    with cf.ThreadPoolExecutor(jobs) as ex:
        for path, rc, errs in ex.map(run, jobs_l):
            if rc:
                bad += 1
                print('FAIL %s\n  %s' % (pm[path], '\n  '.join(errs[:3])))
    print('win64_abi check: %d copies, %d failed' % (len(jobs_l), bad))
    return 1 if bad else 0


if __name__ == '__main__':
    main()
