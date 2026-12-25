#!/usr/bin/env python3
"""Generate the host (clang) translation unit of a PoR game source, and check it.

The game sources are never edited. For each file this tool produces a host TU:

  * language choice: a file without `#pragma cplusplus` stays C (gnu99); a file whose C++
    regions only declare `extern "C"` prototypes also becomes C (the `extern "C"` prefix
    is dropped, which gives the same C linkage); any other file is wrapped into one C++ TU
    (C regions inside `extern "C" { }`, as MWCC links them; see cxx_wrap.py).
  * host-only rewrites of the generated text, driven by clang's diagnostics (fix loop).
    Every rewrite keeps the meaning of the code (see FIXES below); anything that would need
    a guessed signature is left alone and reported.

Line numbers of the source are kept: the TU starts with `#line 1 "SRC"` and every source line
maps to exactly one TU line (rewrites stay on their line).

    tools/port/host_tu.py gen SRC DST            # write the host TU of SRC (prints c / c++)
    tools/port/host_tu.py check [-j N] [FILE...] # compile (fix loop) and write the status TSV
         default files: src/fepor/auto/*.c and src/game/**/*.c,*.cpp (non-wip)
         output: build/port-host/tu/status.tsv, prototypes.tsv, gen/<path> (the final TUs)
    tools/port/host_tu.py check --raw ...        # baseline: no rewrites (plain cxx_wrap)

FIXES (all applied to the generated TU only; a round of fixes is kept only if clang's result
improves: fewer errors, or the first error further down; a failing set is bisected):
  register      `register` dropped. asm-decl: `asm` on a declaration without body dropped.
  at-address    MWCC `T x : 0xCC010000;` -> `T x;` (as AT_ADDRESS on the host).
  cxx-keyword   identifiers in C code that are C++ keywords (class, new, this, ...) -> kw__c.
  alias-*       conflicting declarations of one function / extern variable: the declaration
                (the definition keeps its name) becomes `fn_X__hN(...) __asm__("_fn_X")`, its
                uses in its scope are renamed. Same symbol, every call keeps the prototype
                that is in scope (what MWCC compiled). Also C's `T f();` merged with a
                prototype when called without arguments.
  cast          a C conversion C++ rejects (pointer <-> pointer / integer, integer -> enum;
                assignment, initialisation, return, argument) -> the same conversion as an
                explicit cast (unnamed types via __typeof__).
  typedef-rename  `typedef struct {..} X;` beside a different `struct X` (separate in C)
                -> the typedef name becomes X__t in the TU (never `struct X`).
  linkage-*     C++-linkage redeclaration of a C symbol -> `extern "C"` (file scope) or alias.
  unproto / undeclared  `T f();` called with arguments, or a call to an undeclared function
                (C++ TU): the prototype of f's definition (all definitions in src/ agree,
                pointers as void *), only when the argument count matches (no arguments:
                `T f()`); list in prototypes.tsv. Anything else needing a guessed signature
                is left as an error.
  extern-void   `extern void x;` -> `extern char x[];`, `&x` -> `((void *)x)`.
  anon-cast     unnamed struct defined in a cast -> block-scope typedef.
  PRELUDE       MWCC intrinsics __rlwinm / __rlwimi as inline functions.
"""
import argparse
import bisect
import collections
import glob
import os
import re
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ProcessPoolExecutor

if os.sep == "\\":
    # Windows: repository paths with '/' everywhere (#line directives, status.tsv, the
    # src/game/... patterns); a '\' in a #line string is an escape sequence to clang
    _fe9_relpath = os.path.relpath
    os.path.relpath = lambda *a, **k: _fe9_relpath(*a, **k).replace("\\", "/")

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, "build", "port-host", "tu")
MAINBUILD = os.environ.get("POR_MAIN_BUILD", os.path.join(ROOT, "..", "decomp", "build"))

COMMON = ["-fsyntax-only", "-fms-extensions", "-fms-compatibility"] + (["-fms-compatibility-version=19"] if sys.platform.startswith("linux") else
                                                                     ["-fgnuc-version=4.2.1"] if sys.platform == "win32" else []) + [ "-Iport/include",
          "-include", "mwcc_compat.h", "-DVERSION_GFEE01", "-Wno-unknown-pragmas",
          "-Wno-deprecated-non-prototype", "-Wno-microsoft-cast", "-Wno-int-conversion",
          "-Wno-incompatible-pointer-types", "-Wno-implicit-function-declaration",
          "-Wno-return-type", "-Wno-pointer-sign", "-Wno-#warnings",
          "-Wno-incompatible-library-redeclaration", "-ferror-limit=0", "-fno-color-diagnostics",
          "-fno-caret-diagnostics", "-fdiagnostics-print-source-range-info"]
# host-only flags of the fixed TUs (not used by --raw)
HOST_EXTRA = ["-Dmain=fe9_game_main", "-Wno-register", "-Wno-c++11-narrowing", "-Wno-writable-strings",
              "-Wno-dangling", "-Wno-error=return-type"]

MAXITER = 30
_BSS = None


def bss_symbol(name):
    """name is a .bss / .sbss object of the GameCube build (config/GFEE01/symbols.txt)"""
    global _BSS
    if _BSS is None:
        _BSS = set()
        p = os.path.join(ROOT, "config", "GFEE01", "symbols.txt")
        if os.path.exists(p):
            for l in open(p):
                mm = re.match(r"(\w+) = \.(s?bss):", l)
                if mm:
                    _BSS.add(mm.group(1))
    return name in _BSS
DSLOT_STORE = re.compile(r"^(\s*)\*\*\(\s*[A-Za-z_][\w ]*\*\s*\*\s*\*\s*\)\s*\(")
def dslot_store_rewrite(l):
    """`**(T ***)(E) = V;` (whole statement) -> 32-bit slot store through a 32-bit slot"""
    mm = DSLOT_STORE.match(l)
    if not mm:
        return l
    j, depth = mm.end(), 1
    while j < len(l) and depth:
        depth += {"(": 1, ")": -1}.get(l[j], 0)
        j += 1
    if depth:
        return l
    e = l[mm.end() - 1:j]
    rest = l[j:]
    m2 = re.match(r"\s*=\s*(.+?);\s*$", rest)
    if not m2 or "==" in rest[:3]:
        return l
    return "%s*(uint32_t *)fe9_p32(*(uint32_t *)%s) = fe9_c32((const void *)(%s));" % (mm.group(1), e, m2.group(1))
PGLOB_RX = re.compile(r"\bextern ptr32<([^<>]*)> \*(lbl_[0-9A-F]{8}(?:__h\d+)?)\b(?=[^\[]*;)")
_WORDSYM = None
def word_symbol(name):
    """name is a 4-byte data object of the GameCube build (config/GFEE01/symbols.txt)"""
    global _WORDSYM
    if _WORDSYM is None:
        _WORDSYM = set()
        p = os.path.join(ROOT, "config", "GFEE01", "symbols.txt")
        if os.path.exists(p):
            for l in open(p):
                mm = re.match(r"(\w+) = \.(?:s?bss|s?data):.*size:0x4\b", l)
                if mm:
                    _WORDSYM.add(mm.group(1))
    return name in _WORDSYM
SLOTFN_DECL = re.compile(r"\*\*\s*(?:fn_80037BBC|fn_800984FC)\s*\(")
SLOTFN_ANYDECL = re.compile(r"\b(?:void|s32|u32|s8|u8|int|char)\s*\**\s*(?:fn_80037BBC|fn_800984FC)\s*\([^()]*\)\s*(?:__asm__\([^)]*\))?\s*;")
SLOTFN_USE = re.compile(r"(?<![\w\)\]\*])\*\s*((?:fn_80037BBC|fn_800984FC)\s*\()")
def slotfn_rewrite(l):
    """`*fn_80037BBC(args)` -> 32-bit slot read with the pointer type of the deref"""
    out, pos = [], 0
    for mm in SLOTFN_USE.finditer(l):
        if mm.start() < pos:
            continue
        j, depth = mm.end(1), 1
        while j < len(l) and depth:
            depth += {"(": 1, ")": -1}.get(l[j], 0)
            j += 1
        if depth:
            return l
        call = l[mm.start(1):j]
        out.append(l[pos:mm.start()])
        out.append("((__typeof__(*%s))fe9_p32(*(const uint32_t *)%s))" % (call, call))
        pos = j
    out.append(l[pos:])
    return "".join(out)
VA_FIXED = {"sprintf": 2, "printf": 1, "snprintf": 3, "fprintf": 2, "OSReport": 1, "ConsolePrintf": 1,
            "OSPanic": 3, "vsprintf": 3,
            # the game's text printers fn_8001019C(x, y, colour, fmt, ...) / fn_8001003C(x, y,
            # colour, mode, flags, scale, angle, fmt, ...): drafts declare them with the format as
            # a variadic argument (on the stack: the terrain window's name was never drawn) or with
            # the first value as a named one; game functions are padded up to the format too
            "fn_8001019C": 4, "fn_8001003C": 8}
VA_DECL = re.compile(r"\b(%s)\s*\(([^;{}()]*?),\s*\.\.\.\s*\)(?=\s*;)" % "|".join(VA_FIXED))
ON = re.compile(r'^\s*#\s*pragma\s+cplusplus\s+on\b')
OFF = re.compile(r'^\s*#\s*pragma\s+cplusplus\s+off\b')
RESET = re.compile(r'^\s*#\s*pragma\s+cplusplus\s+reset\b')
EXTC_PROTO = re.compile(r'^(\s*)extern\s+"C"\s+([^{]*\)\s*;\s*)$')


# P3: host copies of the fepor headers with their plain structs in the GameCube layout
# (wstruct pass: pointer members -> ptr32<T>), searched before include/fepor. Every game TU is
# C++ now, so shared structs such as Process (include/fepor/process.h) get the console's
# offsets in all TUs at once. HTU_NO_HDR=1: the original headers.
HDR = os.path.join(OUT, "hdr")


def header_copies():
    """(re)write HDR/include/fepor{,_new}/*.h (only changed files are rewritten)"""
    n = 0
    for sub in ("include/fepor", "include/fepor_new"):
        for f in glob.glob(os.path.join(ROOT, sub, "**", "*.h"), recursive=True):
            rel = os.path.relpath(f, ROOT)
            dst = os.path.join(HDR, rel)
            text = open(f, errors="replace").read()
            groups = wstruct_groups(text) + bitfix_groups(text)
            new = apply_edits(text, [e for _n, g in groups for e in g]) if groups else text
            if new != text:
                n += 1
            old = open(dst, errors="replace").read() if os.path.exists(dst) else None
            if old != new:
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                open(dst, "w").write(new)
    return n


_FNEW = None


def fepor_new_files():
    """fepor units the MWCC build compiles with include/fepor_new (host_sources.py groups)"""
    global _FNEW
    if _FNEW is None:
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        try:
            import host_sources
            _FNEW = {k for k, v in host_sources.ninja_groups().items() if v == "fepor_new"}
        except Exception:
            _FNEW = set()
    return _FNEW


def hdr_flags(sub):
    if os.environ.get("HTU_NO_HDR"):
        return []
    return ["-I" + os.path.join(HDR, sub)]


def flags_for(path, lang):
    if lang == "c++":
        f = ["-x", "c++", "-std=gnu++17", "-fno-rtti"]
    else:
        f = ["-x", "c", "-std=gnu99"]
    if path.startswith("src/fepor/"):
        inc = "include/fepor_new" if path in fepor_new_files() else "include/fepor"
        f += hdr_flags(inc) + ["-I" + inc, "-I" + os.path.join(MAINBUILD, "GFEE01", "include"),
              "-DBUILD_VERSION=0", "-DNDEBUG=1"]
    else:
        f += ["-Iinclude", "-Iinclude/libc", "-Isrc/game"]
    f.append("-I" + os.path.dirname(path))
    return f


# ---------------------------------------------------------------------------------------
# generation (language choice + wrap); returns (lines, lang); lines[i] is source line i+1


PUSH = re.compile(r"^\s*#\s*pragma\s+push\b")
POP = re.compile(r"^\s*#\s*pragma\s+pop\b")


def pragma_states(lines):
    """C++ mode per line as MWCC sees it: `on`/`off` push the current state, `reset` pops it
    (an empty stack gives the default, C). -> (list of (state_after_line, is_pragma))"""
    st = []
    pst = []      # `#pragma push` / `#pragma pop`: the whole pragma state, C++ mode included
    cur = False
    out = []
    for l in lines:
        if PUSH.match(l):
            pst.append(cur)
            out.append((cur, False))
        elif POP.match(l):
            new = pst.pop() if pst else cur
            out.append((new, new != cur))
            cur = new
        elif ON.match(l):
            st.append(cur)
            cur = True
            out.append((cur, True))
        elif OFF.match(l) or RESET.match(l):
            if OFF.match(l):
                st.append(cur)
                cur = False
            else:
                cur = st.pop() if st else False
            out.append((cur, True))
        else:
            out.append((cur, False))
    return out


SEP = "\x1e"  # a line break inside one TU line (render() turns it into a newline)
CXX_KEYWORDS = ("class", "new", "delete", "this", "template", "typename", "private", "public",
                "protected", "operator", "namespace", "try", "catch", "throw", "virtual",
                "friend", "mutable", "explicit", "export", "using", "nullptr", "decltype")
CXX_KW_RX = re.compile(r"(?<![\w.>])(%s)\b" % "|".join(CXX_KEYWORDS))


def wrap_lines(text, raw=False, src="", meta=None):
    """-> (lines, lang, cregion); cregion[i]: line i has C linkage. lines[i] is source line
    i+1; wrapper text that cannot share a directive's line goes before it on lines of its
    own (joined with SEP, numbering restored with #line). meta (dict) gets 'mwcc_c': the
    lines MWCC compiles as C."""
    lines = text.split("\n")
    if not any(ON.match(l) for l in lines):
        if ALL_CXX and not raw:
            return all_c_in_cxx(lines, src), "c++", [True] * len(lines) + [True]
        return lines, "c", [True] * len(lines)
    states = pragma_states(lines)
    if meta is not None:
        meta["mwcc_c"] = [not cx for cx, _p in states]
    # C++ regions that only declare extern "C" prototypes -> plain C
    simple = all(not cx or prag or not l.strip() or EXTC_PROTO.match(l)
                 for l, (cx, prag) in zip(lines, states))
    if simple and not raw:
        out = []
        for l, (cx, prag) in zip(lines, states):
            if prag:
                out.append("")
            else:
                m = EXTC_PROTO.match(l)
                out.append(m.group(1) + m.group(2) if m else l)
        if ALL_CXX:
            return all_c_in_cxx(out, src), "c++", [True] * len(out) + [True]
        return out, "c", [True] * len(lines)
    # brace depth at each line start (a language switch inside braces, e.g. in a function
    # body, takes effect for the wrapper at the next line at file level)
    m = mask_text(text).split("\n")
    depth = 0
    out = []
    creg = []
    cx = False  # state of the wrapper
    for i, l in enumerate(lines):
        want = states[i][0]
        pre = ""
        if i == 0:
            cx = want
            pre = "" if want else 'extern "C" { '
        elif depth == 0 and want != cx:
            pre = "} " if want else 'extern "C" { '
            cx = want
        if states[i][1]:
            out.append(pre)
        elif pre and l.lstrip().startswith("#"):
            out.append(pre + SEP + '#line %d "%s"' % (i + 1, src) + SEP + l)
        else:
            out.append(pre + l)
        creg.append(not cx)
        depth += m[i].count("{") - m[i].count("}")
        depth = max(depth, 0)
    if not cx:
        out.append("}")  # after the last source line (it may be a directive)
        creg.append(False)
    return out, "c++", creg


# P3: C files are compiled as C++ too (the whole file inside extern "C"), so that every
# game TU can use 32-bit pointer slots (ptr32, wstruct / wdecl passes); HTU_C=1: as C.
ALL_CXX = not os.environ.get("HTU_C")


def all_c_in_cxx(lines, src):
    out = list(lines)
    if out and out[0].lstrip().startswith("#"):
        out[0] = 'extern "C" { ' + SEP + '#line 1 "%s"' % src + SEP + out[0]
    elif out:
        out[0] = 'extern "C" { ' + out[0]
    out.append("}")
    return out


def lang_of(path, text):
    if path.endswith((".cpp", ".cp")):
        return "c++"
    return None


PRELUDE = ("#define HTU_STR2_(x) #x\n#define HTU_STR_(x) HTU_STR2_(x)\n"
           "#define HTU_SYM(s) HTU_STR_(__USER_LABEL_PREFIX__) s\n"
           # MWCC rotate-and-mask intrinsics (PowerPC bit numbering: bit 0 is the MSB)
           "#ifndef __rlwinm\n"
           "static inline unsigned int htu_ppc_mask(int mb, int me) { unsigned int a = 0xFFFFFFFFu >> (mb & 31),"
           " b = 0xFFFFFFFFu << (31 - (me & 31)); return (mb & 31) <= (me & 31) ? (a & b) : (a | b); }\n"
           "static inline unsigned int htu_ppc_rotl(unsigned int x, int sh) { sh &= 31;"
           " return sh ? (x << sh) | (x >> (32 - sh)) : x; }\n"
           "static inline int __rlwinm(int rs, int sh, int mb, int me) {"
           " return (int)(htu_ppc_rotl((unsigned int)rs, sh) & htu_ppc_mask(mb, me)); }\n"
           "static inline int __rlwimi(int ra, int rs, int sh, int mb, int me) { unsigned int m = htu_ppc_mask(mb, me);"
           " return (int)((htu_ppc_rotl((unsigned int)rs, sh) & m) | ((unsigned int)ra & ~m)); }\n"
           "#endif\n"
           # MWCC floating-point intrinsics (PowerPC fmadds & co.)
           "#ifndef __fmadds\n"
           "static inline float __fmadds(float a, float b, float c) { return a * b + c; }\n"
           "static inline float __fmsubs(float a, float b, float c) { return a * b - c; }\n"
           "static inline float __fnmadds(float a, float b, float c) { return -(a * b + c); }\n"
           "static inline float __fnmsubs(float a, float b, float c) { return -(a * b - c); }\n"
           "static inline double __fmadd(double a, double b, double c) { return a * b + c; }\n"
           "static inline double __fmsub(double a, double b, double c) { return a * b - c; }\n"
           "static inline double __fnmadd(double a, double b, double c) { return -(a * b + c); }\n"
           "static inline double __fnmsub(double a, double b, double c) { return -(a * b - c); }\n"
           "static inline double __frsqrte(double x) { return 1.0 / __builtin_sqrt(x); }\n"
           "static inline float __fres(float x) { return 1.0f / x; }\n"
           "static inline double __fnabs(double x) { return -__builtin_fabs(x); }\n"
           "static inline double __fsel(double a, double b, double c) { return a >= 0 ? b : c; }\n"
           "#endif\n")


PRE = PRELUDE.count("\n") + 1


def render(lines, src):
    return (PRELUDE + '#line 1 "%s"\n' % src + "\n".join(lines) + "\n").replace(SEP, "\n")


def phys_map(lines):
    """physical line of the rendered TU -> source line"""
    m = {}
    ph = PRE + 1
    for i, el in enumerate(lines):
        k = el.count(SEP)
        for j in range(k + 1):
            m[ph + j] = i + 1
        ph += k + 1
    return m


# ---------------------------------------------------------------------------------------
# compile + diagnostics

DIAG = re.compile(r'^(.*?):(\d+):(\d+):((?:\{\d+:\d+-\d+:\d+\})*):? ?(?:fatal )?(error|note|warning): (.*)$')
RANGE = re.compile(r'\{(\d+):(\d+)-(\d+):(\d+)\}')


def compile_tu(lines, path, lang, raw):
    text = render(lines, path)
    pm = phys_map(lines)
    fd, tmp = tempfile.mkstemp(suffix=".cpp" if lang == "c++" else ".c", prefix="htu_")
    os.write(fd, text.encode())
    os.close(fd)
    try:
        cmd = ["clang"] + COMMON + ([] if raw else HOST_EXTRA) + flags_for(path, lang) + [tmp]
        p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, errors="replace")
    finally:
        os.unlink(tmp)
    diags = []
    for l in p.stderr.split("\n"):
        m = DIAG.match(l)
        if m:
            rng = [tuple(map(int, r)) for r in RANGE.findall(m.group(4))]
            if m.group(1) == path:  # ranges use the physical lines of the TU file
                rng = [(pm.get(a, 0), b, pm.get(c, 0), e) for a, b, c, e in rng]
            diags.append((m.group(1), int(m.group(2)), int(m.group(3)), m.group(5), m.group(6), rng))
    if os.environ.get("HTU_DEBUG") and p.returncode:
        sys.stderr.write("htu: %s rc %d\n%s\n" % (path, p.returncode, p.stderr[-3000:]))
    return p.returncode == 0, diags


def classify(msg):
    rules = [
        ("conflicting-types", r"conflicting types for|functions that differ only in their return type|declaration of '.*' has a different language linkage"),
        ("void-ptr-conv", r"cannot initialize .* with an? .* of type '(const )?void \*'|assigning to '.*' from incompatible type '(const )?void \*'|cannot initialize return object .*'void \*'"),
        ("ptr-conv", r"cannot initialize|assigning to '.*' from incompatible type|no matching function for call|cannot convert"),
        ("redecl-type", r"redeclaration of '.*' with a different type|redefinition of '.*' with a different type"),
        ("typedef-clash", r"typedef redefinition|redefinition of '.*' as different kind|must use 'struct' tag|elaborated type refers to a typedef|conflicts with typedef|reference to '.*' is ambiguous"),
        ("register", r"ISO C\+\+17 does not allow 'register'"),
        ("undeclared", r"use of undeclared identifier|unknown type name|undeclared identifier"),
        ("redefinition", r"redefinition of"),
        ("incomplete", r"incomplete type"),
        ("no-member", r"no member named"),
        ("asm", r"asm"),
        ("goto", r"cannot jump|jump bypasses"),
        ("const-cast", r"discards qualifiers|cannot assign to variable .* const"),
        ("enum-int", r"enum"),
        ("lvalue-cast", r"lvalue"),
    ]
    for name, rx in rules:
        if re.search(rx, msg):
            return name
    return "other"


# ---------------------------------------------------------------------------------------
# rewrites

def mask_line(l):
    """Strings and comments of one line -> spaces (same length)."""
    out = list(l)
    i, n = 0, len(l)
    while i < n:
        c = l[i]
        if l.startswith("//", i):
            for k in range(i, n):
                out[k] = " "
            break
        if l.startswith("/*", i):
            j = l.find("*/", i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                out[k] = " "
            i = j
            continue
        if c in "\"'":
            j = i + 1
            while j < n and l[j] != c:
                j += 2 if l[j] == "\\" else 1
            for k in range(i + 1, min(j, n)):
                out[k] = " "
            i = j + 1
            continue
        i += 1
    return "".join(out)


def fix_register(lines):
    n = 0
    for i, l in enumerate(lines):
        if "register" in l:
            m = mask_line(l)
            new = list(l)
            for mm in re.finditer(r"\bregister\b", m):
                for k in range(mm.start(), mm.end()):
                    new[k] = " "
                n += 1
            lines[i] = "".join(new)
    return n


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd")
    g = sub.add_parser("gen")
    g.add_argument("src")
    g.add_argument("dst")
    g.add_argument("--raw", action="store_true")
    c = sub.add_parser("check")
    c.add_argument("files", nargs="*")
    c.add_argument("-j", type=int, default=os.cpu_count())
    c.add_argument("--raw", action="store_true")
    c.add_argument("--out", default=OUT)
    c.add_argument("--no-gen", action="store_true", help="do not write the final TUs")
    a = ap.parse_args()
    if a.cmd == "gen":
        src = os.path.relpath(os.path.abspath(a.src), ROOT)
        res = process(src, a.raw)
        open(a.dst, "w").write(res["text"])
        print(res["lang"])
        return 0 if res["ok"] else 1
    if a.cmd == "check":
        return check(a)
    ap.print_help()
    return 2


def default_files():
    rel = lambda p: os.path.relpath(p, ROOT)
    fs = sorted(rel(f) for f in glob.glob(os.path.join(ROOT, "src/fepor/auto/*.c")))
    for ext in ("c", "cpp"):
        # P3: wip drafts too (the host links ~500 of them; they need the same 32-bit slots)
        fs += sorted(rel(f) for f in glob.glob(os.path.join(ROOT, "src/game/**/*." + ext), recursive=True))
    return fs


def check(a):
    files = [os.path.relpath(os.path.abspath(f), ROOT) for f in a.files] or default_files()
    os.makedirs(a.out, exist_ok=True)
    if not a.raw:
        def_index()  # build the cache once, before the workers
        if not os.environ.get("HTU_NO_HDR"):
            print("header copies with GameCube-layout structs: %d" % header_copies())
    with ProcessPoolExecutor(a.j) as ex:
        results = list(ex.map(process, files, [a.raw] * len(files), chunksize=4))
    tsv = os.path.join(a.out, "status_raw.tsv" if a.raw else "status.tsv")
    if not a.raw:
        # round 17: what the zarg pass did (or left) at each zero-argument call
        with open(os.path.join(a.out, "zarg.tsv"), "w") as fz:
            for r in results:
                for k, n, l, why in r["report"]:
                    if k.startswith("zarg"):
                        fz.write("%s:%d\t%s\t%s\t%s\n" % (r["src"], l, k, n, why))
    per = collections.Counter()
    errs = collections.Counter()
    files_by_cls = collections.Counter()
    protos = set()
    with open(tsv, "w") as fh:
        fh.write("file\tlang\tstatus\tfirst_class\tn_errors\tfixes\tfirst_error\tsecs\tskipped\n")
        for r in results:
            cat = "fepor" if r["src"].startswith("src/fepor/") else "game"
            per[(cat, r["ok"])] += 1
            cls = sorted({classify(m) for m in r["errors"]})
            for m in r["errors"]:
                errs[(cat, classify(m))] += 1
            for x in cls:
                files_by_cls[(cat, x)] += 1
            fixes = ",".join("%s=%d" % kv for kv in sorted(r["fixes"].items()) if kv[1])
            skipped = ",".join(sorted({"%s:%s(%s)" % (k, n, why) for k, n, _l, why in r["report"] if k != "proto"}))[:300]
            for k, n, l, why in r["report"]:
                if k == "proto":
                    protos.add((r["src"], l, n, why))
            fh.write("%s\t%s\t%s\t%s\t%d\t%s\t%s\t%.1f\t%s\n" % (
                r["src"], r["lang"], "ok" if r["ok"] else "fail",
                classify(r["errors"][0]) if r["errors"] else "", len(r["errors"]), fixes,
                r["errors"][0].replace("\t", " ")[:200] if r["errors"] else "", r["secs"], skipped))
            if not a.no_gen and not a.raw:
                dst = os.path.join(a.out, "gen", r["src"] + (".cpp" if r["lang"] == "c++" and not r["src"].endswith(".cpp") else ""))
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                open(dst, "w").write(r["text"])
    if not a.raw:
        # prototypes taken from the definitions (undeclared / unprototyped calls): proposed
        # fixes; a fix is in the TU only if it compiled better (see the fixes column)
        with open(os.path.join(a.out, "prototypes.tsv"), "w") as fh:
            fh.write("file\tline\tfunction\tprototype\n")
            for row in sorted(protos):
                fh.write("%s\t%d\t%s\t%s\n" % row)
    for cat in ("game", "fepor"):
        print("%-6s ok=%d fail=%d" % (cat, per[(cat, True)], per[(cat, False)]))
        for (c2, cls), n in sorted(errs.items(), key=lambda kv: -kv[1]):
            if c2 == cat:
                print("    %-18s errors=%-6d files=%d" % (cls, n, files_by_cls[(cat, cls)]))
    print("status:", os.path.relpath(tsv, ROOT))
    return 0


def score(diags, src):
    """progress measure (lower is better): error count, then how far the first error in
    the source is from its start (a fix may only move an error further down)"""
    errs = [d for d in diags if d[3] == "error"]
    first = min((d[1] for d in errs if d[0] == src), default=0)
    return (len(errs), -first)


def try_groups(T, groups, src, lang, cur, report, cregion=None):
    """apply the fix groups; a set that does not improve the score is split in halves and
    retried (bisection), so one bad fix does not block the others.
    -> (lines, ok, diags, accepted groups) or None"""
    todo = [groups]
    while todo:
        gs = todo.pop(0)
        new, gs_kept = apply_groups(T, gs)
        ok, diags = compile_tu(new, src, lang, False)
        sc = score(diags, src)
        if ok or sc < cur:
            return new, ok, diags, gs_kept
        if sc[0] <= cur[0] + 8:
            # a declaration fix often turns one error into conversions at its uses: try it
            # together with the casts those need
            T2 = Text(new)
            casts = fix_cast(T2, src, diags, None, report)
            if casts:
                new2, casts = apply_groups(T2, casts)
                ok2, diags2 = compile_tu(new2, src, lang, False)
                if ok2 or score(diags2, src) < cur:
                    return new2, ok2, diags2, gs_kept + casts
            # one round of every fixer on top: a declaration fix (e.g. an alias of a
            # block-scope `extern T x[]` with another element type) can uncover errors clang
            # did not report behind the first one (an undeclared callee in the same statement)
            st_lines, st_diags, st_groups = new, diags, list(gs_kept)
            for _r in range(3 if cregion is not None else 0):
                _T3, more = fix_groups(st_lines, src, st_diags, cregion, report)
                if not more:
                    break
                new3, more = apply_groups(_T3, more)
                ok3, diags3 = compile_tu(new3, src, lang, False)
                st_groups += more
                if ok3 or score(diags3, src) < cur:
                    return new3, ok3, diags3, st_groups
                if score(diags3, src)[0] > cur[0] + 8:
                    break
                st_lines, st_diags = new3, diags3
        if len(gs) > 1:
            h = len(gs) // 2
            todo += [gs[:h], gs[h:]]
        else:
            report.append(("rejected", gs[0][0], 0, "no gain"))
    return None


_SPLITS = None


def split_range(src):
    """the .text range splits.txt gives the unit file src (fepor/auto/...), or None"""
    global _SPLITS
    if _SPLITS is None:
        _SPLITS = {}
        cur = None
        for l in open(os.path.join(ROOT, "config", "GFEE01", "splits.txt")):
            if l and not l[0].isspace() and l.rstrip().endswith(":"):
                cur = l.strip()[:-1]
            elif cur and l.strip().startswith(".text"):
                mm = re.search(r"start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", l)
                if mm:
                    _SPLITS[cur] = (int(mm.group(1), 16), int(mm.group(2), 16))
    key = src[4:] if src.startswith("src/") else src
    return _SPLITS.get(key)


def segment_trim(text, src):
    """P3: a segment file that holds the whole unit it was cut from (the cut-down source did
    not compile with MWCC) defines every function of the unit; the host links only the
    segment's own functions. Bodies of fn_XXXXXXXX definitions outside the segment's .text
    range become prototypes, so that errors in the rest of the unit do not fail the TU."""
    if "so this is the whole source it was cut from" not in text[:400]:
        return text
    rng = split_range(src)
    if not rng:
        return text
    text = kr_convert(text)
    m = mask_text(text)
    # implicit-int definitions `fn_X(a, b) {` (K&R converted): blanked out of range
    edits = []
    for d in re.finditer(r"(?:^|[;}])\s*(fn_([0-9A-F]{8}))\s*\(([^;{}]*)\)\s*\{", m, re.M):
        a = int(d.group(2), 16)
        if rng[0] <= a < rng[1]:
            continue
        # the parameter list must be one balanced (...): `fn_X(unit) == 0) {` at the start of a
        # continued `if` condition is a call, not a K&R definition (Round 25: fn_8016DBA4)
        pd = 0
        for ch in d.group(3):
            pd += (ch == "(") - (ch == ")")
            if pd < 0:
                break
        if pd != 0:
            continue
        o = d.end() - 1
        dd, c = 0, None
        for j in range(o, len(m)):
            if m[j] == "{":
                dd += 1
            elif m[j] == "}":
                dd -= 1
                if dd == 0:
                    c = j
                    break
        if c is not None:
            edits.append((d.start(1), c + 1, "\n" * text[d.start(1):c + 1].count("\n")))
    if edits:
        text = apply_edits(text, edits)
        m = mask_text(text)
    out = []
    pos = 0
    for d in DEF_RX.finditer(m):
        name = d.group(2)
        am = re.fullmatch(r"fn_([0-9A-F]{8})", name)
        if not am or d.start(2) < pos:
            continue
        a = int(am.group(1), 16)
        if rng[0] <= a < rng[1]:
            continue
        o = d.end() - 1
        dd, c = 0, None
        for j in range(o, len(m)):
            if m[j] == "{":
                dd += 1
            elif m[j] == "}":
                dd -= 1
                if dd == 0:
                    c = j
                    break
        if c is None:
            continue
        body = text[o:c + 1]
        out.append(text[pos:o])
        out.append(";" + "\n" * body.count("\n"))
        pos = c + 1
    out.append(text[pos:])
    return "".join(out)


INC_RX = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+\.inc)"[ \t]*$', re.M)


def inline_incs(text, src):
    """P3: `#include "X.inc"` (function bodies shared by several units, e.g.
    include/fepor/fn_800D0C5C_body.inc) is pasted into the unit so the passes (ptr32 slots,
    virtual-interface classes, ...) see its code; the raw include kept GameCube-only `T **`
    reads and host vtables (battle scene update fn_800D0C5C)."""
    def rep(m):
        name = m.group(1)
        for d in (os.path.dirname(os.path.join(ROOT, src)), os.path.join(ROOT, "include", "fepor"),
                  os.path.join(ROOT, "include")):
            f = os.path.join(d, name)
            if os.path.exists(f):
                # no #line markers: the fix loop maps clang's line numbers to the text's lines
                body = open(f, errors="replace").read()
                return "/* %s */\n%s" % (os.path.relpath(f, ROOT), body.rstrip("\n"))
        return m.group(0)
    return INC_RX.sub(rep, text)


def process(src, raw, early_vconv=None):
    """early_vconv: convert the virtual-interface classes before the first compile (a TU whose
    MWCC-only C++ does not compile with clang's abstract classes, e.g. arrays of them);
    None: try without, and with it when the TU does not compile otherwise"""
    if early_vconv is None:
        r = process(src, raw, False)
        if r["ok"] or raw or os.environ.get("HTU_NO_VCONV"):
            return r
        r2 = process(src, raw, True)
        return r2 if r2["ok"] else r
    t0 = time.time()
    text = open(os.path.join(ROOT, src), errors="replace").read()
    if not raw:
        text = inline_incs(text, src)
    if not raw and not os.environ.get("HTU_NO_SEGTRIM"):
        text = segment_trim(text, src)
    forced = lang_of(src, text)
    meta = {}
    lines, lang, creg = wrap_lines(text, raw, src, meta)
    if forced:
        lang = forced
        if forced == "c++":
            creg = [False] * len(lines)
    report = []
    fixes = collections.Counter()
    if not raw:
        fixes["register"] += fix_register(lines)
        prepass(lines, fixes)
        if not os.environ.get("HTU_NO_INTSLOT"):
            int_slot_casts(lines, fixes)
        if lang == "c++":
            fixes["stack-args"] += fix_stack_args(lines)
        if lang == "c++":
            # m2c vtable-slot calls `M2C_FIELD(M2C_FIELD(o, s8 **, 8), T (**)(), 0x14)(o, ...)`:
            # `()` is "no parameters" in C++ (unspecified in C; `(...)` would pass the arguments
            # on the stack on Apple arm64) -> the 32-bit slot type fe9_anyfn<T> (fe9/endian.h),
            # which calls with the argument types of the call
            for i, l in enumerate(lines):
                if "(**)" in l and "M2C_FIELD" in l:
                    n2 = re.sub(r"(?<=,)(\s*)([A-Za-z_][\w \*]*?)\s*\(\*\*\)\s*\([^()]*\)(?=\s*,)", r"\1fe9_anyfn<\2> *", l)
                    if n2 != l:
                        lines[i] = n2
                        fixes["m2c-vslot"] += 1
        # P3: variadic library functions declared with extra fixed parameters (m2c:
        # `void sprintf(void *, void *, void *, ...)`): on Apple arm64 the named arguments go
        # in registers and the variadic ones on the stack, so the callee (libc / port printf
        # family, the game's ConsolePrintf) read them from the wrong place. Keep only the
        # standard named parameters.
        for i, l in enumerate(lines):
            if "..." in l and VA_DECL.search(l):
                def _va(mm):
                    keep = VA_FIXED[mm.group(1)]
                    ps = [x.strip() for x in mm.group(2).split(",")]
                    if len(ps) < keep and mm.group(1).startswith("fn_"):
                        fixes["va-decl"] += 1
                        return "%s(%s, ...)" % (mm.group(1), ", ".join(ps + ["const void *"] * (keep - len(ps))))
                    if len(ps) <= keep:
                        return mm.group(0)
                    fixes["va-decl"] += 1
                    return "%s(%s, ...)" % (mm.group(1), ", ".join(ps[:keep]))
                lines[i] = VA_DECL.sub(_va, lines[i])
        # port-late: the item slot accessors fn_80037BBC(unit, i) / fn_800984FC (battle unit item) return the address of a 32-bit
        # slot; in TUs that declare it `T **`, `*fn_80037BBC(u, i)` read 8 bytes on the host
        # (slot i and slot i + 1: the enemy-phase scoring fn_800FE904 crashed on the pair). Reads
        # become a 32-bit slot read (the result keeps the declared pointer type).
        if any(SLOTFN_DECL.search(l) for l in lines):
            dbl = False   # the nearest declaration above (in file order) returns T **
            for i, l in enumerate(lines):
                if "fn_80037BBC" not in l and "fn_800984FC" not in l:
                    continue
                if SLOTFN_ANYDECL.search(l):
                    dbl = bool(SLOTFN_DECL.search(l))
                    continue
                if dbl:
                    n2 = slotfn_rewrite(l)
                    if n2 != l:
                        lines[i] = n2
                        fixes["slotfn"] += 1
        # P3: file-scope `static T lbl_X[N];` (no initializer) of a GameCube .bss object: the
        # console has one object (other units address it by name or through a base), the
        # host would get a private copy per TU -> `extern` (gen_data defines it at its address)
        for i, l in enumerate(lines):
            # tentative definitions `T *lbl_X[N];` of a .bss object (C common symbols: the
            # host made them 8-byte pointer arrays of its own) -> extern (wdecl: ptr32 slots)
            if "lbl_" in l and "=" not in l and "(" not in l and not l.startswith(("extern", "static", " ", "\t", "#")):
                mm = re.match(r"([A-Za-z_][\w ]*?\s*\*+\s*lbl_([0-9A-F]{8})\s*\[[^\]]*\]\s*);\s*$", l)
                if mm and bss_symbol("lbl_" + mm.group(2)):
                    lines[i] = "extern " + l
                    fixes["static-bss"] += 1
                    continue
            if l.startswith("static ") and "lbl_" in l and "=" not in l and "(" not in l:
                # (a trailing comment is allowed: Round 25's region files, `static T lbl_X;  /* ... */`)
                mm = re.match(r"static\s+([^;=()]*?\blbl_([0-9A-F]{8})\b[^;=()]*);\s*(/\*[^/]*\*/\s*|//.*)?$", l)
                if mm and all(bss_symbol("lbl_" + x) for x in re.findall(r"\blbl_([0-9A-F]{8})\b", l)):
                    lines[i] = "extern " + l[len("static "):]
                    fixes["static-bss"] += 1
        joined = "\n".join(lines)
        if early_vconv and lang == "c++":
            vg = vconv_groups(joined)
            if vg:
                joined = apply_edits(joined, [e for _n, g in vg for e in g])
                lines[:] = joined.split("\n")
                fixes["vconv"] += len(vg)
        kr = kr_convert(joined)
        if kr != joined:
            lines[:] = kr.split("\n")
            fixes["kr-def"] += 1
        if lang == "c++" and "mwcc_c" in meta:
            for i, c in enumerate(meta["mwcc_c"]):
                if c and CXX_KW_RX.search(lines[i]):
                    ml = mask_line(lines[i])
                    hits = [mm.span(1) for mm in CXX_KW_RX.finditer(ml)]
                    for a, b in reversed(hits):
                        lines[i] = lines[i][:a] + lines[i][a:b] + "__c" + lines[i][b:]
                    fixes["cxx-keyword"] += len(hits)
        if not os.environ.get("HTU_NO_ZARG"):
            # round 17: zero-argument calls of functions with parameters get the value MWCC
            # left in r3 (r4..): the caller's arguments or the call just before (tools/port/zarg.py)
            import importlib.util as _ilu
            _sp = _ilu.spec_from_file_location("zarg", os.path.join(os.path.dirname(os.path.abspath(__file__)), "zarg.py"))
            zarg = _ilu.module_from_spec(_sp)
            _sp.loader.exec_module(zarg)
            lines[:] = zarg.apply(lines, src, lang, fixes, report, proto_of, def_variants, n_params, mask_text, pc_view,
                                  apply_edits, DEF_RX)
    ok, diags = compile_tu(lines, src, lang, raw)
    if not raw:
        for it in range(MAXITER + 1):
            if ok:
                break
            if it == MAXITER:
                report.append(("max-rounds", "", 0, "fix rounds exhausted"))
                break
            T, groups = fix_groups(lines, src, diags, creg, report)
            if not groups:
                break
            res = try_groups(T, groups, src, lang, score(diags, src), report, creg)
            if res is None:
                break
            new, ok, diags, accepted = res
            lines[:] = new
            for k, _g in accepted:
                fixes[k] += 1
    if not raw and ok and not os.environ.get("HTU_NO_WSTRUCT"):
        lines[:] = apply_wstruct(lines, src, lang, fixes, report)
    if not raw and ok and not os.environ.get("HTU_NO_VPTRM"):
        lines[:] = apply_layout_groups(lines, src, lang, fixes, report, vptrm_groups, "vptrm")
    if not raw and ok and not os.environ.get("HTU_NO_SLOT32"):
        lines[:] = apply_slot32(lines, src, lang, fixes, report)
    if not raw and ok and not os.environ.get("HTU_NO_FLOATARGS"):
        # P4: stray int arguments before the floats of m2c calls (tools/port/floatargs.py)
        import importlib.util as _ilu
        _sp = _ilu.spec_from_file_location("floatargs", os.path.join(os.path.dirname(os.path.abspath(__file__)), "floatargs.py"))
        floatargs = _ilu.module_from_spec(_sp)
        _sp.loader.exec_module(floatargs)
        lines[:] = floatargs.apply(lines, src, lang, fixes, report, proto_of, mask_text, compile_tu, raw)
    if not raw and ok and not os.environ.get("HTU_NO_VARARGS"):
        # monkey: declarations of variadic functions with the definition's number of named
        # parameters (arm64 passes variadic arguments on the stack; tools/port/varargs.py)
        import importlib.util as _ilu
        _sp = _ilu.spec_from_file_location("varargs", os.path.join(os.path.dirname(os.path.abspath(__file__)), "varargs.py"))
        varargs = _ilu.module_from_spec(_sp)
        _sp.loader.exec_module(varargs)
        lines[:] = varargs.apply(lines, src, lang, fixes, report, proto_of, compile_tu, raw)
    if not raw and ok and not os.environ.get("HTU_NO_RETTHIS"):
        # monkey: `void` definitions of functions that return their first argument in r3 (MWCC
        # constructors; the callers use it): x0 = arg0 on return (tools/port/retthis.py)
        import importlib.util as _ilu
        _sp = _ilu.spec_from_file_location("retthis", os.path.join(os.path.dirname(os.path.abspath(__file__)), "retthis.py"))
        retthis = _ilu.module_from_spec(_sp)
        _sp.loader.exec_module(retthis)
        lines[:] = retthis.apply(lines, src, lang, fixes, report, compile_tu, raw,
                              pc_view("\n".join(lines)).split("\n"))
    if not raw and ok and not os.environ.get("HTU_NO_PTRSUB"):
        # monkey: `((void **)p)[i]` on game memory: 32-bit slots (tools/port/ptrsub.py)
        import importlib.util as _ilu
        _sp = _ilu.spec_from_file_location("ptrsub", os.path.join(os.path.dirname(os.path.abspath(__file__)), "ptrsub.py"))
        ptrsub = _ilu.module_from_spec(_sp)
        _sp.loader.exec_module(ptrsub)
        lines[:] = ptrsub.apply(lines, src, lang, fixes, report, compile_tu, raw)
    if not raw and ok and not os.environ.get("HTU_NO_PARG"):
        lines[:] = apply_layout_groups(lines, src, lang, fixes, report, parg_groups, "parg")
    if not raw and ok:
        # port-late: `**(T ***)(E) = V;` stores through a 32-bit slot into a 32-bit slot (free-node
        # stacks, list tails): the 8-byte store put the upper half of a window pointer into the
        # next slot (C19 / C20 base effect pool: node 0x5000). Kept only if the TU compiles.
        trial, nst = list(lines), 0
        for i, l in enumerate(trial):
            if "***)" in l and "**(" in l:
                n2 = dslot_store_rewrite(l)
                if n2 != l:
                    trial[i] = n2
                    nst += 1
        if nst:
            tok, _d = compile_tu(trial, src, lang, raw)
            if tok:
                lines[:] = trial
                fixes["dslot-store"] += nst
    if not raw and ok and lang == "c++":
        # port-late: a 4-byte data object declared `T **lbl_X` became `ptr32<T> *lbl_X`: the
        # variable itself was still read 8 bytes wide (lbl_80367500 / 504, the battle unit
        # pointers: fn_80096264 / fn_80098140 read the slot pair) -> ptr32<ptr32<T>>; kept only
        # if the TU still compiles
        cand = [(i, l) for i, l in enumerate(lines) if PGLOB_RX.search(l)]
        cand = [(i, l) for i, l in cand if all(word_symbol(x[1].split("__")[0]) for x in PGLOB_RX.findall(l))]
        if cand:
            trial = list(lines)
            for i, l in cand:
                trial[i] = PGLOB_RX.sub(lambda mm: "extern ptr32<ptr32<%s>> %s" % (mm.group(1), mm.group(2)), l)
            tok, _d = compile_tu(trial, src, lang, raw)
            if tok:
                lines[:] = trial
                fixes["pglob"] += len(cand)
    errors = ["%s:%d: %s" % (os.path.relpath(d[0], ROOT) if os.path.isabs(d[0]) else d[0], d[1], d[4])
              for d in diags if d[3] == "error"]
    return {"src": src, "lang": lang, "ok": ok, "errors": errors, "fixes": fixes, "report": report, "secs": time.time() - t0,
            "text": render(lines, src), "diags": diags, "lines": lines}


def mask_text(text, directives=True):
    """Comments, string/char literal contents and preprocessor lines -> spaces (same length,
    newlines kept)."""
    out = list(text)
    i, n = 0, len(text)
    bol = True
    while i < n:
        c = text[i]
        if bol:
            j = i
            while j < n and text[j] in " \t":
                j += 1
            if j < n and text[j] == "#" and (directives or re.match(r"#\s*(include|pragma|line)\b", text[j:j + 20])):
                # directive (with continuations)
                k = j
                while k < n:
                    e = text.find("\n", k)
                    e = n if e < 0 else e
                    if e > 0 and text[e - 1] == "\\":
                        k = e + 1
                        continue
                    break
                for q in range(i, e):
                    if out[q] != "\n":
                        out[q] = " "
                i = e
                continue
        bol = False
        if c == "\n" or c == SEP:
            bol = True
            i += 1
            continue
        if text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            for k in range(i, j):
                out[k] = " "
            i = j
            continue
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != "\n":
                    out[k] = " "
            i = j
            continue
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            for k in range(i + 1, min(j, n)):
                out[k] = " "
            i = j + 1
            continue
        i += 1
    return "".join(out)


class Text:
    """The TU body as one string with brace structure (positions are offsets)."""

    def __init__(self, lines):
        self.lines = lines
        self.text = "\n".join(lines)
        self.m = mask_text(self.text)
        self.md = mask_text(self.text, directives=False)  # macro bodies kept
        self.starts = [0]
        for i, ch in enumerate(self.text):
            if ch == "\n":
                self.starts.append(i + 1)
        # braces: open -> (close, kind); kind func / block / other
        self.close = {}
        self.kind = {}
        self.parent = {}
        stack = []
        m = self.m
        for i, ch in enumerate(m):
            if ch == "{":
                inblock = any(self.kind[s] in ("func", "block") for s in stack)
                if inblock:
                    k = "block"
                else:
                    j = i - 1
                    while j >= 0 and m[j].isspace():
                        j -= 1
                    k = "other"
                    if j >= 0 and m[j] == ")":
                        k = "func"
                    else:
                        w = re.search(r"(\w+)\s*$", m[max(0, j - 40):j + 1])
                        if w and w.group(1) in ("const", "volatile", "override", "noexcept", "throw"):
                            k = "func"
                self.kind[i] = k
                self.parent[i] = stack[-1] if stack else None
                stack.append(i)
            elif ch == "}" and stack:
                self.close[stack.pop()] = i
        self.opens = sorted(self.kind)

    def pos(self, line, col):
        if line < 1 or line - 1 >= len(self.starts):
            return None
        k = self.lines[line - 1].rfind(SEP)  # columns count on the source part
        return self.starts[line - 1] + (k + 1 if k >= 0 else 0) + col - 1

    def line_of(self, pos):
        return bisect.bisect_right(self.starts, pos)

    def enclosing(self, pos):
        """innermost brace open containing pos"""
        best = None
        i = bisect.bisect_left(self.opens, pos) - 1
        while i >= 0:
            o = self.opens[i]
            c = self.close.get(o, len(self.m))
            if c > pos:
                return o
            i -= 1
        return best

    def block_scope(self, pos):
        o = self.enclosing(pos)
        while o is not None and self.kind[o] == "other":
            o = self.parent[o]
        return o

    def match_paren(self, i):
        depth = 0
        m = self.m
        while i < len(m):
            if m[i] == "(":
                depth += 1
            elif m[i] == ")":
                depth -= 1
                if depth == 0:
                    return i
            elif m[i] in ";{}" and depth <= 0:
                return None
            i += 1
        return None

    def stmt_start(self, pos):
        if not hasattr(self, "opener"):
            self.opener = {c: o for o, c in self.close.items()}
        j = pos
        while j > 0:
            ch = self.m[j - 1]
            if ch == "}" and (j - 1) in self.opener:
                # a struct/union body inside the declaration: skip it
                o = self.opener[j - 1]
                k = o
                while k > 0 and self.m[k - 1] in " \t\n":
                    k -= 1
                if re.search(r"\b(struct|union|enum)(\s+\w+)?$", self.m[max(0, k - 80):k]):
                    j = k
                    continue
            if ch in ";{}":
                break
            j -= 1
        return j


IDENT = r"[A-Za-z_]\w*"


def decl_info(T, pos, name):
    """Declaration of `name` at pos: dict(func, defn, static, extern, end_decl (insert point
    for an asm label), stmt) or None."""
    m = T.m
    if not m.startswith(name, pos) or (pos > 0 and (m[pos - 1].isalnum() or m[pos - 1] == "_")):
        return None
    j = pos + len(name)
    while j < len(m) and m[j] in " \t":
        j += 1
    st = T.stmt_start(pos)
    prefix = m[st:pos]
    info = {"stmt": st, "static": bool(re.search(r"\bstatic\b", prefix)),
            "extern": bool(re.search(r"\bextern\b", prefix)),
            "typedef": bool(re.search(r"\btypedef\b", prefix)),
            "externC": 'extern "C"' in T.text[st:pos]}
    if j < len(m) and m[j] == "(":
        c = T.match_paren(j)
        if c is None:
            return None
        k = c + 1
        while k < len(m) and m[k].isspace():
            k += 1
        info.update(func=True, end_decl=c + 1, defn=(k < len(m) and m[k] == "{"))
        return info
    # variable: skip [..] groups
    k = j
    back = m[max(0, pos - 8):pos].rstrip()
    if back.endswith("*") and back.rstrip("* \t").endswith("("):
        # pointer-to-function / pointer-to-array declarator: (*name)(params) or (*name)[n]
        if k < len(m) and m[k] == ")":
            k += 1
            while k < len(m) and m[k] in " \t":
                k += 1
            if k < len(m) and m[k] == "(":
                c = T.match_paren(k)
                if c is None:
                    return None
                k = c + 1
                while k < len(m) and m[k] in " \t":
                    k += 1
    while k < len(m) and m[k] == "[":
        e = m.find("]", k)
        if e < 0:
            return None
        k = e + 1
        while k < len(m) and m[k] in " \t":
            k += 1
    q = k
    while q < len(m) and m[q] in " \t":
        q += 1
    init = q < len(m) and m[q] == "="
    blk = T.block_scope(pos)
    defn = init or (not info["extern"] and blk is None)
    if blk is not None and not info["extern"]:
        return None  # local variable, not an alias candidate
    info.update(func=False, end_decl=k, defn=defn)
    return info


def is_c_linkage(T, pos, info, cregion):
    line = T.line_of(pos)
    return info["externC"] or cregion[line - 1]


def alias_edits(T, name, tgt_pos, info, scope_end, cregion, counter):
    """edits making the declaration at tgt_pos an alias of symbol `name` (same object /
    function, own type) and renaming the uses up to scope_end"""
    real = re.sub(r"__h\d+$", "", name)
    counter[real] = counter.get(real, 0) + 1
    k = counter[real]
    new = "%s__h%d" % (real, k)
    while re.search(r"\b%s\b" % new, T.text):
        k += 1
        new = "%s__h%d" % (real, k)
    counter[real] = k
    edits = []
    if not re.match(r"\s*__asm__", T.m[info["end_decl"]:]):
        edits.append((info["end_decl"], info["end_decl"], ' __asm__(HTU_SYM("%s"))' % real))
    skip_to = -1
    for mm in re.finditer(r"(?<![\w.>:])%s\b" % re.escape(name), T.md[tgt_pos:scope_end]):
        a = tgt_pos + mm.start()
        if a < skip_to or T.m[max(0, a - 2):a] == "->":
            continue
        if a > tgt_pos and is_decl_at(T, a):
            # another declaration of the name: it (re)declares the real name for its scope
            blk = T.block_scope(a)
            if blk is None:
                break
            skip_to = T.close.get(blk, len(T.m))
            continue
        edits.append((a, a + len(name), new))
    return edits


NOT_TYPE = {"return", "else", "case", "goto", "sizeof", "do", "throw", "new", "delete"}


def is_decl_at(T, a):
    """the identifier at a is declared here (its statement starts with type words only)"""
    st = T.stmt_start(a)
    prefix = T.m[st:a]
    if not re.fullmatch(r"[\w\s*&]*", prefix) or not prefix.strip():
        return False
    words = re.findall(r"\w+", prefix)
    return bool(words) and not (set(words) & NOT_TYPE) and not re.match(r"\s*(?:case\b|\w+\s*:)", prefix)


def name_at(T, p, name):
    """the declarator name at p, or the first one after p in the same declaration (the
    location may be an anonymous struct type in front of it)"""
    if p is None:
        return None
    if T.m.startswith(name, p):
        return p
    mm = re.compile(r"(?<![\w.>])%s\b" % re.escape(name)).search(T.m, p, p + 4000)
    return mm.start() if mm else None


def fix_alias(T, src, diags, cregion, report):
    """conflicting function / variable declarations -> asm-label aliases"""
    edits = []
    done = set()
    counter = {}
    for i, d in enumerate(diags):
        if d[3] != "error":
            continue
        if d[4].startswith("too few arguments to function call, expected") and d[0] == src:
            # C: an empty-parenthesis declaration (no prototype) merged with a prototyped
            # one (or a builtin); the call follows the empty one -> make it a separate alias
            nt = diags[i + 1] if i + 1 < len(diags) and diags[i + 1][3] == "note" else None
            mn = p0 = None
            if nt and nt[0] == src:
                mn = re.match(r"'(%s)' declared here" % IDENT, nt[4])
                p0 = T.pos(nt[1], nt[2])
            elif d[5]:
                pc = T.pos(d[5][0][0], d[5][0][1])
                cm = re.match(IDENT, T.m[pc:pc + 80]) if pc is not None else None
                if cm:
                    decls = [x for x in re.finditer(r"(?<![\w.>])(%s)\s*\(\s*\)\s*;" % re.escape(cm.group(0)), T.m[:pc])]
                    if decls:
                        mn, p0 = decls[-1], decls[-1].start()
            if mn and p0 is not None:
                inf = decl_info(T, p0, mn.group(1))
                o = T.m.find("(", p0)
                if inf and inf["func"] and not inf["defn"] and not T.m[o + 1:inf["end_decl"] - 1].strip():
                    name = mn.group(1)
                    blk = T.block_scope(p0)
                    end = T.close.get(blk, len(T.m)) if blk is not None else len(T.m)
                    key = (name, blk)
                    if key not in done and (name, None) not in done:
                        done.add(key)
                        edits.append(("alias-func", alias_edits(T, name, p0, inf, end, cregion, counter)))
            continue
        mm = re.match(r"(?:conflicting types for|redeclaration of|redefinition of) '(%s)'(?: with a different type| as different kind of symbol)?" % IDENT, d[4])
        if not mm and d[4].startswith("functions that differ only in their return type"):
            # (no name in the message: take the identifier at the location)
            p0 = T.pos(d[1], d[2])
            mm = re.match(r"(%s)" % IDENT, T.m[p0:p0 + 80]) if p0 is not None else None
        if not mm:
            continue
        if d[4].startswith("redefinition of") and "different type" not in d[4] and "different kind" not in d[4]:
            continue
        name = mm.group(1)
        note = None
        if i + 1 < len(diags) and diags[i + 1][3] == "note" and "previous" in diags[i + 1][4]:
            note = diags[i + 1]
        if d[0] != src:
            # P3: a header included after the TU's own (block-scope) declaration redeclares it
            # with another type: alias the TU's declaration (the note) instead
            if not note or note[0] != src:
                continue
            npos = name_at(T, T.pos(note[1], note[2]), name)
            ninf = decl_info(T, npos, name) if npos is not None else None
            if not ninf or ninf["defn"] or ninf["static"] or ninf["typedef"]:
                continue
            blk = T.block_scope(npos)
            if blk is None:
                continue
            key = (name, blk)
            if key in done:
                continue
            done.add(key)
            end = T.close.get(blk, len(T.m))
            edits.append(("alias-func" if ninf["func"] else "alias-var", alias_edits(T, name, npos, ninf, end, cregion, counter)))
            continue
        bpos = name_at(T, T.pos(d[1], d[2]), name)
        if bpos is None:
            continue
        b = decl_info(T, bpos, name)
        if b is None or b["typedef"]:
            report.append(("alias-skip", name, d[1], "unparsed"))
            continue
        apos = a = None
        if note and note[0] == src:
            apos = name_at(T, T.pos(note[1], note[2]), name)
            a = decl_info(T, apos, name) if apos is not None else None
        if not b["defn"] and not b["static"]:
            tgt, tinfo = bpos, b
            blk = T.block_scope(bpos)
            end = T.close.get(blk, len(T.m)) if blk is not None else len(T.m)
            # a later definition of the name keeps its real name
            if blk is None:
                dm = re.search(r"(?<![\w.>:])%s\s*\([^;{}]*\)\s*\{" % re.escape(name), T.m[bpos + 1:])
                if dm:
                    end = min(end, T.stmt_start(bpos + 1 + dm.start()))
        elif a is not None and apos < bpos and not a["defn"] and not a["static"]:
            tgt, tinfo = apos, a
            blk = T.block_scope(apos)
            end = T.close.get(blk, len(T.m)) if blk is not None else len(T.m)
            end = min(end, b["stmt"])
        else:
            report.append(("alias-skip", name, d[1], "definition vs header/static"))
            continue
        # (clang reports a conflict only for a redeclaration of the same C-linkage entity, so
        # the alias binds to the C symbol also for declarations inside C++ regions)
        if tinfo["func"] and re.search(r"\bstatic\b[^;{}]*(?<![\w.>:])%s\s*\(" % re.escape(name), T.m):
            report.append(("alias-skip", name, d[1], "static function"))
            continue
        key = (name, T.block_scope(tgt))
        if key in done or (name, None) in done or (key[1] is None and any(k[0] == name for k in done)):
            continue
        done.add(key)
        edits.append(("alias-func" if tinfo["func"] else "alias-var",
                      alias_edits(T, name, tgt, tinfo, end, cregion, counter)))
    return edits


CAST_MSGS = [
    re.compile(r"cannot initialize (?:a variable|return object|a member subobject|an array element|a parameter) of type '([^']+)'(?: \(aka '[^']+'\))? with an? [lr]value of type '([^']+)'"),
    re.compile(r"assigning to '([^']+)'(?: \(aka '[^']+'\))? from incompatible type '([^']+)'"),
    re.compile(r"(?:assigning to|initializing) '([^']+)'(?: \(aka '[^']+'\))? (?:from|with an expression of type) '([^']+)'.* converts between (?:pointers to integer types with different sign|void pointer and function pointer)"),
    re.compile(r"incompatible pointer types (?:assigning to|initializing) '([^']+)'(?: \(aka '[^']+'\))? (?:from|with an expression of type) '([^']+)'"),
    re.compile(r"incompatible (?:integer to pointer|pointer to integer) conversion (?:assigning to|initializing|returning|passing) '([^']+)'(?: \(aka '[^']+'\))? (?:from|with an expression of type|to parameter of type)? ?'?([^']*)'?"),
]
ARG_NOTE = re.compile(r"candidate function not viable: (?:cannot convert argument of incomplete type|no known conversion from) '([^']+)'(?: \(aka '[^']+'\))? to '([^']+)'(?: \(aka '[^']+'\))? for (\d+)(?:st|nd|rd|th) argument")
BAD_TYPE = re.compile(r"\(unnamed|\(anonymous|\(lambda|<|::\*|\(\*|\[")


def end_of_token(m, p):
    """p: start of the last token of a range -> offset after it"""
    if p >= len(m):
        return None
    if m[p].isalnum() or m[p] == "_":
        q = p
        while q < len(m) and (m[q].isalnum() or m[q] in "_."):
            q += 1
        return q
    return p + 1


def balanced(s):
    d = 0
    for ch in s:
        if ch in "([{":
            d += 1
        elif ch in ")]}":
            d -= 1
            if d < 0:
                return False
    return d == 0 and ";" not in s and "{" not in s


def call_args(T, pos):
    """pos at a callee name -> list of (start, end) of the arguments"""
    m = T.m
    j = pos
    while j < len(m) and (m[j].isalnum() or m[j] == "_"):
        j += 1
    while j < len(m) and m[j].isspace():
        j += 1
    if j >= len(m) or m[j] != "(":
        return None
    c = T.match_paren(j)
    if c is None:
        return None
    args = []
    d = 0
    a = j + 1
    for k in range(j + 1, c):
        ch = m[k]
        if ch in "([{":
            d += 1
        elif ch in ")]}":
            d -= 1
        elif ch == "," and d == 0:
            args.append((a, k))
            a = k + 1
    args.append((a, c))
    return [(s2 + len(T.m[s2:e]) - len(T.m[s2:e].lstrip()), s2 + len(T.m[s2:e].rstrip())) for s2, e in args]


def cast_edit(T, a, b, typ):
    expr = T.m[a:b]
    if not expr.strip() or not balanced(expr) or BAD_TYPE.search(typ):
        return None
    if "," in expr and not balanced(expr.replace(",", "")):
        return None
    return [(a, a, "(%s)(" % typ), (b, b, ")")]


def fix_cast(T, src, diags, cregion, report):
    """C conversions that C++ rejects (pointer <-> pointer, int <-> pointer, int -> enum) ->
    the same conversion as an explicit cast."""
    edits = []
    seen = set()
    # lines where clang typo-corrected an undeclared name: the conversion errors there are
    # against the wrong function (fix_undeclared declares the right one)
    typo = {(d[0], d[1]) for d in diags if d[3] == "error" and "; did you mean" in d[4]}
    for i, d in enumerate(diags):
        if d[3] != "error" or d[0] != src or (d[0], d[1]) in typo:
            continue
        msg = d[4]
        e = None
        for rx in CAST_MSGS:
            mm = rx.match(msg)
            if mm:
                typ = mm.group(1)
                if not d[5]:
                    break
                l1, c1, l2, c2 = d[5][-1]
                a = T.pos(l1, c1)
                b = T.pos(l2, c2)  # the end column is exclusive
                if a is None or b is None or b <= a:
                    break
                if ("assigning" in msg or "initializ" in msg) and "=" in T.m[a:b] and not balanced(T.m[a:b]):
                    break
                if BAD_TYPE.search(typ) and ("assigning" in msg or "a variable" in msg):
                    # unnamed type: spell it as the type of the assigned object
                    j = a - 1
                    while j > 0 and T.m[j].isspace():
                        j -= 1
                    if T.m[j] == "=" and T.m[j - 1] not in "=!<>+-*/%&|^":
                        lhs = T.m[T.stmt_start(j):j].strip()
                        # a `case N:` / label before the assignment
                        lhs = re.split(r"(?<!:):(?!:)", lhs)[-1].strip()
                        if "assigning" in msg and re.fullmatch(r"(?:[\w\s.\[\]*]|->)+", lhs) and not re.search(r"\b(return|if|while)\b", lhs):
                            typ = "__typeof__(%s)" % lhs
                        elif "a variable" in msg:
                            vm = re.search(r"(%s)\s*$" % IDENT, lhs)
                            if vm:
                                typ = "__typeof__(%s)" % vm.group(1)
                e = cast_edit(T, a, b, typ)
                break
        if e is None and msg.startswith("no matching function for call to"):
            for nd in diags[i + 1:i + 3]:
                if nd[3] != "note":
                    break
                mm = ARG_NOTE.match(nd[4])
                if mm:
                    p = T.pos(d[1], d[2])
                    args = call_args(T, p) if p is not None else None
                    idx = int(mm.group(3)) - 1
                    if args and idx < len(args):
                        e = cast_edit(T, args[idx][0], args[idx][1], mm.group(2))
                    break
        if e:
            key = (e[0][0], e[1][0])
            if key in seen:
                continue
            seen.add(key)
            edits.append(("cast", e))
    return edits


def apply_edits(text, edits):
    edits = sorted(set(edits), key=lambda e: (e[0], e[1], e[2]), reverse=True)
    last = None
    for a, b, r in edits:
        if last is not None and b > last:
            continue  # overlap
        text = text[:a] + r + text[b:]
        last = a
    return text


KR_DEF = re.compile(r"\b([A-Za-z_]\w*)\s*\(\s*([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s*\)(\s*)((?:[^;{}()#=]+;\s*)+)\{")


def kr_convert(text, m=None):
    """K&R definitions `T f(a, b) T1 a; T2 b; {` -> `T f(T1 a, T2 b) {` (C++ has no K&R;
    the parameter types are the declared ones, line count kept)"""
    if m is None:
        m = mask_text(text)
    edits = []
    for mm in KR_DEF.finditer(m):
        if mm.group(1) in C_KEYWORDS:
            continue
        names = [x.strip() for x in mm.group(2).split(",")]
        decls = {}
        for d in mm.group(4).split(";"):
            d = d.strip()
            if not d:
                continue
            dm = re.match(r"((?:[A-Za-z_]\w*\s+)*[A-Za-z_]\w*)\s*(.*)$", d, re.S)
            if not dm:
                decls = None
                break
            base = dm.group(1)
            parts = [base] + [x for x in dm.group(2).split(",")] if dm.group(2).strip() else None
            if parts is None:   # `s8 arg0`: the last word is the name
                ws = base.split()
                if len(ws) < 2:
                    decls = None
                    break
                decls[ws[-1]] = "%s %s" % (" ".join(ws[:-1]), ws[-1])
                continue
            ws = base.split()
            # `T a, *b` (first declarator is part of `base` when it has no star)
            first = parts[1] if len(parts) > 1 else ""
            if len(ws) >= 2 and not first.strip().startswith("*"):
                tname = " ".join(ws[:-1])
                decls[ws[-1]] = "%s %s" % (tname, ws[-1])
                rest = parts[1:]
            else:
                tname = base
                rest = parts[1:]
            for r in rest:
                r = r.strip()
                if not r:
                    continue
                nm = re.search(r"([A-Za-z_]\w*)\s*(\[[^\]]*\])?$", r)
                if not nm:
                    decls = None
                    break
                decls[nm.group(1)] = "%s %s" % (tname, r)
            if decls is None:
                break
        if not decls or set(decls) != set(names):
            continue
        a = mm.start(0) + m[mm.start(0):].index("(")
        b = mm.end(0) - 1
        seg = text[a:b]
        nl = seg.count("\n")
        rep = "(%s)" % ", ".join(decls[n] for n in names) + "\n" * nl + " "
        edits.append((a, b, rep))
    return apply_edits(text, edits) if edits else text


FIXERS = []


def fix_groups(lines, src, diags, cregion, report):
    """-> list of (kind, edits): independent fixes for the current diagnostics"""
    T = Text(lines)
    groups = []
    for fx in FIXERS:
        groups += fx(T, src, diags, cregion, report)
    return T, groups


def disjoint_groups(groups):
    """groups in order, leaving out any group whose edits touch an earlier group's edits"""
    occ = []  # sorted (start, end) of the edits kept
    kept = []
    for k, g in groups:
        spans = sorted((a, b) for a, b, _r in g)
        clash = False
        for a, b in spans:
            i = bisect.bisect_right(occ, (b, float("inf")))
            if i > 0 and occ[i - 1][1] >= a:
                clash = True
                break
        if clash:
            continue
        for sp in spans:
            bisect.insort(occ, sp)
        kept.append((k, g))
    return kept


def apply_groups(T, groups):
    """-> (new lines, groups applied)"""
    groups = disjoint_groups(groups)
    edits = [e for _k, g in groups for e in g]
    return apply_edits(T.text, edits).split("\n"), groups


def fix_typedef(T, src, diags, cregion, report):
    """C++: a typedef name X that is not `struct X` (`typedef struct { ... } X;` next to a
    `struct X` from a header; C keeps tags and typedef names apart) -> the typedef name is
    renamed to X__t in the whole TU (every plain use of X, never `struct X`): the same two
    types as in C, under names C++ can tell apart."""
    groups = []
    done = set()
    for i, d in enumerate(diags):
        if d[3] != "error":
            continue
        mm = (re.match(r"typedef redefinition with different types \('(?:struct|union) (%s)' vs '(%s)'\)" % (IDENT, IDENT), d[4])
              or re.match(r"definition of type '(%s)' conflicts with (typedef) of the same name" % IDENT, d[4]))
        if not mm:
            continue
        name = mm.group(1)
        if name in done or (mm.group(2) != "typedef" and mm.group(2) != name):
            continue
        # the typedef must be in the TU
        if d[0] != src or not re.search(r"\btypedef\b", T.m):
            report.append(("typedef-skip", name, d[1], "typedef not in TU"))
            continue
        done.add(name)
        edits = []
        for m2 in re.finditer(r"(?<![\w.>:])%s\b" % re.escape(name), T.m):
            a = m2.start()
            if re.search(r"\b(?:struct|union|enum|class)\s+$", T.m[max(0, a - 12):a]) or T.m[max(0, a - 2):a] == "->":
                continue
            edits.append((a, a + len(name), name + "__t"))
        groups.append(("typedef-rename", edits))
    return groups


def fix_linkage(T, src, diags, cregion, report):
    """C++: a declaration with C++ linkage (C++ region, no `extern "C"`) and one with C
    linkage of the same game symbol -> both C linkage (the game's symbols are C names;
    variables are not mangled anyway). File scope: `extern "C" ` prefix on the C++-linkage
    declaration; block scope (no linkage specification allowed): asm-label alias."""
    groups = []
    done = set()
    counter = {}
    for i, d in enumerate(diags):
        if d[3] != "error" or d[0] != src:
            continue
        mm = re.match(r"declaration of '(%s)' has a different language linkage" % IDENT, d[4])
        if not mm or mm.group(1) in done:
            continue
        name = mm.group(1)
        note = diags[i + 1] if i + 1 < len(diags) and diags[i + 1][3] == "note" else None
        cands = [(d[1], d[2])]
        if note and note[0] == src:
            cands.append((note[1], note[2]))
        for ln, col in cands:
            p = T.pos(ln, col)
            info = decl_info(T, p, name) if p is not None else None
            if info is None or info["externC"] or cregion[ln - 1]:
                continue
            blk = T.block_scope(p)
            if blk is None:
                if T.m[info["stmt"]:p].strip().startswith("extern") or True:
                    st = info["stmt"]
                    while st < p and T.m[st].isspace():
                        st += 1
                    groups.append(("linkage-C", [(st, st, 'extern "C" ')]))
            else:
                groups.append(("linkage-alias", alias_edits(T, name, p, info, T.close.get(blk, len(T.m)), cregion, counter)))
            done.add(name)
            break
        else:
            report.append(("linkage-skip", name, d[1], "no C++-linkage declaration in TU"))
    return groups


ASM_DECL = re.compile(r"^(\s*(?:extern\s+|static\s+)?)asm(\s+[A-Za-z_][^;{}()]*\([^;{}]*\)\s*;)")
AT_ADDR = re.compile(r"(\]|\w)(\s*:\s*0x[89aAbBcCdDeE][0-9A-Fa-f]{7}\s*)(;)")
HW_DECL = re.compile(r"^\s*(?:extern\s+)?((?:volatile\s+|const\s+)*)([A-Za-z_][\w ]*?)\s+(\w+)\s*(\[[^\]]*\])?\s*:\s*0x([0-9A-Fa-f]{8})\s*;\s*$")


WGP_STORE = re.compile(r"\*\s*\(\s*volatile\s+((?:unsigned |signed )?(?:u8|s8|u16|s16|u32|s32|f32|char|short|int|float))\s*\*\s*\)"
                       r"\s*0x[Cc][Cc]008000\s*=(?!=)\s*([^;]+?)\s*;")
WGP_LANE = {"u8": "1", "s8": "1", "char": "1", "unsigned char": "1", "signed char": "1",
            "u16": "2", "s16": "2", "short": "2", "unsigned short": "2", "signed short": "2",
            "u32": "4", "s32": "4", "int": "4", "unsigned int": "4", "signed int": "4",
            "f32": "f", "float": "f"}


TENTATIVE_ARR = re.compile(r"(^|;)(\s*)((?:(?:unsigned|signed|const|volatile)\s+)*[A-Za-z_]\w*\s*\**\s*lbl_[0-9A-F]{8}\s*\[\s*\]\s*;)")


INT_SLOT_DECL = re.compile(r"\bextern\s+(?:volatile\s+)?(?:s32|u32|int|unsigned\s+int|unsigned|signed\s+int|long|unsigned\s+long)\s+(lbl_[0-9A-F]{8})\s*;")
PTR_DECL_OF = r"\bextern\b[^;(]*\*\s*%s\b"


def int_slot_casts(lines, fixes):
    """P3: a pointer kept in an integer-declared global (`extern u32 lbl_X;`, a 32-bit Wii
    address) cast to a pointer `(T *)lbl_X`: C/C++ sign- or zero-extend the 32-bit value,
    which is not a host address (the fault-time rebase repaired it on every access) ->
    `(T *)fe9_i2p((u32)lbl_X)` (window pointer; small sentinels stay raw)."""
    text = "\n".join(lines)
    m = mask_text(text)
    names = set(INT_SLOT_DECL.findall(m))
    # every declaration of the name is an integer one (block-scope struct declarations of
    # the same symbol exist)
    def _all_int(n):
        for d in re.finditer(r"\bextern\b([^;(]*?)\b%s\b" % n, m):
            t = d.group(1)
            if "," in t:
                t = t.split(",")[0]
            if not re.fullmatch(r"\s*(?:volatile\s+)?(?:s32|u32|int|unsigned\s+int|unsigned|signed\s+int|long|unsigned\s+long)\s*", t):
                return False
        return True
    names = {n for n in names if not re.search(PTR_DECL_OF % n, m) and _all_int(n)}
    if not names:
        return
    rx = re.compile(r"\(\s*((?:const\s+|volatile\s+)*[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*\s*\*+)\s*\)\s*(%s)\b(?!\s*(?:\[|\(|=[^=]|\+\+|--|\.|->))" % "|".join(sorted(names)))
    edits = []
    for mm in rx.finditer(m):
        if mm.group(1).split()[0] in ("return", "sizeof"):
            continue
        edits.append((mm.start(2), mm.end(2), "fe9_i2p((u32)%s)" % mm.group(2)))
    if edits:
        lines[:] = apply_edits(text, edits).split("\n")
        fixes["int-slot"] += len(edits)


LIBM_NAMES = "sin|cos|tan|asin|acos|atan|atan2|sinh|cosh|tanh|exp|log|log10|pow|sqrt|fabs|floor|ceil|fmod"
LIBM_DECL_HINT = re.compile(r"\b(%s)\s*\(" % LIBM_NAMES)
LIBM_DECL = re.compile(r"(?<![\w.>])((?:extern\s+)?)(f32|f64|float|double)(\s+(?:%s)\s*)\(([^;{}()]*)\)(?=\s*;)" % LIBM_NAMES)


def prepass(lines, fixes):
    """text rewrites that need no diagnostics: `asm` on function declarations (no body) is
    dropped; MWCC address placement `T x : 0xCC010000;` loses the address (as AT_ADDRESS
    does on the host); C tentative definitions of game data without a size `char lbl_X[];`
    (C++ rejects them) become `extern` declarations (the object is generated data)."""
    hwarr = {}  # hw-address arrays: name -> (element type, address, element size)
    for i, l in enumerate(lines):
        # P3: double-precision libm functions declared with float parameters or result
        # (`f64 sin(f32);`): the host passes s0 / reads s0 while libm uses d0 (sin of 0).
        # Every scalar float parameter and a float result become double (the call converts).
        if "(" in l and LIBM_DECL_HINT.search(l):
            def _lm(mm):
                ps = mm.group(4)
                if ps.strip() in ("", "void"):
                    return mm.group(0)
                parts = ps.split(",")
                out = []
                for x in parts:
                    if "*" not in x and re.search(r"\b(f32|float)\b", x):
                        x = re.sub(r"\b(f32|float)\b", "double", x)
                    out.append(x)
                ret = mm.group(2)
                if ret in ("f32", "float"):
                    ret = "double"
                new = mm.group(1) + ret + mm.group(3) + "(" + ",".join(out) + ")"
                if new != mm.group(0):
                    fixes["libm-double"] += 1
                return new
            lines[i] = LIBM_DECL.sub(_lm, l)
            l = lines[i]
        # `extern u8 a[], b[], *c;` -> one declaration per name (the alias fixer renames single
        # declarations that conflict with a header)
        if "extern" in l and "," in l and "lbl_" in l and "(" not in l:
            ml = mask_line(l)
            mm = re.match(r"^(\s*)extern\s+((?:(?:const|volatile|unsigned|signed|struct)\s+)*[A-Za-z_]\w*)\s+([^;]*);(.*)$", ml)
            if mm and "," in mm.group(3) and not mm.group(4).strip() and "=" not in mm.group(3):
                parts = [x.strip() for x in mm.group(3).split(",")]
                if all(re.fullmatch(r"\**\s*[A-Za-z_]\w*\s*(\[[^\]]*\])*", x) for x in parts):
                    lines[i] = mm.group(1) + " ".join("extern %s %s;" % (mm.group(2), x) for x in parts)
                    fixes["split-extern"] += 1
                    l = lines[i]
        if "[]" in l and "lbl_" in l:
            ml = mask_line(l)
            for mm in reversed(list(TENTATIVE_ARR.finditer(ml))):
                if re.search(r"\b(static|typedef)\b", ml[:mm.end()]):
                    continue
                k = mm.start(3)
                lines[i] = lines[i][:k] + "extern " + lines[i][k:]
                fixes["tentative-extern"] += 1
        # port-late: the GXRegs_8036A30C[-0x2000] idiom (an MWCC placement at 0xCC010000, see
        # hw-address below) names the write-gather pipe: literal pipe stores, so that the
        # wgpipe-call rewrite below turns them into calls (a store fault per vertex component
        # took the C19 / C20 base particle draw fn_80125388 to ~13 frames a second)
        if hwarr and "[" in l:
            for nm, (ety, base, esz) in hwarr.items():
                if nm not in l:
                    continue
                def _hw(mm, ety=ety, base=base, esz=esz):
                    if (base + int(mm.group(3).replace(" ", ""), 0) * esz) & 0xFFFFFFFF != 0xCC008000:
                        return mm.group(0)
                    return "*(volatile %s *)0xCC008000" % (mm.group(2) or ety)
                n1 = re.sub(r"(\*\s*\(\s*volatile\s+([\w ]+?)\s*\*\s*\)\s*&\s*)?\b%s\s*\[\s*(-?\s*(?:0x[0-9A-Fa-f]+|\d+))\s*\]" % nm,
                            _hw, l)
                if n1 != l:
                    lines[i] = l = n1
                    fixes["hw-wgpipe"] += 1
        # stores to the write-gather pipe through a non-volatile pointer (`*(f32 *)0xCC008000 = x;`):
        # MWCC emits every store, clang keeps only the last of a run -> volatile (P4)
        if "0xCC008000" in l or "0xcc008000" in l:
            n2 = re.sub(r"\*\s*\(\s*(?!volatile)((?:unsigned |signed )?(?:u8|s8|u16|s16|u32|s32|f32|char|short|int|float))\s*\*\s*\)\s*(0x[Cc][Cc]008000)",
                        r"*(volatile \1 *)\2", l)
            if n2 != l:
                lines[i] = l = n2
                fixes["wgpipe-volatile"] += 1
            # P4 (perf): `*(volatile T *)0xCC008000 = e;` -> fe9_wgp_<lane>(e); (fe9/wgpipe.h)
            # instead of a store fault per vertex component
            n3 = WGP_STORE.sub(lambda mm: "fe9_wgp_%s(%s);" % (WGP_LANE[mm.group(1).strip()], mm.group(2)), l)
            if n3 != l:
                lines[i] = l = n3
                fixes["wgpipe-call"] += 1
        if "asm" in l:
            m = ASM_DECL.match(mask_line(l))
            if m:
                lines[i] = l[:m.end(1)] + "   " + l[m.end(1) + 3:]
                fixes["asm-decl"] += 1
        if ":" in l and "0x" in l:
            ml = mask_line(l)
            m = AT_ADDR.search(ml)
            if m and not re.match(r"\s*(case|default)\b", ml):
                # port-late: hardware registers (0xCC00xxxx: the GX pipe through the
                # GXRegs_8036A30C[-0x2000] idiom of ~50 fepor units, GXWGFifo, EXI / DI regs)
                # become a macro for the address itself; as a host variable the vertex data of
                # those draws went into a host global (FIFO desync / 0 bytes per vertex)
                hw = HW_DECL.match(l)
                if hw and int(hw.group(5), 16) >= 0xCC000000:
                    q, ty, nm, dim = hw.group(1), hw.group(2).strip(), hw.group(3), hw.group(4) or ""
                    cast = "%s%s (*)%s" % (q or "", ty, dim) if dim else "%s%s *" % (q or "", ty)
                    lines[i] = "#define %s (*(%s)0x%s)" % (nm, cast, hw.group(5))
                    if not dim and hw.group(5).upper() == "CC008000" and "WGPipe" in ty:
                        # the write-gather pipe object (`GXWGFifo.f32 = x`): the lanes of
                        # fe9_wgpipe (fe9/wgpipe.h) call the GX layer instead of a store fault
                        # per component (the sprite renderer fn_80009008: ~300k faults a second
                        # on Linux)
                        lines[i] = ('#ifdef __cplusplus\n#include "fe9/wgpipe.h"\n#define %s fe9_wgpipe\n#else\n%s\n#endif'
                                    % (nm, lines[i]))
                    fixes["hw-address"] += 1
                    esz = {"f32": 4, "float": 4, "u32": 4, "s32": 4, "int": 4, "u16": 2, "s16": 2,
                           "u8": 1, "s8": 1}.get(ty)
                    if dim and esz:
                        hwarr[nm] = (ty, int(hw.group(5), 16), esz)
                    continue
                lines[i] = l[:m.start(2)] + " " * len(m.group(2)) + l[m.end(2):]
                fixes["at-address"] += 1


# ---------------------------------------------------------------------------------------
# definition index: the prototype of every game function definition (all sources), reduced
# to types every TU knows (builtin scalars; any data pointer -> void *).

SCALAR = {"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned",
          "s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "f32", "f64", "BOOL", "bool",
          "const", "volatile", "vu8", "vu16", "vu32", "vs8", "vs16", "vs32", "vf32", "size_t",
          "register"}
C_KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "do", "else"}
DEF_RX = re.compile(r"(?:^|[;}])\s*(?:extern\s*\"\s*\"\s*)?((?:[A-Za-z_]\w*[\s*]+)+?)\**\s*\b([A-Za-z_]\w*)\s*\(((?:[^;{}()]|\((?:[^;{}()]|\([^;{}()]*\))*\))*)\)\s*\{", re.M)
LIBC = {  # prototypes of the C library functions the game declares unprototyped
    "strcmp": ("int", "const char *, const char *"), "strncmp": ("int", "const char *, const char *, unsigned long"),
    "strlen": ("unsigned long", "const char *"), "strcpy": ("char *", "char *, const char *"),
    "strcat": ("char *", "char *, const char *"), "memcpy": ("void *", "void *, const void *, unsigned long"),
    "memset": ("void *", "void *, int, unsigned long"), "memcmp": ("int", "const void *, const void *, unsigned long"),
    # MWCC runtime (port/dol-extra/os_min.cpp, os_dol.cpp)
    "__destroy_arr": ("void", "void *, void *, u32, u32"),
    "__construct_array": ("void", "void *, void *, void *, u32, u32"),
    "__construct_new_array": ("void *", "void *, void *, void *, u32, u32"),
    "__register_global_object": ("void", "void *, void *, void *"),
    "__copy": ("void *", "void *, void *, u32"),
    "__div2i": ("s64", "s64, s64"), "__mod2i": ("s64", "s64, s64"),
    "__div2u": ("u64", "u64, u64"), "__mod2u": ("u64", "u64, u64"),
    "strncpy": ("char *", "char *, const char *, unsigned long"), "strchr": ("char *", "const char *, int"),
    "strrchr": ("char *", "const char *, int"), "strncmp2": ("int", "const char *, const char *, unsigned long"),
    "memmove": ("void *", "void *, const void *, unsigned long"),
    # Dolphin MTX (matrix typedefs are arrays: the SDK prototypes do not reduce)
    "PSMTXConcat": ("void", "void *, void *, void *"), "PSMTXIdentity": ("void", "void *"),
    "PSMTXCopy": ("void", "void *, void *"), "PSMTXMultVec": ("void", "void *, void *, void *"),
    "PSMTXMultVecSR": ("void", "void *, void *, void *"), "PSMTX44Copy": ("void", "void *, void *"),
    "PSMTXInverse": ("u32", "void *, void *"), "PSMTXTrans": ("void", "void *, f32, f32, f32"),
    "PSMTXScale": ("void", "void *, f32, f32, f32"), "PSMTXRotRad": ("void", "void *, s8, f32"),
    "PSVECScale": ("void", "void *, void *, f32"), "PSVECAdd": ("void", "void *, void *, void *"),
    "PSVECSubtract": ("void", "void *, void *, void *"), "PSVECNormalize": ("void", "void *, void *"),
    "C_QUATMtx": ("void", "void *, void *"), "PSQUATMultiply": ("void", "void *, void *, void *"),
    "C_QUATSlerp": ("void", "void *, void *, void *, f32"), "PSMTXQuat": ("void", "void *, void *"),
    "C_MTXQuat": ("void", "void *, void *"), "PSQUATNormalize": ("void", "void *, void *"),
    "PSMTXTranspose": ("void", "void *, void *"), "PSMTXInvXpose": ("u32", "void *, void *"),
    "PSMTXReorder": ("void", "void *, void *"), "PSMTXMultVecArray": ("void", "void *, void *, void *, u32"),
    "PSMTXROMultVecArray": ("void", "void *, void *, void *, u32"), "PSMTX44Concat": ("void", "void *, void *, void *"),
    "PSMTX44MultVec": ("void", "void *, void *, void *"), "C_MTXLookAt": ("void", "void *, void *, void *, void *"),
    # libm (m2c drafts pass extra register arguments, `atan(x, f2)`: proto-lenient)
    "sin": ("f64", "f64"), "cos": ("f64", "f64"), "tan": ("f64", "f64"), "atan": ("f64", "f64"),
    "asin": ("f64", "f64"), "acos": ("f64", "f64"), "sqrt": ("f64", "f64"), "atan2": ("f64", "f64, f64"),
    "C_MTXPerspective": ("void", "void *, f32, f32, f32, f32"), "C_MTXOrtho": ("void", "void *, f32, f32, f32, f32, f32, f32"),
}


def reduce_type(t, is_ret=False):
    """C type text -> host stand-in ('void *', scalar text) or None"""
    t = re.sub(r"\b(static|inline|extern|register)\b", " ", t).strip()
    if "[" in t or "*" in t or (not is_ret and t.endswith("&") and "&&" not in t):
        return "void *"   # (a C++ reference parameter is a pointer in the ABI)
    words = t.split()
    if not words or not all(w in SCALAR for w in words):
        return None
    return " ".join(w for w in words if w not in ("volatile", "register", "const"))


def reduce_params(params):
    params = params.strip()
    if params in ("", "void"):
        return "void"
    out = []
    parts, d, a = [], 0, 0
    for k, ch in enumerate(params):   # split at top-level commas (function-pointer parameters)
        if ch == "(":
            d += 1
        elif ch == ")":
            d -= 1
        elif ch == "," and d == 0:
            parts.append(params[a:k])
            a = k + 1
    parts.append(params[a:])
    for p in parts:
        p = p.strip()
        if p == "...":
            out.append("...")
            continue
        if re.search(r"\(\s*\*", p):   # function pointer -> void *
            out.append("void *")
            continue
        p = re.sub(r"\[[^\]]*\]\s*$", "[]", p)
        # drop the parameter name
        m = re.match(r"(.*?)(\b[A-Za-z_]\w*)?(\s*\[\])?$", p)
        typ = p
        if m and m.group(2) and m.group(1).strip() and m.group(2) not in SCALAR:
            typ = m.group(1) + (" *" if m.group(3) else "")
        r = reduce_type(typ)
        if r is None:
            return None
        out.append(r)
    return ", ".join(out)


_DEFS = None


PC_IF = re.compile(r"^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$")


def pc_view(text):
    """the text the host compiler sees of `#if TARGET_PC` / `#if !TARGET_PC` blocks: the other
    branch blanked (lines kept). Other conditionals are left as they are. A definition written
    twice (`#if TARGET_PC` pointer form, `#else` MWCC by-value form: fn_8004A864, the list
    iterators fn_8017D52C / fn_80193C3C / fn_801C1824 / fn_8013BA08) is read once, as the host
    builds it (round 25: def_index had them as disagreeing definitions, '?')."""
    if "TARGET_PC" not in text:
        return text
    out = []
    stack = []   # per open #if: (kind, keep_now); kind 'pc' / '!pc' / 'other'
    def live():
        return all(k for _t, k in stack)
    for l in text.split("\n"):
        m = PC_IF.match(l)
        if m:
            d, rest = m.group(1), m.group(2).strip()
            rest = re.sub(r"/\*.*?\*/|//.*$", "", rest).strip()
            if d in ("if", "ifdef", "ifndef"):
                if d == "if" and re.fullmatch(r"TARGET_PC|defined\s*\(?\s*TARGET_PC\s*\)?", rest) or \
                        d == "ifdef" and rest == "TARGET_PC":
                    stack.append(("pc", True))
                elif d == "if" and re.fullmatch(r"!\s*TARGET_PC|!\s*defined\s*\(?\s*TARGET_PC\s*\)?", rest) or \
                        d == "ifndef" and rest == "TARGET_PC":
                    stack.append(("!pc", False))
                else:
                    stack.append(("other", True))
                out.append(l if live() or stack[-1][0] != "other" else "")
                continue
            if d == "elif" and stack:
                t, k = stack[-1]
                if t in ("pc", "!pc"):
                    stack[-1] = ("pcdone" if t == "pc" else "!pc-elif", t == "!pc")
                out.append("")
                continue
            if d == "else" and stack:
                t, k = stack[-1]
                if t == "pc":
                    stack[-1] = ("pc", False)
                elif t == "!pc":
                    stack[-1] = ("!pc", True)
                out.append(l if t not in ("pc", "!pc") else "")
                continue
            if d == "endif" and stack:
                t, _k = stack.pop()
                out.append(l if t == "other" else "")
                continue
        out.append(l if live() else "")
    return "\n".join(out)


def pc_blank_dead(text, m):
    """m (a mask of text, same length) with the lines the host compiler does not see (pc_view)
    blanked"""
    if "TARGET_PC" not in text:
        return m
    out, pos = [], 0
    for o, v in zip(text.split("\n"), pc_view(text).split("\n")):
        seg = m[pos:pos + len(o)]
        out.append(seg if v or not o.strip() else " " * len(o))
        pos += len(o) + 1
    return "\n".join(out)


def def_index():
    """name -> (ret, params) when all definitions agree, else None"""
    global _DEFS
    if _DEFS is not None:
        return _DEFS
    cache = os.path.join(OUT, "defs.tsv")
    files = glob.glob(os.path.join(ROOT, "src", "fepor", "**", "*.c"), recursive=True) + \
        glob.glob(os.path.join(ROOT, "src", "game", "**", "*.c"), recursive=True)
    allfiles = files
    files = [f for f in files if "/wip/" not in f]
    # P3: definitions in the game's C++ files (`extern "C" T fn_X(...) {`, gamemain.cpp's
    # plain ones): fn_ names only, used where no .c file defines the function
    cppfiles = [f for f in glob.glob(os.path.join(ROOT, "src", "game", "**", "*.cpp"), recursive=True) +
                glob.glob(os.path.join(ROOT, "src", "fepor", "**", "*.cpp"), recursive=True) if "/wip/" not in f]
    newest = max(os.path.getmtime(f) for f in allfiles + cppfiles + [os.path.abspath(__file__)])
    vcache = os.path.join(OUT, "defs_variants.tsv")
    if os.path.exists(cache) and os.path.getmtime(cache) >= newest and os.path.exists(vcache):
        _DEFS = {}
        for l in open(cache):
            n, r, p = l.rstrip("\n").split("\t")
            _DEFS[n] = None if r == "?" else (r, p)
        return _DEFS
    seen = collections.defaultdict(set)
    seenw = collections.defaultdict(set)   # P3: wip/ drafts, fallback for functions only they define
    for f in allfiles:
        raw_t = pc_view(open(f, errors="replace").read())
        if "K&R" in raw_t or re.search(r"\)\s*\n\s*(?:s8|u8|s16|u16|s32|u32|int|char|short|f32)\b[^;{}()]*;\s*\n\s*\{", raw_t):
            raw_t = kr_convert(raw_t)
        m = mask_text(raw_t)
        tgt = seenw if "/wip/" in f else seen
        for d in DEF_RX.finditer(m):
            name = d.group(2)
            if name in C_KEYWORDS:
                continue
            rt = d.group(1) + ("*" if "*" in m[d.start(2) - 3:d.start(2)] else "")
            if re.search(r"\b(typedef|struct|union|enum|class|return|else)\b", rt):
                continue
            ret = reduce_type(rt, True)
            params = reduce_params(d.group(3))
            tgt[name].add((ret, params) if ret and params else None)
    seenx = collections.defaultdict(set)
    for f in cppfiles:
        m = mask_text(pc_view(open(f, errors="replace").read()))
        for d in DEF_RX.finditer(m):
            name = d.group(2)
            if not re.match(r"fn_[0-9A-F]{8}$", name) or name in seen:
                continue
            rt = d.group(1) + ("*" if "*" in m[d.start(2) - 3:d.start(2)] else "")
            if re.search(r"\b(typedef|struct|union|enum|class|return|else)\b", rt):
                continue
            ret = reduce_type(rt, True)
            params = reduce_params(d.group(3))
            seenx[name].add((ret, params) if ret and params else None)
    for n, v in seenx.items():
        seen[n] = v
    _DEFS = {n: (list(v)[0] if len(v) == 1 else None) for n, v in seen.items()}
    os.makedirs(OUT, exist_ok=True)
    with open(vcache + ".tmp%d" % os.getpid(), "w") as fh:
        for n, v in sorted(list(seen.items()) + [(n, v) for n, v in seenw.items() if n not in seen]):
            if len(v) > 1 or n not in seen:
                for x in sorted(v, key=lambda t: (t is None, t or ("", ""))):
                    if x:
                        fh.write("%s\t%s\t%s\n" % (n, x[0], x[1]))
    os.replace(vcache + ".tmp%d" % os.getpid(), vcache)
    with open(cache + ".tmp%d" % os.getpid(), "w") as fh:
        for n, v in sorted(_DEFS.items()):
            fh.write("%s\t%s\t%s\n" % (n, v[0] if v else "?", v[1] if v else "?"))
    os.replace(cache + ".tmp%d" % os.getpid(), cache)
    return _DEFS


def proto_of(name):
    name = re.sub(r"__h\d+$", "", name)
    if name in LIBC:
        # parameters as void * (game code passes u8 * / s8 * strings)
        r, ps = LIBC[name]
        return r, re.sub(r"\bchar \*", "void *", ps)
    r = def_index().get(name)
    if r is None and name not in def_index():
        r = sdk_index().get(name)
    return r


_VARIANTS = None


def def_variants(name):
    """the different reduced prototypes of a function whose definitions disagree"""
    global _VARIANTS
    if _VARIANTS is None:
        def_index()
        _VARIANTS = collections.defaultdict(list)
        f = os.path.join(OUT, "defs_variants.tsv")
        if os.path.exists(f):
            for l in open(f):
                n, r, ps = l.rstrip("\n").split("\t")
                _VARIANTS[n].append((r, ps))
    return _VARIANTS.get(re.sub(r"__h\d+$", "", name), [])


_SDK = None


def sdk_index():
    """P3: prototypes of the SDK functions (include/dolphin/**/*.h), reduced like the game
    definitions; SDK enum / integer typedef names count as int"""
    global _SDK
    if _SDK is not None:
        return _SDK
    files = glob.glob(os.path.join(ROOT, "include", "dolphin", "**", "*.h"), recursive=True) + \
        glob.glob(os.path.join(ROOT, "include", "p2", "Dolphin", "*.h"))
    texts = [mask_text(open(f, errors="replace").read()) for f in files]
    ints, fptrs = set(), set()
    for m in texts:
        for e in re.finditer(r"typedef\s+enum\b[^{;]*\{[^}]*\}\s*(\w+)\s*;", m):
            ints.add(e.group(1))
        for e in re.finditer(r"typedef\s+((?:unsigned\s+|signed\s+)?\w+)\s+(\w+)\s*;", m):
            if all(w in SCALAR for w in e.group(1).split()):
                ints.add(e.group(2))
        for e in re.finditer(r"typedef[^;()]*\(\s*\*\s*(\w+)\s*\)\s*\(", m):
            fptrs.add(e.group(1))
    seen = collections.defaultdict(set)
    rx = re.compile(r"(?:^|[;}])\s*((?:[A-Za-z_]\w*[\s*]+)+?)\**\s*\b([A-Za-z_]\w*)\s*\(([^;{}()]*)\)\s*;", re.M)
    for m in texts:
        for d in rx.finditer(m):
            name = d.group(2)
            rt = d.group(1) + ("*" if "*" in m[d.start(2) - 3:d.start(2)] else "")
            if re.search(r"\b(typedef|struct|union|enum|return|else|define)\b", rt):
                continue
            def red(t):
                t = re.sub(r"\b(%s)\b" % "|".join(sorted(fptrs)) if fptrs else r"(?!x)x", "void *", t)
                t2 = " ".join("s32" if w in ints else w for w in re.sub(r"\b(extern|static|inline)\b", " ", t).split())
                return t2
            ret = reduce_type(red(rt), True)
            ps = d.group(3)
            params = reduce_params(", ".join(red(x) for x in ps.split(","))) if ps.strip() not in ("", "void") else "void"
            seen[name].add((ret, params) if ret and params else None)
    _SDK = {n: list(v)[0] for n, v in seen.items() if len(v) == 1 and None not in v}
    return _SDK


_SYMS = None


def data_decl(name):
    """P3: type for an undeclared data symbol from symbols.txt (size / dtk data hint)"""
    global _SYMS
    if _SYMS is None:
        _SYMS = {}
        f = os.path.join(ROOT, "config", "GFEE01", "symbols.txt")
        for l in open(f):
            m = re.match(r"(\w+) = \.(\w+):0x[0-9A-F]+; // type:object size:0x([0-9A-F]+)(.*)", l)
            if m:
                _SYMS[m.group(1)] = (int(m.group(3), 16), m.group(4))
    e = _SYMS.get(name)
    if not e:
        return None
    size, rest = e
    if "data:float" in rest and size == 4:
        return "f32 %s" % name
    if "data:double" in rest and size == 8:
        return "f64 %s" % name
    if size == 1 and "data:byte" in rest:
        return "u8 %s" % name
    if size == 2 and "data:2byte" in rest:
        return "u16 %s" % name
    if size == 4 and "data:4byte" in rest:
        return "s32 %s" % name
    return "u8 %s[]" % name


def kind_of(t):
    t = t.strip()
    if "*" in t:
        return "P"
    if t == "void":
        return "V"
    if re.search(r"\b(float|double|f32|f64)\b", t):
        return "F"
    return "I"


def n_params(params):
    params = params.strip()
    return 0 if params in ("", "void") else len(params.split(","))


def lenient_params(params):
    """`void *, s32` -> `void * = 0, s32 = 0, ...`: accepts calls with any number of
    arguments (fewer: the missing ones are 0; more: the extra ones go to the variadic area,
    which the callee never reads). Named parameters keep the normal calling convention."""
    params = params.strip()
    ps = [] if params in ("", "void") else [p.strip() for p in params.split(",")]
    return ", ".join(["%s = 0" % p for p in ps] + ["..."])


WIDE_DECL = re.compile(r"\b(fn_[0-9A-F]{8})(__h\d+)?\s*\(([^;{}()]*)\)\s*(?:__asm__\s*\([^;]*\))?\s*;")
_WIDE = None


def wide_defs():
    """functions whose definition passes arguments on the stack (more than 8 integer-class or
    8 floating-point parameters) -> their reduced parameter list"""
    global _WIDE
    if _WIDE is None:
        _WIDE = {}
        for n, v in def_index().items():
            if not v or v[1] in ("void", "") or "..." in v[1]:
                continue
            ps = [x.strip() for x in v[1].split(",")]
            nf = sum(1 for x in ps if x in ("f32", "f64", "float", "double"))
            if len(ps) - nf > 8 or nf > 8:
                _WIDE[n] = ps
    return _WIDE


def fix_stack_args(lines):
    """Apple arm64 packs stack arguments by their size (a u8 takes 1 byte, a pointer 8): a
    declaration whose types for the stack-passed parameters (integer-class 9+, floating 9+)
    differ from the definition's puts those arguments at other offsets than the callee reads.
    Those parameters of every declaration get the definition's types (the fix rounds add the
    casts calls then need)."""
    wide = wide_defs()
    if not wide:
        return 0
    n = 0
    for i, l in enumerate(lines):
        if "fn_" not in l:
            continue
        ml = mask_line(l)
        for dm in reversed(list(WIDE_DECL.finditer(ml))):
            ps_def = wide.get(dm.group(1))
            if not ps_def:
                continue
            head = ml[:dm.start()].rstrip()
            # a declaration: a type right before the name (not `x = f(...)`, `return f(...)`)
            if not re.search(r"(?:\b[A-Za-z_]\w*|\*)$", head) or re.search(r"\b(return|else|case)$", head):
                continue
            raw = l[dm.start(3):dm.end(3)]
            parts = [x.strip() for x in raw.split(",")]
            if len(parts) != len(ps_def) or any(not x for x in parts):
                continue
            red = []
            for x in parts:
                r = reduce_params(x)
                red.append(r)
            if any(r in ("void", None) for r in red) or not all(
                    re.match(r"^(?:(?:const|volatile|unsigned|signed|struct)\s+)*[A-Za-z_]\w*[\s*]*\w*$", x) for x in parts):
                continue   # a call with expressions, not a declaration
            ni = nf = 0
            new = list(parts)
            changed = False
            for k, (pd, pr) in enumerate(zip(ps_def, red)):
                fl = pd in ("f32", "f64", "float", "double")
                idx = nf if fl else ni
                if fl:
                    nf += 1
                else:
                    ni += 1
                if idx >= 8 and pr != pd:
                    new[k] = pd
                    changed = True
            if changed:
                lines[i] = l[:dm.start(3)] + ", ".join(new) + l[dm.end(3):]
                l = lines[i]
                n += 1
    return n


def fix_unproto(T, src, diags, cregion, report):
    """C++: a C declaration `T f();` (no prototype in C, no parameters in C++) that is called
    with arguments -> the parameter list of f's definition (all definitions in the sources
    agree; data pointers as void *). The declared return type stays."""
    groups = []
    done = set()
    for i, d in enumerate(diags):
        if d[3] != "error" or not re.match(r"too many arguments to function call, expected 0|no matching function for call to", d[4]):
            continue
        note = diags[i + 1] if i + 1 < len(diags) and diags[i + 1][3] == "note" else None
        if not note or note[0] != src:
            continue
        mm = re.match(r"'(%s)' declared here" % IDENT, note[4])
        rq = re.match(r"candidate function not viable: requires 0 arguments, but (\d+) (?:was|were) provided", note[4])
        if rq:
            p1 = T.pos(note[1], note[2])
            mm = re.match(IDENT, T.m[p1:p1 + 80]) if p1 is not None else None
            d = d[:4] + ("have %s" % rq.group(1),) + d[5:]
        if not mm:
            continue
        name = mm.group(1) if mm.groups() else mm.group(0)
        if name in done:
            continue
        p = T.pos(note[1], note[2])
        info = decl_info(T, p, name) if p is not None else None
        if not info or not info["func"] or info["defn"] or not cregion[note[1] - 1]:
            report.append(("unproto-skip", name, note[1], "not a C declaration"))
            continue
        o = T.m.index("(", p)
        if T.m[o + 1:info["end_decl"] - 1].strip():
            continue
        pr = proto_of(name)
        if not pr and def_variants(name):
            have0 = re.search(r"have (\d+)", d[4])
            k0 = int(have0.group(1)) if have0 else -1
            vs = [v for v in def_variants(name) if "..." not in v[1]]
            same = [v for v in vs if n_params(v[1]) == k0]
            pr = same[0] if same else (vs[0] if vs else None)
            if pr:
                report.append(("proto-variant", name, note[1], "definitions disagree: (%s)" % pr[1]))
        if not pr:
            report.append(("unproto-skip", name, note[1], "no unique definition"))
            continue
        ret_decl = T.m[info["stmt"]:p]
        if kind_of(ret_decl) != kind_of(pr[0]) and pr[0] != "void" and kind_of(ret_decl) != "V" and \
                not (kind_of(ret_decl) in "IP" and kind_of(pr[0]) in "IP"):
            report.append(("unproto-skip", name, note[1], "return kind differs"))
            continue
        if "..." in pr[1]:
            report.append(("unproto-skip", name, note[1], "variadic"))
            continue
        have = re.search(r"have (\d+)", d[4])
        params = lenient_params(pr[1])   # other calls of the same declaration may differ
        if not have or int(have.group(1)) != n_params(pr[1]):
            # P3: m2c calls with one argument too many or too few (MWCC passed whatever the
            # registers held): the definition's parameters with default 0 and a trailing
            # `...`, so every arity compiles; the callee reads its named parameters as before
            params = lenient_params(pr[1])
            report.append(("proto-lenient", name, note[1], "unprototyped, call arity differs: (%s)" % params))
        else:
            report.append(("proto", name, note[1], "unprototyped: (%s)" % pr[1]))
        done.add(name)
        groups.append(("unproto", [(o + 1, info["end_decl"] - 1, params)]))
    return groups


def fix_undeclared(T, src, diags, cregion, report):
    """C++: a call to an undeclared function (C: implicit declaration) -> a block-scope
    declaration with the definition's prototype at the start of the enclosing function,
    bound to the C symbol (asm label)."""
    groups = []
    done = set()
    for d in diags:
        if d[3] != "error" or d[0] != src:
            continue
        mm = re.match(r"use of undeclared identifier '(%s)'" % IDENT, d[4])
        if not mm:
            continue
        name = mm.group(1)
        p = T.pos(d[1], d[2])
        if p is None or not T.m.startswith(name, p):
            continue
        q = p + len(name)
        while q < len(T.m) and T.m[q].isspace():
            q += 1
        if q >= len(T.m) or T.m[q] != "(":
            dd = data_decl(name) if re.fullmatch(r"lbl_[0-9A-F]{8}", name) else None
            o = T.block_scope(p)
            while o is not None and T.parent.get(o) is not None and T.kind.get(T.parent[o]) in ("func", "block"):
                o = T.parent[o]
            if not dd or o is None:
                report.append(("undeclared-skip", name, d[1], "not a call"))
                continue
            if (o, name) in done:
                continue
            done.add((o, name))
            # P3: data symbol never declared in the file: its symbols.txt size / data hint
            report.append(("decl-data", name, d[1], "undeclared data: extern %s" % dd))
            groups.append(("undeclared", [(o + 1, o + 1, ' extern %s __asm__(HTU_SYM("%s"));' % (dd, name))]))
            continue
        label = ""
        pr = proto_of(name)
        if not cregion[d[1] - 1]:
            if not re.fullmatch(r"fn_[0-9A-F]{8}", name) and not (pr and (name in sdk_index() or name in LIBC)):
                report.append(("undeclared-skip", name, d[1], "C++ region"))
                continue
            label = ' __asm__(HTU_SYM("%s"))' % name  # the game's C symbol
        args = call_args(T, p)
        nargs = 0 if args is None or (len(args) == 1 and args[0][0] >= args[0][1]) else len(args)
        if not pr and def_variants(name):
            # P3: definitions disagree: the one with the call's arity, else the first (lenient)
            vs = def_variants(name)
            same = [v for v in vs if "..." not in v[1] and n_params(v[1]) == nargs]
            pr = same[0] if same else (vs[0][0], lenient_params(vs[0][1]) if "..." not in vs[0][1] else vs[0][1])
            report.append(("proto-variant", name, d[1], "definitions disagree: (%s)" % pr[1]))
        if pr and "..." not in pr[1] and nargs != n_params(pr[1]):
            if nargs == 0:
                pr = (pr[0], "")  # called without arguments (as the C code does)
            else:
                # P3: lenient prototype (defaults + `...`, see fix_unproto)
                report.append(("proto-lenient", name, d[1], "call arity differs from the definition"))
                pr = (pr[0], lenient_params(pr[1]))
        if not pr and re.fullmatch(r"fn_[0-9A-F]{8}", name):
            # P3: no C definition anywhere (the function is a generated stub on the host): a
            # declaration that accepts the call; fix it when the function gets C
            pr = ("long", "...")
            report.append(("proto-generic", name, d[1], "no C definition: long %s(...)" % name))
        if not pr:
            report.append(("undeclared-skip", name, d[1], "no unique definition"))
            continue
        # outermost function body
        o = T.block_scope(p)
        while o is not None and T.parent.get(o) is not None and T.kind.get(T.parent[o]) in ("func", "block"):
            o = T.parent[o]
        if o is None or (o, name) in done:
            continue
        done.add((o, name))
        report.append(("proto", name, d[1], "undeclared: %s %s(%s)" % (pr[0], name, pr[1])))
        # declared with another type elsewhere in the TU (C++ checks block-scope function
        # declarations against each other): a renamed alias of the same symbol in this body
        if re.search(r"\b%s\s*\(" % re.escape(name), T.m[:o]) or re.search(r"\b%s\s*\(" % re.escape(name), T.m[T.close.get(o, len(T.m)):]):
            alias = "%s__u%d" % (name, d[1])
            edits = [(o + 1, o + 1, ' %s %s(%s) __asm__(HTU_SYM("%s"));' % (pr[0], alias, pr[1], name))]
            end = T.close.get(o, len(T.m))
            for cm in re.finditer(r"\b%s(?=\s*\()" % re.escape(name), T.m[o:end]):
                edits.append((o + cm.start(), o + cm.end(), alias))
            groups.append(("undeclared", edits))
        else:
            groups.append(("undeclared", [(o + 1, o + 1, ' %s %s(%s)%s;' % (pr[0], name, pr[1], label))]))
    return groups


def fix_void_var(T, src, diags, cregion, report):
    """C++: `extern void x;` (C allows it, only &x is used) -> `extern char x[];` and every
    `&x` in its scope -> `((void *)x)` (the same address, the same type as before)."""
    groups = []
    for d in diags:
        if d[3] != "error" or d[0] != src or d[4] != "variable has incomplete type 'void'":
            continue
        p = T.pos(d[1], d[2])
        mm = re.match(IDENT, T.m[p:p + 80]) if p is not None else None
        if not mm:
            continue
        name = mm.group(0)
        st = T.stmt_start(p)
        km = re.fullmatch(r"(\s*extern\s+)(void)(\s+)", T.m[st:p])
        if not km:
            continue
        edits = [(st + km.start(2), st + km.end(2), "char"), (p + len(name), p + len(name), "[]")]
        blk = T.block_scope(p)
        end = T.close.get(blk, len(T.m)) if blk is not None else len(T.m)
        for m2 in re.finditer(r"(?<!&)&\s*%s\b" % re.escape(name), T.m[p:end]):
            a = p + m2.start()
            edits.append((a, a + len(m2.group(0)), "((void *)%s)" % name))
        groups.append(("extern-void", edits))
    return groups


def fix_anon_cast(T, src, diags, cregion, report):
    """C++: an unnamed struct defined inside a cast or sizeof -> a block-scope typedef at the
    start of the function (same members), used by name."""
    groups = []
    for d in diags:
        if d[3] != "error" or d[0] != src or "cannot be defined in a type specifier" not in d[4]:
            continue
        p = T.pos(d[1], d[2])
        if p is None:
            continue
        mm = re.compile(r"(struct|union)\s*\{").match(T.m, p)
        if not mm:
            continue
        o = mm.end() - 1
        c = T.close.get(o)
        if c is None or "\n" in T.text[p:c + 1]:
            continue
        body = T.text[p:c + 1]
        f = T.block_scope(p)
        while f is not None and T.parent.get(f) is not None and T.kind.get(T.parent[f]) in ("func", "block"):
            f = T.parent[f]
        if f is None:
            continue
        nm = "htu_anon_%d_%d" % (d[1], d[2])
        groups.append(("anon-cast", [(f + 1, f + 1, " typedef %s %s;" % (body, nm)), (p, c + 1, nm)]))
    return groups




# ---------------------------------------------------------------------------------------
# P3: 32-bit pointer slots (docs/port/P3_BOOT.md 2). Raw-offset code addresses GameCube-layout
# objects: `*(T **)(p + 0x18)` is a 4-byte slot on the console, 8 bytes on the host (a store
# clobbers the next field). Host rewrite of the TU (sources unchanged), RD's cptr.py /
# m2cptr.py as a pass of this tool:
#   read   *(T **)(E)          -> ((T *)fe9_p32(*(uint32_t *)(E)))
#   write  *(T **)(E) = v;     -> *(uint32_t *)(E) = fe9_c32((const void *)(v));
#   M2C_FIELD(e, T **, off)    -> the same, through *(T **)((s8 *)(e) + (off))
# Reading 4 bytes of an 8-byte host pointer gives its low half, which under the identity
# model is the pointer's 32-bit game value, so the read side is right for both layouts.
# Left alone: compound assignments, ++/--, address-of, chained assignments, postfix use.
# Applied after the fix loop; edits that break the compile are dropped (bisection).

SLOT_CAST = re.compile(r'\*\s*\(\s*((?:const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+)*'
                       r'[A-Za-z_]\w*(?:\s*(?:const\s*|volatile\s*)?\*){2,}\s*'
                       r'|[A-Za-z_][\w\s\*]*\(\s*\*\s*\*\s*\)\s*\([^()]*\)\s*)\)')
M2C_SLOT = re.compile(r'\bM2C_FIELD\s*\(')
UNARY_BEFORE = set("=([{},;:?!&|^~+-*/%<>")
COMPOUND = re.compile(r'\s*(\+\+|--|\+=|-=|\*=|/=|%=|&=|\|=|\^=|<<=|>>=)')


def slot_pointee(ty):
    t = ty.strip()
    if re.search(r'\(\s*\*\s*\*\s*\)', t):
        return re.sub(r'\(\s*\*\s*\*\s*\)', '(*)', t, count=1)
    return re.sub(r'\*\s*$', '', t).rstrip()


def _match_paren(m, i):
    d = 0
    for j in range(i, len(m)):
        if m[j] == "(":
            d += 1
        elif m[j] == ")":
            d -= 1
            if d == 0:
                return j
    return None


def _split_args(m, a, b):
    out, d, s = [], 0, a
    for k in range(a, b):
        if m[k] in "([{":
            d += 1
        elif m[k] in ")]}":
            d -= 1
        elif m[k] == "," and d == 0:
            out.append((s, k))
            s = k + 1
    out.append((s, b))
    return out


def expand_m2c_slots(text):
    """M2C_FIELD(e, T**, off) -> (*(T**)((s8 *)(e) + (off))) (the macro's own expansion)"""
    m = mask_text(text)
    edits = []
    for mm in M2C_SLOT.finditer(m):
        o = mm.end() - 1
        c = _match_paren(m, o)
        if c is None:
            continue
        args = _split_args(m, o + 1, c)
        if len(args) != 3:
            continue
        ty = text[args[1][0]:args[1][1]].strip()
        if ty.count("*") < 2 or "\n" in ty or SEP in ty:
            continue
        e = text[args[0][0]:args[0][1]]
        off = text[args[2][0]:args[2][1]]
        # a whole-statement store `M2C_FIELD(...) = v;` loses the outer parentheses, so the
        # slot32 pass sees the assignment
        k = mm.start() - 1
        while k >= 0 and m[k] in " \t\n" + SEP:
            k -= 1
        nx = c + 1
        while nx < len(m) and m[nx] in " \t":
            nx += 1
        store = (k < 0 or m[k] in ";{})" or re.search(r"\belse$", m[:k + 1]) is not None) and m[nx:nx + 1] == "=" and m[nx + 1:nx + 2] != "="
        fmt = "*(%s)((s8 *)(%s) + (%s))" if store else "(*(%s)((s8 *)(%s) + (%s)))"
        edits.append((mm.start(), c + 1, fmt % (ty, e, off)))
    return apply_edits(text, edits) if edits else text


def _unary_ctx(m, s):
    """is the `*` at s a unary operator (not a multiplication)?"""
    k = s - 1
    while k >= 0 and m[k] in " \t\n" + SEP:
        k -= 1
    if k < 0:
        return True
    c = m[k]
    if c == "&":
        k2 = k - 1
        while k2 >= 0 and m[k2] in " \t\n" + SEP:
            k2 -= 1
        if k2 >= 0 and m[k2] == "&":
            return True          # &&
        if k2 < 0 or m[k2] in UNARY_BEFORE:
            return None          # address-of: leave
        return True              # binary &
    if c in UNARY_BEFORE:
        return True
    if c == ")":                 # a cast `(u8 *)*(T **)x` (not `(a) * (T **)x`)
        d, j = 0, k
        while j >= 0:
            if m[j] == ")":
                d += 1
            elif m[j] == "(":
                d -= 1
                if d == 0:
                    break
            j -= 1
        inner = m[j + 1:k] if j >= 0 else ""
        return bool(re.fullmatch(r"\s*(?:(?:const|volatile|unsigned|signed|struct)\s+)*[A-Za-z_]\w*[\s\*]*", inner)) and "*" in inner or \
            bool(re.fullmatch(r"\s*(?:u8|s8|u16|s16|u32|s32|f32|f64|int|char|void|long|short)\s*", inner))
    w = re.search(r"([A-Za-z_]\w*)$", m[:k + 1])
    return bool(w and w.group(1) in ("return", "case", "else", "do"))


def _operand(m, i):
    while i < len(m) and m[i] in " \t":
        i += 1
    if i < len(m) and m[i] == "(":
        c = _match_paren(m, i)
        if c is None:
            return None
        end = c + 1
    else:
        mm = re.compile(r"[A-Za-z_]\w*").match(m, i)
        if not mm:
            return None
        end = mm.end()
    rest = m[end:end + 3].lstrip()
    if rest[:1] in ("[", "(", ".") or rest.startswith("->"):
        return None
    return i, end


def slot32_rewrite(text, m=None, counts=None):
    """-> (new text, [(start, end, replacement)] edits on `text`)"""
    if m is None:
        m = mask_text(text)
    edits = []
    pos = 0
    for mm in SLOT_CAST.finditer(m):
        s = mm.start()
        if s < pos:
            continue
        u = _unary_ctx(m, s)
        if not u:
            continue
        op = _operand(m, mm.end())
        if not op:
            continue
        a, b = op
        ty = text[mm.start(1):mm.end(1)]
        if "\n" in ty or SEP in ty:
            continue
        pt = slot_pointee(ty)
        inner = slot32_rewrite(text[a:b], m[a:b], counts)[0]
        if COMPOUND.match(m, b):
            continue
        nx = b
        while nx < len(m) and m[nx] in " \t":
            nx += 1
        if nx < len(m) and m[nx] == "=" and m[nx + 1:nx + 2] != "=":
            # write: whole statement `*(T **)(E) = v;`
            k = s - 1
            while k >= 0 and m[k] in " \t\n" + SEP:
                k -= 1
            stmt_start = k < 0 or m[k] in ";{}" or re.search(r"\belse$", m[:k + 1]) or re.search(r"[;{}]\s*\w+\s*:$", m[max(0, k - 80):k + 1])
            if not stmt_start and m[k] == ")":   # `if (c) *(T **)p = v;`
                d2, j2 = 0, k
                while j2 >= 0:
                    if m[j2] == ")":
                        d2 += 1
                    elif m[j2] == "(":
                        d2 -= 1
                        if d2 == 0:
                            break
                    j2 -= 1
                stmt_start = j2 > 0 and re.search(r"\b(if|while|for)\s*$", m[max(0, j2 - 12):j2]) is not None
            if not stmt_start:
                continue
            d, j = 0, nx + 1
            while j < len(m):
                ch = m[j]
                if ch in "([{":
                    d += 1
                elif ch in ")]}":
                    if d == 0:
                        break
                    d -= 1
                elif ch == ";" and d == 0:
                    break
                elif ch == "," and d == 0:
                    break
                j += 1
            if j >= len(m) or m[j] != ";":
                continue
            rhs = slot32_rewrite(text[nx + 1:j], m[nx + 1:j], counts)[0]
            rep = "*(uint32_t *)%s = fe9_c32((const void *)(%s))" % (
                inner if text[a:a + 1] == "(" else "(%s)" % inner, rhs)
            edits.append((s, j, rep))
            if counts is not None:
                counts["slot32-write"] += 1
            pos = j
        else:
            rep = "((%s)fe9_p32(*(uint32_t *)%s))" % (
                pt if pt.endswith("*") or "(*)" in pt else pt + " *", inner if text[a:a + 1] == "(" else "(%s)" % inner)
            edits.append((s, b, rep))
            if counts is not None:
                counts["slot32-read"] += 1
            pos = b
    return (apply_edits(text, edits) if edits else text), edits


PAREN_SLOT_CAST = re.compile(r'\*\s*\(\s*\(\s*((?:const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+)*'
                             r'[A-Za-z_]\w*(?:\s*(?:const\s*|volatile\s*)?\*){2,}\s*)\)')


def norm_paren_slot_casts(text):
    """`*((T **) E)` (m2c's fully parenthesised form, text_80099094) -> `*(T **)(E)`, the form
    slot32_rewrite matches: the same expression; untouched it read the 32-bit slot with an
    8-byte load (two adjacent pointers: fe9_p32_fail 0x803120c0803120d4, Chapter 1)"""
    for _ in range(8):
        m = mask_text(text)
        edits = []
        last = -1
        for mm in PAREN_SLOT_CAST.finditer(m):
            if mm.start() < last:
                continue
            outer = m.index("(", mm.start())
            close = _match_paren(m, outer)
            if close is None:
                continue
            a = mm.end()
            while a < close and m[a] in " \t\n":
                a += 1
            if a >= close:
                continue
            ty = text[mm.start(1):mm.end(1)]
            edits.append((mm.start(), close + 1, "*(%s)(%s)" % (ty.strip(), text[a:close])))
            last = close + 1
        if not edits:
            break
        text = apply_edits(text, edits)
    return text


def apply_slot32(lines, src, lang, fixes, report):
    """the slot rewrite on a TU that compiles; edits that break it are dropped (bisection)"""
    text = "\n".join(lines)
    base = expand_m2c_slots(text)
    # nested M2C_FIELD (vtable calls `M2C_FIELD(M2C_FIELD(o, s8 **, 4), T (**)(..), 0x58)`):
    # apply_edits skips the outer one while the inner overlaps it; repeat to a fixpoint
    for _ in range(4):
        nb = expand_m2c_slots(base)
        if nb == base:
            break
        base = nb
    base = norm_paren_slot_casts(base)
    counts = collections.Counter()
    _t, edits = slot32_rewrite(base, None, counts)
    if not edits:
        return lines
    good = []
    todo = [edits]
    while todo:
        es = todo.pop(0)
        cand = apply_edits(base, good + es).split("\n")
        ok, _d = compile_tu(cand, src, lang, False)
        if ok:
            good += es
            continue
        if len(es) > 1:
            h = len(es) // 2
            todo = [es[:h], es[h:]] + todo
        else:
            report.append(("slot32-skip", "", 0, base[es[0][0]:es[0][1]][:60].replace("\n", " ")))
    if not good:
        return lines
    out = apply_edits(base, good)
    # P4: a raw vtable call `((R (*)(A))(*(void ***)o)[N])(..)` reads the 32-bit vptr after
    # the slot rewrite but still indexes 8-byte entries: the GameCube vtable has 32-bit code
    # addresses (fn_80163228, the Outfit screen)
    out = VT_INDEX_CALL.sub(lambda mm: "%s(fe9_wii2fn(((uint32_t *)fe9_p32(*(uint32_t *)(%s)))[%s])))" % (
        mm.group(1), mm.group(2), mm.group(3)), out)
    new = out.split("\n")
    fixes["slot32"] += len(good)
    # pointer-to-pointer slots: `((T **)fe9_p32(*(uint32_t *)E))` reads a game array of 32-bit
    # pointers; dereferenced or indexed it still loaded 8 bytes. Element type ptr32<T> (4-byte
    # loads converting to T *, stores through fe9_c32); uses that need a real T ** (assigned
    # to a T ** variable, passed on) fail to compile and keep the old form (bisection)
    if lang == "c++":
        new = slot32_pp(new, src, lang, fixes, report)
    return new


SLOT32_PP = re.compile(r"\(\((?:const\s+)?((?:unsigned\s+|signed\s+|struct\s+)?[A-Za-z_]\w*)\s*\*\s*\*\)fe9_p32\(\*\(uint32_t \*\)")


def slot32_pp(lines, src, lang, fixes, report):
    base = "\n".join(lines)
    edits = []
    for m in SLOT32_PP.finditer(base):
        t = m.group(1)
        edits.append((m.start(), m.end(), "((ptr32<%s> *)fe9_p32(*(uint32_t *)" % t))
    if not edits:
        return lines
    good = []
    todo = [edits]
    while todo:
        es = todo.pop(0)
        cand = apply_edits(base, good + es).split("\n")
        ok, _d = compile_tu(cand, src, lang, False)
        if ok:
            good += es
            continue
        if len(es) > 1:
            h = len(es) // 2
            todo = [es[:h], es[h:]] + todo
    if not good:
        return lines
    fixes["slot32-pp"] += len(good)
    return apply_edits(base, good).split("\n")


VT_INDEX_CALL = re.compile(r"(\(\s*[A-Za-z_][\w\s\*]*\(\s*\*\s*\)\s*\([^()]*\)\s*\))"
                           r"\(\(\(void \*\*\)fe9_p32\(\*\(uint32_t \*\)\(([A-Za-z_]\w*)\)\)\)\)\[(\d+)\]\)")


# ---------------------------------------------------------------------------------------
# P3: GameCube layout for the plain structs a C++ TU defines (RD wstruct.py as a host pass):
# pointer members become 32-bit slots, `T *a;` -> `ptr32<T> a;` (fe9/endian.h: converts
# to and from T*, so member uses compile unchanged), function pointers `R (*f)(A)` ->
# `ptr32<R (A)> f`. Then the struct has the console's size and offsets, which the raw-offset
# code of other functions (and the slot32 pass) assumes. Only TU-local definitions (headers
# are shared with C TUs), only C++ TUs; structs whose conversion breaks the compile are
# left as they are (bisection).

WS_HEAD = re.compile(r"\b(struct|union)\s*([A-Za-z_]\w*)?\s*\{")
WS_PTR = re.compile(r"^\s*((?:(?:const|volatile|unsigned|signed|struct|union|enum)\s+)*[A-Za-z_]\w*"
                    r"(?:\s+(?:const|volatile))?)\s*((?:\*\s*(?:const\s*|volatile\s*)?)+)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)$", re.S)
WS_FPTR = re.compile(r"^\s*((?:(?:const|volatile|unsigned|signed|struct)\s+)*[A-Za-z_][\w\s\*]*?)\s*\(\s*\*\s*([A-Za-z_]\w*)\s*\)\s*(\([^()]*\))\s*$", re.S)


def wstruct_groups(text, m=None):
    """-> [(struct name, [(start, end, replacement)])]"""
    if m is None:
        m = mask_text(text)
    out = []
    for hm in WS_HEAD.finditer(m):
        o = hm.end() - 1
        # skip `struct X {` that is a class with bases or inside a template/cast
        c = None
        d = 0
        for j in range(o, len(m)):
            if m[j] == "{":
                d += 1
            elif m[j] == "}":
                d -= 1
                if d == 0:
                    c = j
                    break
        if c is None:
            continue
        body = m[o + 1:c]
        if re.search(r"\b(virtual|operator|template|public|private|protected)\b", body):
            continue
        edits = []
        bad = False
        # members at depth 0 of this body
        d, s0 = 0, o + 1
        for j in range(o + 1, c + 1):
            ch = m[j] if j < c else ";"
            if ch in "{(":
                d += 1
            elif ch in "})":
                d -= 1
            elif ch == ";" and d == 0:
                seg = m[s0:j]
                a = s0
                s0 = j + 1
                if "{" in seg or "}" in seg:
                    continue      # nested struct body: converted on its own
                if "*" not in seg:
                    continue
                if re.search(r"\b(static|typedef|friend|using)\b|[=:]", seg):
                    continue
                if "(" in seg:
                    fm = WS_FPTR.match(seg)
                    if not fm:
                        if re.search(r"\(\s*\*", seg):
                            bad = True
                        continue      # a method declaration
                    rep = "ptr32<%s %s> %s" % (text[a + fm.start(1):a + fm.end(1)].strip(), text[a + fm.start(3):a + fm.end(3)],
                                                text[a + fm.start(2):a + fm.end(2)])
                    edits.append((a, j, rep + "\n" * text[a:j].count("\n")))
                    continue
                rep = _ws_ptr_decls(text, seg, a)
                if rep is not None:
                    edits.append((a, j, rep + "\n" * text[a:j].count("\n")))
        if edits and not bad:
            out.append((hm.group(2) or "anon@%d" % hm.start(), edits))
    return out


BF_SIZES = {"u8": 8, "s8": 8, "char": 8, "unsigned char": 8, "signed char": 8, "u16": 16, "s16": 16,
            "short": 16, "unsigned short": 16, "signed short": 16, "u32": 32, "s32": 32, "int": 32,
            "unsigned int": 32, "signed int": 32, "unsigned": 32, "signed": 32, "BOOL": 32,
            "long": 32, "unsigned long": 32, "u64": 64, "s64": 64, "unsigned long long": 64}
BF_KW = {"unsigned", "signed", "int", "char", "short", "long", "const", "volatile"}


def _bf_member(seg):
    """masked member segment -> [(type, name or '', width)] if it declares only bit-fields,
    [] if no bit-field, None if it has bit-fields this pass does not understand"""
    if not re.search(r"(?<!:):(?!:)", seg):
        return []
    if re.search(r"[{}()\[\]=]|::", seg):
        return None if re.search(r"(?<!:):(?!:)\s*\d", seg) else []
    parts = seg.split(",")
    out = []
    typ = None
    for k, part in enumerate(parts):
        m = re.match(r"^\s*([A-Za-z_][\w\s]*?)?\s*:\s*(\d+)\s*$", part, re.S)
        if not m:
            return None
        words = (m.group(1) or "").split()
        if k == 0:
            if words and words[-1] not in BF_KW and len(words) >= 2:
                name, words = words[-1], words[:-1]
            else:
                name = ""
            typ = " ".join(w for w in words if w not in ("const", "volatile"))
            if typ not in BF_SIZES:
                return None
        else:
            if len(words) > 1:
                return None
            name = words[0] if words else ""
        out.append((typ, name, int(m.group(2))))
    return out


BITFIX_SKIPS = []   # (struct, reason) left alone by bitfix_groups (tools/port/bitfix_skips.py)


def bitfix_groups(text, m=None):
    """P3: MWCC allocates bit-fields from the most significant bit of their storage unit,
    clang from the least significant one. Every run of bit-fields of one storage type is
    redeclared unit by unit in reverse order (same bits of the unit's value as MWCC; a partial
    unit gets an unnamed filler in its low bits). Structs where a partial unit is followed by
    another member (MWCC could pack it into the free bytes) and unions are left alone.
    -> [("bitfix:" + struct name, [(start, end, replacement)])]"""
    if m is None:
        m = mask_text(text)
    out = []
    for hm in WS_HEAD.finditer(m):
        o = hm.end() - 1
        c, d = None, 0
        for j in range(o, len(m)):
            if m[j] == "{":
                d += 1
            elif m[j] == "}":
                d -= 1
                if d == 0:
                    c = j
                    break
        if c is None or ":" not in m[o:c]:
            continue
        # members at depth 0: (start, end, [(type, name, width)] / [] / None)
        mems = []
        d, s0 = 0, o + 1
        for j in range(o + 1, c + 1):
            ch = m[j] if j < c else ";"
            if ch in "{(":
                d += 1
            elif ch in "})":
                d -= 1
            elif ch == ";" and d == 0:
                seg = m[s0:j]
                if seg.strip():
                    mems.append((s0, j, _bf_member(seg) if "{" not in seg else []))
                s0 = j + 1
        if not any(x[2] for x in mems):
            continue
        name = hm.group(2) or "anon@%d" % hm.start()
        if any(x[2] is None for x in mems) or hm.group(1) == "union":
            BITFIX_SKIPS.append((name, "union" if hm.group(1) == "union" else "unparsed member"))
            continue
        # runs of consecutive bit-field members
        edits, bad = [], False
        k = 0
        while k < len(mems) and not bad:
            if not mems[k][2]:
                k += 1
                continue
            k0 = k
            fields = []
            while k < len(mems) and mems[k][2]:
                fields += mems[k][2]
                k += 1
            last = k >= len(mems)
            units, cur = [], None
            for f in fields:
                sz = BF_SIZES[f[0]]
                if f[2] == 0:
                    if cur:
                        units.append(cur)
                    cur = None
                    units.append({"t": f[0], "f": [f], "bits": sz, "zero": True})
                    continue
                if cur is None or BF_SIZES[cur["t"]] != sz or cur["bits"] + f[2] > sz:
                    if cur:
                        units.append(cur)
                    cur = {"t": f[0], "f": [], "bits": 0}
                cur["f"].append(f)
                cur["bits"] += f[2]
            if cur:
                units.append(cur)
            for ui, u in enumerate(units):
                full = u["bits"] == BF_SIZES[u["t"]]
                nxt = units[ui + 1] if ui + 1 < len(units) else None
                # (a partial unit whose used bytes fill it: nothing fits in the rest)
                if not full and (u["bits"] + 7) // 8 * 8 < BF_SIZES[u["t"]] and not (nxt is None and last) and not (nxt and BF_SIZES[nxt["t"]] == BF_SIZES[u["t"]] and not nxt.get("zero")):
                    bad = True
            if bad:
                break
            decls = []
            for u in units:
                if u.get("zero"):
                    decls.append("%s : 0" % u["t"])
                    continue
                if u["bits"] < BF_SIZES[u["t"]]:
                    decls.append("%s : %d" % (u["t"], BF_SIZES[u["t"]] - u["bits"]))
                decls += ["%s %s : %d" % (t, n, w) for t, n, w in reversed(u["f"])]
            a, b = mems[k0][0], mems[k - 1][1]
            rep = "; ".join(decls)
            if rep != text[a:b]:
                edits.append((a, b, " " + rep + "\n" * text[a:b].count("\n")))
        if bad:
            BITFIX_SKIPS.append((name, "partial unit followed by another member"))
        if edits and not bad:
            out.append(("bitfix:" + name, edits))
    return out


def _ws_ptr_decls(text, seg, a):
    """`T *a, *b` / `T *a[N]` member declaration (masked segment seg at text offset a, without
    the `;`) -> its GameCube-layout form (`ptr32<T> a; ptr32<T> b`), or None"""
    parts = seg.split(",")
    pm = WS_PTR.match(parts[0])
    if not pm:
        return None
    base = text[a + pm.start(1):a + pm.end(1)].strip()
    decls = []
    first = True
    for p in parts:
        if first:
            stars, name, dims = pm.group(2), pm.group(3), pm.group(4)
            first = False
        else:
            qm = re.match(r"^\s*((?:\*\s*(?:const\s*|volatile\s*)?)*)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)$", p, re.S)
            if not qm:
                return None
            stars, name, dims = qm.group(1), qm.group(2), qm.group(3)
        n = stars.count("*")
        stars_txt = re.sub(r"\s+", "", stars)
        if n == 0:
            decls.append("%s %s%s" % (base, name, dims.strip()))
        else:
            # `T **p`: both levels are 32-bit in game memory -> ptr32<ptr32<T>>
            lv = [x.replace("volatile", "") for x in re.split(r"\*", stars_txt)][:-1]   # const qualifiers per level
            inner = base + (lv[0].replace("const", " const ") if lv else "")
            for q in lv[1:]:
                inner = "ptr32<%s>%s" % (inner.strip(), q.replace("const", " const "))
            decls.append("ptr32<%s> %s%s" % (inner.strip(), name, re.sub(r"\s+", "", dims)))
    return "; ".join(decls)


# `extern "C" T *lbl_X;` too (exact C++ units; the mask blanks the string: `" "`)
WD_EXTERN = re.compile(r"\bextern\s+(?:\"\s*\"\s+)?((?:(?:const|volatile|unsigned|signed|struct|union)\s+)*[A-Za-z_]\w*(?:\s+const)?)\s*([^;{}]*);")
WD_DECL = re.compile(r"^\s*((?:\*\s*(?:const\s*)?)*)\s*(lbl_[0-9A-F]{8}(?:__h\d+)?)\s*((?:\[[^\]]*\]\s*)*)(\s*__asm__\s*\(.*\))?\s*$", re.S)


WD_FPTR = re.compile(r"\bextern\s+((?:(?:const|volatile|unsigned|signed|struct)\s+)*[A-Za-z_][\w\s\*]*?)\s*\(\s*\*\s*(lbl_[0-9A-F]{8}(?:__h\d+)?)\s*((?:\[[^\]]*\]\s*)*)\)\s*(\([^()]*\))\s*(__asm__\s*\([^;]*\))?\s*;")


def wdecl_groups(text, m=None):
    """P3: `extern T *lbl_X[...]` / `extern T *lbl_X` (game data: generated in the window in
    the GameCube layout, 4-byte pointer slots) -> `extern ptr32<T> lbl_X...`; function
    pointers `extern R (*lbl_X)(A);` -> `extern ptr32<R (A)> lbl_X;`"""
    if m is None:
        m = mask_text(text)
    out = []
    for fm in WD_FPTR.finditer(m):
        g = lambda k: text[fm.start(k):fm.end(k)] if fm.group(k) else ""
        rep = "extern ptr32<%s %s> %s%s%s;" % (g(1).strip(), g(4), g(2), g(3).strip(), (" " + g(5)) if g(5) else "")
        out.append(("wdecl:" + fm.group(2), [(fm.start(), fm.end(), rep + "\n" * text[fm.start():fm.end()].count("\n"))]))
    for mm in WD_EXTERN.finditer(m):
        if "*" not in mm.group(2) or "lbl_" not in mm.group(2):
            continue
        base = text[mm.start(1):mm.end(1)]
        if base.strip() in ("C",):
            continue
        a = mm.start(2)
        rest_m = m[a:mm.end(2)]
        # split declarators at top-level commas
        parts, d, s0 = [], 0, 0
        for k, ch in enumerate(rest_m):
            if ch in "([":
                d += 1
            elif ch in ")]":
                d -= 1
            elif ch == "," and d == 0:
                parts.append((s0, k))
                s0 = k + 1
        parts.append((s0, len(rest_m)))
        decls = []
        conv = 0
        ok = True
        for p0, p1 in parts:
            seg = text[a + p0:a + p1]
            dm = WD_DECL.match(m[a + p0:a + p1])
            if not dm:
                ok = False
                break
            stars = re.sub(r"\s+", "", seg[dm.start(1):dm.end(1)])
            name, dims = dm.group(2), seg[dm.start(3):dm.end(3)]
            label = (" " + seg[dm.start(4):dm.end(4)].strip()) if dm.group(4) else ""
            if stars:
                decls.append(("ptr32<%s%s>" % (base, stars[:-1]), name, dims, label))
                conv += 1
            else:
                decls.append((base, name, dims, label))
        if not ok or not conv:
            continue
        lk = 'extern "C" ' if m[mm.start(0):mm.start(1)].count('"') else "extern "
        rep = " ".join("%s%s %s%s%s;" % ((lk,) + d) for d in decls)
        rep = rep[:-1]   # the statement's own `;` stays
        nl = text[mm.start(0):mm.end(0) - 1].count("\n")
        out.append(("wdecl:" + decls[0][1], [(mm.start(0), mm.end(0) - 1, rep + "\n" * nl)]))
    # every declaration of one name converts together (C++ checks redeclarations)
    merged = collections.OrderedDict()
    for n, g in out:
        merged.setdefault(n, []).extend(g)
    return list(merged.items())


# ---------------------------------------------------------------------------------------
# P3: pointer-to-pointer types in function bodies (RD slotfix.py as a host pass). Code that
# walks GameCube objects through `T **` (`cur = (void **)*arg0; cur[1]`) reads 8-byte slots;
# per function definition every `T **` (parameters, locals, casts) becomes `ptr32<T> *`, a
# pointer to 32-bit slots, together with the TU's other declarations of that function. A
# function whose conversion breaks the compile keeps its types (bisection).

# `T * volatile *` too (the volatile drops: it only steers MWCC's codegen; fn_801B0C70 read
# the forge's 32-bit name slot as an 8-byte pointer)
DP_TYPE = re.compile(r"((?:(?:const|volatile|unsigned|signed|struct|union)\s+)*[A-Za-z_]\w*)(\s*)\*\s*(?:volatile\s*)?\*(?!\s*\*)")
DP_SKIP_T = {"return", "else", "case", "sizeof", "goto", "do"}


def dptr_groups(text, m=None, pp=False):
    """pp: the fallback form `pp32<T>` (fe9/endian.h: converts to and from T **, so calls with
    T ** parameters / results still compile) for declarations only (casts stay T **)"""
    if m is None:
        m = mask_text(text)
    out = []
    for d in DEF_RX.finditer(m):
        name = d.group(2)
        if name in C_KEYWORDS:
            continue
        o = d.end() - 1                     # the body's `{`
        dd, c = 0, None
        for j in range(o, len(m)):
            if m[j] == "{":
                dd += 1
            elif m[j] == "}":
                dd -= 1
                if dd == 0:
                    c = j
                    break
        if c is None:
            continue
        span_a = d.start(2)
        seg = m[span_a:c]
        if "**" not in seg.replace(" ", "") and not re.search(r"\*\s+\*|\*\s*volatile\s*\*", seg):
            continue
        edits = []
        # struct / union / class bodies inside the function: their `T **` members are the
        # wstruct pass's (ptr32<ptr32<T>>, GameCube layout); `ptr32<T> *` would be an 8-byte member
        sbodies = []
        for sm in re.finditer(r"\b(?:struct|union|class)\b[^;{}()]*\{", m[span_a:c]):
            q = span_a + sm.end() - 1
            ddd = 0
            for j in range(q, c):
                if m[j] == "{":
                    ddd += 1
                elif m[j] == "}":
                    ddd -= 1
                    if ddd == 0:
                        sbodies.append((q, j))
                        break
        def scan(a, b):
            for tm in DP_TYPE.finditer(m, a, b):
                if any(sa < tm.start() < sb for sa, sb in sbodies):
                    continue
                t = tm.group(1).split()[-1]
                if t in DP_SKIP_T or t in C_KEYWORDS:
                    continue
                if not re.match(r"\s*[A-Za-z_),]", m[tm.end():tm.end() + 8]):
                    continue            # `a * *(T *)p`: a product, not a type
                pre = m[max(0, tm.start() - 200):tm.start()].rstrip()
                pw = re.search(r"([A-Za-z_]\w*)$", pre)
                if pre[-1:] and pre[-1:] not in ";{}(,:" and not (
                        pw and pw.group(1) in ("extern", "static", "register", "const", "volatile", "inline")):
                    continue            # `x = a * *p` and the like
                fm = re.match(r"\s*(fn_[0-9A-F]{8})(?:__h\d+)?\s*\(", m[tm.end():tm.end() + 80])
                if fm and not os.environ.get("HTU_NO_I32RET"):
                    df = def_index().get(fm.group(1))
                    if df and df[0] in I32R_INT:
                        continue        # the i32ret pass converts this prototype
                if pp and re.match(r"\s*[A-Za-z_]\w*\s*\(", m[tm.end():tm.end() + 80]):
                    continue            # a block-scope prototype's return type (other declarations)
                if pp:
                    before = m[max(0, tm.start() - 40):tm.start()].rstrip()
                    after = m[tm.end():tm.end() + 40].lstrip()
                    if before.endswith("(") and after.startswith(")"):
                        continue        # a cast
                    edits.append((tm.start(), tm.end(), "pp32<%s> " % text[tm.start(1):tm.end(1)]))
                    continue
                if pw and pw.group(1) == "extern" and re.match(r"\s*lbl_[0-9A-F]{8}(?:__h\d+)?\s*(?:[;\[]|__asm__)", m[tm.end():tm.end() + 40]):
                    # block-scope `extern T **lbl_X;`: the global itself is a 4-byte slot in
                    # game memory (`ptr32<T> *lbl_X` would be an 8-byte host pointer)
                    edits.append((tm.start(), tm.end(), "ptr32<ptr32<%s>> " % text[tm.start(1):tm.end(1)]))
                    continue
                edits.append((tm.start(), tm.end(), "ptr32<%s> *" % text[tm.start(1):tm.end(1)]))
        scan(span_a, c)
        if not edits:
            continue
        # the TU's other declarations of this function (parameter lists only)
        for pm in re.finditer(r"\b%s\s*\(" % re.escape(name), m):
            if span_a <= pm.start() < c:
                continue
            q = pm.end() - 1
            dd, e = 0, None
            for j in range(q, min(len(m), q + 2000)):
                if m[j] == "(":
                    dd += 1
                elif m[j] == ")":
                    dd -= 1
                    if dd == 0:
                        e = j
                        break
            if e is None:
                continue
            after = m[e + 1:e + 40].lstrip()
            if not after.startswith((";", "__asm__")) and not after.startswith("{"):
                continue          # a call
            scan(q, e)
        out.append(("dptr:" + name, edits))
    if pp:
        out = [("dptrpp:" + n[5:], g) for n, g in out]
    return out


# P3: functions defined returning a 32-bit integer (a Wii address) but declared returning a
# pointer in the caller's TU: the result arrived as a raw 32-bit value in x0 (callers that only
# dereference it survived through the fault rebase, comparisons with window pointers failed).
# Every declaration of such a name in the TU returns i32ret<T> (fe9/endian.h: converts with
# fe9_i2p); per name, bisection.
I32R_DECL = re.compile(r"((?:const\s+|struct\s+|unsigned\s+|signed\s+)*[A-Za-z_]\w*)(\s*\*\s*(?:\*\s*)?)(fn_[0-9A-F]{8})((?:__h\d+)?)\s*\(([^;{}()]*)\)\s*(?:__asm__\s*\([^;{}]*\)\s*)?;")
I32R_INT = {"s32", "u32", "int", "unsigned int"}


def i32ret_groups(text, m=None):
    if m is None:
        m = mask_text(text)
    defined = set(mm.group(2) for mm in DEF_RX.finditer(m))
    groups = collections.OrderedDict()
    for dm in I32R_DECL.finditer(m):
        name = dm.group(3)
        if name in defined:
            continue
        pre = m[max(0, dm.start() - 200):dm.start()].rstrip()
        if pre[-1:] and pre[-1:] not in ";{}" and not re.search(r"(extern|static|\"C\")$", pre):
            continue
        df = def_index().get(name)
        if not df or df[0] not in I32R_INT:
            continue
        base = text[dm.start(1):dm.end(1)].strip()
        if base in ("return", "else", "case", "goto"):
            continue
        two = dm.group(2).count("*") == 2
        groups.setdefault(name, []).append((dm.start(1), dm.end(2), "i32ret<%s%s> " % (base, " *" if two else "")))
    return [("i32ret:" + n, g) for n, g in groups.items()]


ABI_DECL = re.compile(r"(?:(?<=[;{}])|^)(\s*(?:extern\s+\"[ C]\"\s+)?)((?:const\s+|struct\s+|unsigned\s+|signed\s+)*[A-Za-z_]\w*)(\s*\**\s*)\b(fn_[0-9A-F]{8})\s*\(([^;{}()]*)\)\s*;", re.M)
ABI_SCALAR = {"void", "char", "short", "int", "long", "float", "double", "u8", "s8", "u16", "s16", "u32", "s32", "u64",
              "s64", "f32", "f64", "BOOL", "bool", "size_t", "uintptr_t", "M2C_UNK", "vu8", "vu16", "vu32", "OSTime"}


def _abi_struct_names(m):
    """struct / class type names a TU defines (typedef struct {..} X; struct X {..}; class X {..})"""
    out = set(re.findall(r"\b(?:struct|class|union)\s+([A-Za-z_]\w*)\s*(?::[^{;]*)?\{", m))
    for tm in re.finditer(r"\btypedef\s+(?:struct|union)\s*\w*\s*\{", m):
        d, j = 0, tm.end() - 1
        while j < len(m):
            if m[j] == "{":
                d += 1
            elif m[j] == "}":
                d -= 1
                if d == 0:
                    break
            j += 1
        nm = re.match(r"\}\s*([A-Za-z_]\w*)\s*;", m[j:j + 80])
        if nm:
            out.add(nm.group(1))
    return out


def _abi_params(ps):
    ps = ps.strip()
    if ps in ("", "void"):
        return []
    out, d, cur = [], 0, ""
    for ch in ps:
        if ch in "(<[":
            d += 1
        elif ch in ")>]":
            d -= 1
        if ch == "," and d == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    out.append(cur.strip())
    return out


def _abi_type(p):
    """parameter declaration -> its type without the name (None if not simple)"""
    p = re.sub(r"\s+", " ", p).strip()
    if "(" in p or "[" in p or p == "...":
        return None
    m = re.match(r"^(.*?[\s\*&])([A-Za-z_]\w*)$", p)
    if m and m.group(2) not in ("int", "char", "short", "long", "float", "double", "unsigned", "signed") and \
            re.search(r"[A-Za-z_]", m.group(1)) and not re.match(r"^\s*(const|volatile|struct|unsigned|signed)\s*$", m.group(1)):
        return m.group(1).strip()
    return p


ABI_BDECL = re.compile(r"(?:(?<=[;{}])|^)(\s*)((?:const\s+|struct\s+|unsigned\s+|signed\s+)*[A-Za-z_]\w*)(\s*\**\s*)\b(fn_[0-9A-F]{8}(?:__h\d+)?)\s*\(([^;{}()]*)\)\s*(__asm__\s*\(\s*HTU_SYM\(\s*\"[^\"]*\"\s*\)\s*\))?\s*;", re.M)


def abi_block_groups(text, m=None):
    """Round 25: abi_groups for block-scope declarations (`void fn_X(Color);` inside a function
    or inline helper; upstream's region files declare their callees there): the declaration
    becomes `R fn_X__abi(const S *, ..) __asm__(..); auto fn_X = [](S a0, ..) -> R { .. };`
    (a block-scope lambda stands for the static inline shim). Only the by-reference parameter
    case (no struct results)."""
    if m is None:
        m = mask_text(text)
    structs = _abi_struct_names(m)
    if not structs:
        return []
    out = []
    # brace depth outside extern "C" { } blocks (as abi_groups): > 0 inside a function body
    depth_at = []
    ext = []
    for i, ch in enumerate(m):
        if ch == "{":
            ext.append(bool(re.search(r'extern\s+"\s*"\s*$', m[max(0, i - 20):i]) or re.search(r'extern\s*"C"\s*$', text[max(0, i - 20):i])))
        elif ch == "}" and ext:
            ext.pop()
        depth_at.append(sum(1 for e in ext if not e))
    for dm in ABI_BDECL.finditer(m):
        if depth_at[dm.start(4)] == 0:
            continue
        name = dm.group(4)
        am = re.search(r'"(fn_[0-9A-F]{8})"', text[dm.start(6):dm.end(6)]) if dm.group(6) else None
        sym = am.group(1) if am else re.sub(r"__h\d+$", "", name)
        df = def_index().get(sym)
        if not df:
            continue
        dret, dps = df[0], _abi_params(df[1])
        ret = text[dm.start(2):dm.end(2)].strip()
        stars = dm.group(3).strip()
        ps = _abi_params(text[dm.start(5):dm.end(5)])
        if "..." in ps:
            continue
        rbase = ret.replace("struct ", "").replace("const ", "").strip()
        # struct result (abiscan round 16: fn_800DAA60 -> fn_800DAA94 String, fn_800E18B4 ->
        # fn_800E0398 SortIterator): the definition takes the result slot first (MWCC r3) and
        # returns void (or the slot); arguments past the definition's parameters are dropped
        # (on the console they sit in registers the callee never reads)
        sret = not stars and rbase in structs and rbase not in ABI_SCALAR
        if sret:
            if not (dps and "*" in dps[0] and (dret == "void" or dret.replace(" ", "").endswith("*"))
                    and 1 <= len(dps) <= len(ps) + 1):
                continue
            dps2 = dps[1:]
        else:
            if len(dps) != len(ps):
                continue
            dps2 = dps
        tys = [_abi_type(p) for p in ps]
        if any(t is None for t in tys):
            continue
        byref, parg = [], []
        for k, t in enumerate(tys):
            tb = t.replace("struct ", "").replace("const ", "").strip()
            byref.append(k < len(dps2) and tb in structs and "*" not in t and "&" not in t and "*" in dps2[k])
            parg.append(sret and k < len(dps2) and tb in PARG_INT and "*" in dps2[k])
        if not sret and not any(byref):
            continue
        args = ["fe9_a%d" % k for k in range(len(ps))]
        aparams = ["%s *" % ("const " + t if not t.startswith("const") else t) if byref[k] else ("fe9_parg" if parg[k] else t)
                   for k, t in enumerate(tys)]
        acall = ["&%s" % a if byref[k] else a for k, a in enumerate(args)]
        if sret:
            aparams, acall = aparams[:len(dps2)], acall[:len(dps2)]
        rt = ret + ((" " + stars) if stars else "")
        if sret:
            decl = "void %s__abi(%s) __asm__(HTU_SYM(\"%s\"));" % (name, ", ".join(["%s *" % rbase] + aparams), sym)
            # the callee constructs the result in the slot; the copy returned, the slot destroyed
            body = ("alignas(%s) unsigned char fe9_r[sizeof(%s)]; %s__abi((%s *)fe9_r%s); %s fe9_v = *(%s *)fe9_r; "
                    "((%s *)fe9_r)->~%s(); return fe9_v;" % (rbase, rbase, name, rbase, "".join(", " + a for a in acall),
                                                            rbase, rbase, rbase, rbase))
            lam = "static auto %s = [](%s) -> %s { %s };" % (name, ", ".join("%s %s" % (t, a) for t, a in zip(tys, args)), rbase, body)
        else:
            decl = "%s %s__abi(%s) __asm__(HTU_SYM(\"%s\"));" % (rt, name, ", ".join(aparams) or "void", sym)
            lam = "static auto %s = [](%s) -> %s { %s%s__abi(%s); };" % (
                name, ", ".join("%s %s" % (t, a) for t, a in zip(tys, args)), rt,
                "" if rt == "void" else "return ", name, ", ".join(acall))
        rep = text[dm.start(1):dm.end(1)] + decl + " " + lam + "\n" * text[dm.start(2):dm.end()].count("\n")
        out.append(("abi:" + name + "@" + str(dm.start()), [(dm.start(), dm.end(), rep)]))
    return out


def abi_groups(text, m=None):
    """P3: MWCC passes structs by reference and returns them through a hidden pointer in r3;
    arm64 passes / returns small structs in registers. A file-scope declaration `R f(S a, ..)`
    whose definition (src/, defs.tsv) takes a pointer for S, or returns void with one extra
    leading pointer parameter for R, becomes an inline shim around the real symbol:
    `void f__abi(const S *, ..) __asm__("_f"); static inline R f(S a0, ..) { ... }`."""
    if m is None:
        m = mask_text(text)
    structs = _abi_struct_names(m)
    if not structs:
        return []
    defined = set(mm.group(2) for mm in DEF_RX.finditer(m))
    out = []
    seen = set()
    # file scope only: braces outside extern "C" { } blocks
    depth_at = []
    d = 0
    ext = []
    i = 0
    while i < len(m):
        ch = m[i]
        if ch == "{":
            ext.append(bool(re.search(r'extern\s+"\s*"\s*$', m[max(0, i - 20):i]) or re.search(r'extern\s*"C"\s*$', text[max(0, i - 20):i])))
        elif ch == "}" and ext:
            ext.pop()
        depth_at.append(sum(1 for e in ext if not e))
        i += 1
    for dm in ABI_DECL.finditer(m):
        name = dm.group(4)
        if name in defined or name in seen or depth_at[dm.start(4)] != 0:
            continue
        df = def_index().get(name)
        if not df:
            continue
        dret, dps = df[0], _abi_params(df[1])
        ret = text[dm.start(2):dm.end(2)].strip()
        stars = dm.group(3).strip()
        ps = _abi_params(text[dm.start(5):dm.end(5)])
        tys = [_abi_type(p) for p in ps]
        if any(t is None for t in tys) or "..." in ps:
            continue
        rbase = ret.replace("struct ", "").replace("const ", "").strip()
        # (the definition may also return the result pointer, as MWCC leaves it in r3:
        # fn_8001C690 `void *(void *dst, void *src)` behind `Item8 fn_8001C690(Item8 *)`)
        sret = not stars and rbase in structs and rbase not in ABI_SCALAR and \
            (dret == "void" or dret.replace(" ", "").endswith("*")) and \
            len(dps) == len(ps) + 1 and "*" in dps[0]
        if not sret and len(dps) != len(ps):
            continue
        dps2 = dps[1:] if sret else dps
        byref = []
        for k, t in enumerate(tys):
            tb = t.replace("struct ", "").replace("const ", "").strip()
            byref.append(tb in structs and "*" not in t and "&" not in t and "*" in dps2[k])
        if not sret and not any(byref):
            continue
        seen.add(name)
        args = ["fe9_a%d" % k for k in range(len(ps))]
        aparams = ["%s *" % ("const " + t if not t.startswith("const") else t) if byref[k] else t for k, t in enumerate(tys)]
        acall = ["&%s" % a if byref[k] else a for k, a in enumerate(args)]
        if sret:
            aparams = ["%s *" % rbase] + aparams
        decl = "%s %s__abi(%s) __asm__(HTU_SYM(\"%s\"));" % ("void" if sret else ret + (" " + stars if stars else ""),
                                                           name, ", ".join(aparams) or "void", name)
        shim_params = ", ".join("%s %s" % (t, a) for t, a in zip(tys, args)) or "void"
        if sret:
            body = "alignas(%s) unsigned char fe9_r[sizeof(%s)]; %s__abi((%s *)fe9_r%s); return *(%s *)fe9_r;" % (
                rbase, rbase, name, rbase, "".join(", " + a for a in acall), rbase)
        else:
            body = "%s%s__abi(%s);" % ("" if ret == "void" and not stars else "return ", name, ", ".join(acall))
        rep = "%s%s static inline %s%s %s(%s) { %s }" % (text[dm.start(1):dm.end(1)], decl, ret, (" " + stars) if stars else "", name, shim_params, body)
        rep += "\n" * text[dm.start(2):dm.end()].count("\n")
        out.append(("abi:" + name, [(dm.start(), dm.end(), rep)]))
    return out


# monkey 9b (STALL fn_8013AD70 < fn_80191224): a prototype that declares a 32-bit integer
# parameter where the definition takes a pointer: the caller's value arrived as a raw 32-bit
# address in x0. Loads through it went through the fault rebase, but the callee's comparisons
# of pointers derived from it with window pointers failed (`end = &self->sentinel` never met
# the list's links: endless walk). Such parameters get the type fe9_parg (fe9/endian.h:
# converts game-memory values to window pointers, passed in the GPR like the pointer). File-
# and block-scope declarations, one group per declaration; applied last (HTU_NO_PARG=1: off).
PARG_DECL = re.compile(r"(?:(?<=[;{}])|^)(\s*(?:extern\s+\"[ C]\"\s+)?)((?:const\s+|struct\s+|unsigned\s+|signed\s+)*(?:i32ret<[^<>;{}]*>|[A-Za-z_]\w*))(\s*\**\s*)\b(fn_[0-9A-F]{8}(?:__h\d+)?)\s*\(((?:[^;{}()]|\((?:[^;{}()]|\([^;{}()]*\))*\))*)\)\s*(__asm__\s*\(\s*HTU_SYM\(\s*\"[^\"]*\"\s*\)\s*\))?\s*;", re.M)
PARG_INT = {"s32", "u32", "int", "unsigned int", "unsigned", "signed int", "signed", "long", "unsigned long"}


def parg_groups(text, m=None):
    if m is None:
        m = mask_text(text)
    defined = set(mm.group(2) for mm in DEF_RX.finditer(m))
    out = []
    for dm in PARG_DECL.finditer(m):
        name = dm.group(4)
        am = re.search(r'"(fn_[0-9A-F]{8})"', text[dm.start(6):dm.end(6)]) if dm.group(6) else None
        sym = am.group(1) if am else re.sub(r"__h\d+$", "", name)
        if sym in defined or name in defined:
            continue
        if text[dm.start(2):dm.end(2)].strip() in ("return", "else", "case", "goto", "typedef"):
            continue
        df = def_index().get(sym)
        if not df:
            continue
        dps = _abi_params(df[1])
        a = dm.start(5)
        raw = text[a:dm.end(5)]
        ps = _abi_params(raw)
        if len(dps) != len(ps) or "..." in ps or "..." in dps:
            continue
        edits = []
        # parameter spans inside the parentheses (function-pointer parameters `void (*)(void)`
        # are kept as they are: round 16, fn_8019BE54(s32, void (*)(void)) from fn_80026194)
        segs, d, cur = [], 0, ""
        for ch in raw:
            if ch in "(<[":
                d += 1
            elif ch in ")>]":
                d -= 1
            if ch == "," and d == 0:
                segs.append(cur)
                cur = ""
            else:
                cur += ch
        segs.append(cur)
        if len(segs) != len(dps):
            continue
        pos, k = 0, 0
        for seg in segs:
            p = seg.strip()
            ty = _abi_type(p) if p else None
            if ty is not None and "*" in dps[k] and "(" not in dps[k]:
                tb = re.sub(r"\bconst\b", "", ty).strip()
                tb = re.sub(r"\s+", " ", tb)
                if tb in PARG_INT:
                    nm = p[len(ty):].strip() if p.startswith(ty) else ""
                    lead = len(seg) - len(seg.lstrip())
                    edits.append((a + pos + lead, a + pos + lead + len(p), "fe9_parg" + (" " + nm if nm else "")))
            pos += len(seg) + 1
            k += 1
        if edits:
            out.append(("parg:" + name + "@" + str(dm.start()), edits))
    return out


LA_DECL = re.compile(r"(?<=[;{}])(\s*)((?:(?:const|volatile|unsigned|signed|struct|union)\s+)*[A-Za-z_]\w*)\s*\*\s*([A-Za-z_]\w*)\s*(\[[^\]\[;{}]*\])\s*(?=[=;])")


def larr_groups(text, m=None):
    """P3: block-scope arrays of pointers `T *name[N]` -> `ptr32<T> name[N]` (4-byte slots as
    on the console: such arrays are handed to callees whose `T **` parameter became
    `ptr32<T> *`, or filled by game code that steps 4 bytes). One group per function."""
    if m is None:
        m = mask_text(text)
    out = []
    for d in DEF_RX.finditer(m):
        name = d.group(2)
        if name in C_KEYWORDS:
            continue
        o = d.end() - 1
        dd, c = 0, None
        for j in range(o, len(m)):
            if m[j] == "{":
                dd += 1
            elif m[j] == "}":
                dd -= 1
                if dd == 0:
                    c = j
                    break
        if c is None or "[" not in m[o:c]:
            continue
        edits = []
        for lm in LA_DECL.finditer(m, o, c):
            t = lm.group(2).split()[-1]
            if t in DP_SKIP_T or t in C_KEYWORDS or "static" in m[max(o, lm.start() - 1):lm.start(2)]:
                continue
            a = lm.start(2)
            edits.append((a, lm.end(4), "ptr32<%s> %s%s" % (text[lm.start(2):lm.end(2)], lm.group(3), text[lm.start(4):lm.end(4)])))
        if edits:
            out.append(("larr:" + name, edits))
    return out


# P3: MWCC-layout virtual dispatch (RD tools/port/vconv.py as a host pass). The game's C++
# classes with virtual functions are dispatch interfaces over objects that m2c C code builds:
# the vptr is one 32-bit word at the MWCC position (where the first virtual is declared, after
# the data before it), holding the window address of a GameCube-layout vtable (gen_data.py:
# header kept, 32-bit function words). clang would put an 8-byte vptr at offset 0 and read
# 8-byte slots. Each such class becomes a plain class: `uint32_t fe9_vt;` at the first virtual,
# every `virtual R f(P)` -> `R f(P a0..) { return fe9_vcall_vt<R>(this, this->fe9_vt, SLOT, a0..); }`
# (SLOT = 0x08 + 4 * index, fe9/vcall.h); a derived class of a converted class keeps the base's
# vptr and slots (override by name), new virtuals continue the numbering. Classes with inline (non-dummy)
# virtual bodies, an unknown polymorphic base or unsupported parameters are left alone. Lines
# are kept (replacements stay on their lines).

VC_HEAD = re.compile(r"(?<![\w>])(class|struct)\s+([A-Za-z_]\w*)\s*(?::\s*([^{;()]+?))?\s*\{")
VC_DECL = re.compile(r"^virtual\s+(.*?)(~?\b\w+)\s*\((.*)\)\s*(const)?\s*(=\s*0)?\s*;$", re.S)
# a dummy inline body (`virtual void v1() {}`, `virtual s16 v6() { return 0; }`): m2c drafts write
# these to get an indirect call through the vtable; clang would devirtualize a call on a member
# object (`self->sub1.v1()`) to the empty body and read an 8-byte vptr otherwise: converted like
# a declaration (monkey testing: fn_8017992C's sub-panels were never initialized)
VC_DUMMY = re.compile(r"^(virtual\s+.*?~?\b\w+\s*\(.*\)\s*(?:const)?)\s*\{\s*(?:return\s+0\s*;)?\s*\}$", re.S)
VC_BUILTIN = {"int", "char", "short", "long", "float", "double", "void", "bool", "BOOL", "u8", "u16", "u32",
              "u64", "s8", "s16", "s32", "s64", "f32", "f64", "size_t", "uint8_t", "uint16_t", "uint32_t",
              "int32_t", "int16_t", "int8_t", "uintptr_t", "vu8", "vu16", "vu32", "unsigned", "signed"}
VC_QUAL = {"const", "volatile", "struct", "class", "unsigned", "signed", "enum", "union"}


def _vc_items(m, a, b):
    """depth-0 items of the class body m[a:b] -> [(start, end)] (absolute)"""
    items, start, d, par = [], a, 0, 0
    for i in range(a, b):
        ch = m[i]
        if ch == "(":
            par += 1
        elif ch == ")":
            par -= 1
        elif ch == "{":
            d += 1
        elif ch == "}":
            d -= 1
            if d == 0 and par == 0:
                head = m[start:i]
                if ")" in head[:head.find("{")]:
                    items.append((start, i + 1))
                    start = i + 1
        elif ch == ";" and d == 0 and par == 0:
            items.append((start, i + 1))
            start = i + 1
        elif ch == ":" and d == 0 and par == 0:
            if m[start:i].strip() in ("public", "private", "protected") and m[i + 1:i + 2] != ":":
                items.append((start, i + 1))
                start = i + 1
    return items


def _vc_split_params(p):
    out, d, cur = [], 0, ""
    for ch in p:
        if ch in "(<[":
            d += 1
        elif ch in ")>]":
            d -= 1
        if ch == "," and d == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur)
    return [x.strip() for x in out]


def _vc_pname(p, i):
    """parameter -> (declaration with a name, name) or None"""
    dflt = ""
    md = re.search(r"\s*=.*$", p, re.S)
    if md:
        dflt, p = p[md.start():], p[:md.start()]
    if "(" in p or p.strip() == "..." or not p.strip():
        return None
    ids = [x for x in re.findall(r"\w+", p) if x not in VC_QUAL]
    last = re.search(r"(\w+)\s*(\[[^\]]*\])?\s*$", p)
    named = last and len(ids) >= 2 and last.group(1) not in VC_BUILTIN and not p.rstrip().endswith(("*", "&"))
    if named:
        return p + dflt, last.group(1)
    nm = "a%d" % i
    if "[" in p:
        return re.sub(r"(\[)", " %s[" % nm, p, count=1) + dflt, nm
    return "%s %s%s" % (p, nm, dflt), nm


def vconv_groups(text, m=None):
    """-> [("vconv:Name", [(start, end, replacement)])]"""
    if m is None:
        m = mask_text(text)
    # round 17: the members in the dead branch of `#if TARGET_PC` (`#else`, `#if !TARGET_PC`)
    # are not slots of the host class (they were counted too: a host-only virtual declared
    # under `#if TARGET_PC` / `#else` moved every later slot by 4)
    m = pc_blank_dead(text, m)
    if "virtual" not in m:
        return []
    out, conv, seen_poly = [], {}, set()
    spans = []
    for hm in VC_HEAD.finditer(m):
        o = hm.end() - 1
        d, c = 0, None
        for j in range(o, len(m)):
            if m[j] == "{":
                d += 1
            elif m[j] == "}":
                d -= 1
                if d == 0:
                    c = j
                    break
        if c is None:
            continue
        name = hm.group(2)
        items = _vc_items(m, o + 1, c)
        virt, inline_virtual, first_v = [], False, None
        for k, (a, b) in enumerate(items):
            t = " ".join(m[a:b].split())
            if t.startswith("virtual"):
                dm = VC_DUMMY.match(t)
                vm = VC_DECL.match(dm.group(1) + ";" if dm else t)
                if not vm:
                    inline_virtual = True
                    continue
                if first_v is None:
                    first_v = k
                virt.append((k, vm.group(1).strip(), vm.group(2), vm.group(3).strip(), bool(vm.group(4))))
        bases = []
        if hm.group(3):
            for bb in hm.group(3).split(","):
                bb = [x for x in bb.split() if x not in ("public", "private", "protected", "virtual")]
                if bb:
                    bases.append(bb[-1])
        poly_bases = [bb for bb in bases if bb in seen_poly or bb in conv]
        if virt or inline_virtual or poly_bases:
            seen_poly.add(name)
        if not virt:
            continue
        if inline_virtual or any(sa < hm.start() < sb for sa, sb in spans):
            continue
        if len(poly_bases) > 1 or any(bb not in conv for bb in poly_bases):
            continue
        pbase = poly_bases[0] if poly_bases else None
        slots = dict(conv[pbase]) if pbase else {}
        nxt = max(slots.values()) + 4 if slots else 8
        mine = set()
        edits, bad = [], False
        for k, ret, nm, params, const in virt:
            a, b = items[k]
            vpos = a + m[a:b].find("virtual")
            nl = "\n" * text[vpos:b].count("\n")
            key = "~" if nm.startswith("~") else nm
            if key in slots and key not in mine:
                sl = slots[key]
            else:
                sl = nxt
                nxt += 4
            slots[key] = sl
            mine.add(key)
            pre = ""
            if pbase is None and k == first_v:
                pre = "uint32_t fe9_vt; "
            if key == "~":
                # `delete p` (MWCC: the deleting destructor in this slot, called with 1, frees
                # through the game heap): the class-level operator delete dispatches there
                edits.append((vpos, b, pre + "static void operator delete(void *p) { if (p) fe9_vcall_vt<void>((%s *)p, "
                              "((%s *)p)->fe9_vt, 0x%02X, 1); }" % (name, name, sl) + nl))
                continue
            ps = [] if params in ("", "void") else _vc_split_params(text[vpos:b][text[vpos:b].find("(") + 1:text[vpos:b].rfind(")")])
            if params not in ("", "void") and len(ps) != len(_vc_split_params(params)):
                bad = True
                break
            decl, names = [], []
            for i, pp in enumerate(ps):
                r = _vc_pname(" ".join(pp.split()), i)
                if r is None:
                    bad = True
                    break
                decl.append(r[0])
                # MWCC passes a reference parameter as the object's address; the variadic
                # dispatcher would copy it by value (fn_801D2118's DrawRow(.., Entry &):
                # the 12-byte Entry went out in x3/x4 and the callee read a NULL pointer)
                pd = re.sub(r"\s*=.*$", "", r[0], flags=re.S)
                names.append(("&" + r[1]) if re.search(r"(?<!&)&(?!&)", pd) else r[1])
            if bad:
                break
            cst = " const" if const else ""
            edits.append((vpos, b, "%s%s %s(%s)%s { return fe9_vcall_vt<%s>(this, this->fe9_vt, 0x%02X%s); }%s" % (
                pre, ret, nm, ", ".join(decl), cst, ret, sl, "".join(", " + x for x in names), nl)))
        if bad:
            continue
        conv[name] = slots
        spans.append((o, c))
        out.append(("vconv:%s" % name, edits))
    return out


def vptrm_groups(text, m=None):
    """pointer data members of the classes vconv converted (`uint32_t fe9_vt;` in the body):
    32-bit slots like wstruct's (the objects are in game memory in the GameCube layout; wstruct
    skips classes with virtual functions). `ptr32<T> *x` (dptr's form of `T **x`) ->
    `ptr32<ptr32<T>> x`."""
    if m is None:
        m = mask_text(text)
    if "fe9_vt;" not in m:
        return []
    out = []
    for hm in VC_HEAD.finditer(m):
        o = hm.end() - 1
        d, c = 0, None
        for j in range(o, len(m)):
            if m[j] == "{":
                d += 1
            elif m[j] == "}":
                d -= 1
                if d == 0:
                    c = j
                    break
        if c is None or "fe9_vt;" not in m[o:c]:
            continue
        edits = []
        for a, b in _vc_items(m, o + 1, c):
            seg = m[a:b]
            if not seg.rstrip().endswith(";"):
                continue
            j = a + seg.rstrip().rfind(";")
            seg = m[a:j]
            if "*" not in seg or "(" in seg or "{" in seg or "}" in seg or "fe9_vt" in seg:
                continue
            if re.search(r"\b(static|typedef|friend|using|virtual|operator|public|private|protected)\b|[=:]", seg):
                continue
            dm = re.match(r"^(\s*)ptr32<(.+)>\s*\*\s*([A-Za-z_]\w*)\s*$", text[a:j], re.S)
            if dm:
                rep = "%sptr32<ptr32<%s>> %s" % (dm.group(1), dm.group(2), dm.group(3))
            else:
                rep = _ws_ptr_decls(text, seg, a)
            if rep is not None:
                edits.append((a, j, rep + "\n" * text[a:j].count("\n")))
        if edits:
            out.append(("vptrm:%s" % hm.group(2), edits))
    return out


def apply_layout_groups(lines, src, lang, fixes, report, fn, key):
    """apply the edit groups fn(text) gives, dropping (bisection) those that break the compile"""
    if lang != "c++":
        return lines
    base = "\n".join(lines)
    groups = fn(base)
    if not groups:
        return lines
    good = []
    todo = [groups]
    while todo:
        gs = todo.pop(0)
        cand = apply_edits(base, [e for _n, g in good + gs for e in g]).split("\n")
        ok, _d = compile_tu(cand, src, lang, False)
        if ok:
            good += gs
            continue
        if len(gs) > 1:
            h = len(gs) // 2
            todo = [gs[:h], gs[h:]] + todo
        else:
            report.append(("%s-skip" % key, gs[0][0], 0, "conversion breaks the compile"))
    for n, _g in good:
        report.append((key, n, 0, "GameCube layout"))
    fixes[key] += len(good)
    if not good:
        return lines
    return apply_edits(base, [e for _n, g in good for e in g]).split("\n")


def apply_wstruct(lines, src, lang, fixes, report):
    base = "\n".join(lines)
    # bit-field order and local pointer arrays: game code only (MusyX 0x8023xxxx-0x8026xxxx and
    # the libraries after it, and for the arrays the units under r800AE5A8, keep clang's order: the host
    # sound code in port/dol-extra shares their structs)
    am = re.search(r"_(8[0-9A-F]{7})\.c", src)
    snd = bool(am and int(am.group(1), 16) >= 0x80230000)
    lib = snd or "/r800AE5A8/" in src
    # (r800AE5A8 is not only sound: its bit-field structs are the item slots of the event
    # script functions UnitSetWeaponAway / UnitSetAccAway / UnitItemSetDrop / UnitQueryEquip)
    groups = [] if os.environ.get("HTU_NO_BITFIX") or snd else bitfix_groups(base)
    if lang == "c++":
        groups += wstruct_groups(base) + wdecl_groups(base)
        if not os.environ.get("HTU_NO_VCONV"):
            groups += vconv_groups(base)
        if not os.environ.get("HTU_NO_DPTR"):
            groups += dptr_groups(base)
        if not os.environ.get("HTU_NO_ABI"):
            groups += abi_groups(base)
            if not os.environ.get("HTU_NO_ABIBLOCK"):
                groups += abi_block_groups(base)
        if not os.environ.get("HTU_NO_I32RET"):
            groups += i32ret_groups(base)
        if not os.environ.get("HTU_NO_LARR") and not lib:
            groups += larr_groups(base)
    if not groups:
        return lines
    good = []
    todo = [groups]
    while todo:
        gs = todo.pop(0)
        cand = apply_edits(base, [e for _n, g in good + gs for e in g]).split("\n")
        ok, _d = compile_tu(cand, src, lang, False)
        if ok:
            good += gs
            continue
        if len(gs) > 1:
            h = len(gs) // 2
            todo = [gs[:h], gs[h:]] + todo
        else:
            report.append(("wstruct-skip", gs[0][0], 0, "conversion breaks the compile"))
    # P3: functions whose `T **` -> `ptr32<T> *` conversion broke the compile get the pp32<T>
    # form (declarations only); its own bisection on top of the accepted groups
    names_ok = {n for n, _g in good}
    failed = {n[5:] for n, _g in groups if n.startswith("dptr:") and n not in names_ok}
    if failed and lang == "c++" and not os.environ.get("HTU_NO_DPTRPP"):
        cur = apply_edits(base, [e for _n, g in good for e in g])
        pgs = [(n, g) for n, g in dptr_groups(cur, pp=True) if n[7:] in failed]
        pgood = []
        todo = [pgs] if pgs else []
        while todo:
            gs = todo.pop(0)
            cand = apply_edits(cur, [e for _n, g in pgood + gs for e in g]).split("\n")
            ok, _d = compile_tu(cand, src, lang, False)
            if ok:
                pgood += gs
                continue
            if len(gs) > 1:
                h = len(gs) // 2
                todo = [gs[:h], gs[h:]] + todo
            else:
                report.append(("dptrpp-skip", gs[0][0], 0, "conversion breaks the compile"))
        if pgood:
            fixes["dptrpp"] += len(pgood)
            for n, _g in pgood:
                report.append(("wstruct", n, 0, "32-bit slots (pp32)"))
            pp_final = apply_edits(cur, [e for _n, g in pgood for e in g]).split("\n")
    else:
        pgood = []
    if not good:
        return pp_final if pgood else lines
    for n, _g in good:
        report.append(("wstruct", n, 0, "GameCube layout"))
    fixes["wstruct"] += sum(1 for n, _g in good if not n.startswith("wdecl:"))
    fixes["wdecl"] += sum(1 for n, _g in good if n.startswith("wdecl:"))
    fixes["dptr"] += sum(1 for n, _g in good if n.startswith("dptr:"))
    fixes["wstruct"] -= sum(1 for n, _g in good if n.startswith("dptr:"))
    fixes["vconv"] += sum(1 for n, _g in good if n.startswith("vconv:"))
    fixes["wstruct"] -= sum(1 for n, _g in good if n.startswith("vconv:"))
    fixes["bitfix"] += sum(1 for n, _g in good if n.startswith("bitfix:"))
    fixes["larr"] += sum(1 for n, _g in good if n.startswith("larr:"))
    fixes["abi"] += sum(1 for n, _g in good if n.startswith("abi:"))
    fixes["i32ret"] += sum(1 for n, _g in good if n.startswith("i32ret:"))
    fixes["wstruct"] -= sum(1 for n, _g in good if n.startswith("i32ret:"))
    fixes["wstruct"] -= sum(1 for n, _g in good if n.startswith("abi:"))
    fixes["wstruct"] -= sum(1 for n, _g in good if n.startswith("larr:"))
    fixes["wstruct"] -= sum(1 for n, _g in good if n.startswith("bitfix:"))
    if pgood:
        return pp_final
    return apply_edits(base, [e for _n, g in good for e in g]).split("\n")


VOL_STRUCT = re.compile(r"^([ \t]+)(volatile)(\s+)([A-Za-z_]\w*)\s+[A-Za-z_]\w*\s*(?:,\s*[A-Za-z_]\w*\s*)*;", re.M)


def fix_volatile_struct(T, src, diags, cregion, report):
    """C++: no implicit copy assignment to or from a volatile struct (m2c stack temporaries
    `volatile Vec sp18; sp18 = v;`) -> `volatile` dropped from the block-scope struct
    variables of the TU (stack copies; the host has no reordering concern there)"""
    if not any(d[3] == "error" and d[4].startswith(("no viable overloaded '='", "no matching constructor for initialization of 'volatile"))
               for d in diags if d[0] == src):
        return []
    edits = []
    for mm in VOL_STRUCT.finditer(T.m):
        if mm.group(4) in SCALAR:
            continue
        edits.append((mm.start(2), mm.end(3), ""))
    return [("volatile-struct", edits)] if edits else []


FIXERS += [fix_anon_cast]
FIXERS += [fix_alias, fix_cast, fix_typedef, fix_linkage, fix_unproto, fix_undeclared, fix_void_var,
           fix_volatile_struct]


if __name__ == "__main__":
    sys.exit(main())
