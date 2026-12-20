#!/usr/bin/env python3
"""Make an m2c draft compile with MWCC by fixing one compiler error at a time.

The fixes are mechanical and only aim at a compiling draft (wip/ quality),
not at matching:
  undefined identifier X           add `static s32 X;` (m2c's unksp/saved_reg)
  pointer/array required           cast the dereferenced/indexed value to s32 *
  illegal implicit conversion A->B cast the expression to B
  illegal operand                  compare/compute both operands as s32
  function call does not match     make the callee's prototype unprototyped
  undefined label / other          give up

Usage: tools/repair_draft.py draft.c [-o out.c] [--max 40]
Exit 0 when the result compiles (written to -o, default: in place).
"""
import argparse
import os
import re
import shlex
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_func as cf  # noqa: E402

CC = os.path.join(cf.ROOT, "build/compilers/GC/2.6/mwcceppc.exe")
OPEN, CLOSE = "([", ")]"


def compile_errors(code, ext=".c"):
    os.makedirs(os.path.join(cf.ROOT, "build/tmp"), exist_ok=True)
    with tempfile.TemporaryDirectory(dir=os.path.join(cf.ROOT, "build/tmp")) as tmp:
        src = os.path.join(tmp, "d" + ext)
        open(src, "w").write(code)
        r = subprocess.run([cf.WIBO, CC, *shlex.split(cf.DEFAULT_FLAGS), "-c", src, "-o", os.path.join(tmp, "d.o")],
                           cwd=cf.ROOT, capture_output=True, text=True)
        return None if r.returncode == 0 else r.stdout + r.stderr


def parse_error(out):
    """(line number, caret column, message) of the first error."""
    m = re.search(r"^#\s+(\d+): ([^\n]*)\n#\s+Error: ([^\n]*)\n((?:#   [^\n]*\n)*)", out, re.M)
    if not m:
        return None
    full = out[m.start():m.end()].split("\n")
    code_line, caret_line = full[0], full[1]
    prefix = code_line.index(": ") + 2
    caret = caret_line.find("^")
    msg = " ".join(x[1:].strip() for x in m.group(4).split("\n") if x.startswith("#"))
    msg = msg.replace("Too many errors printed, aborting program", "").strip()
    shown = code_line[prefix:]
    return int(m.group(1)), max(0, caret - prefix), msg, shown


def match_back(s, end):
    """Index of the bracket that opens the one at s[end]."""
    depth = 0
    for i in range(end, -1, -1):
        if s[i] in CLOSE:
            depth += 1
        elif s[i] in OPEN:
            depth -= 1
            if depth == 0:
                return i
    return None


def expr_start(s, end):
    """Start of the expression that ends at s[end] (stops at = , ( ; return)."""
    depth = 0
    i = end
    while i >= 0:
        ch = s[i]
        if ch in CLOSE:
            depth += 1
        elif ch in OPEN:
            if depth == 0:
                return i + 1
            depth -= 1
        elif depth == 0 and ch in ",;{":
            return i + 1
        elif depth == 0 and ch == "=" and (i == 0 or s[i - 1] not in "=!<>") and s[i + 1:i + 2] != "=":
            return i + 1
        elif depth == 0 and s[max(0, i - 6):i + 1] == "return" and (i < 6 or not s[i - 6].isalnum()):
            return i + 1
        i -= 1
    return 0


def token_end(s, col):
    """Last index of the token/bracket group the caret points at."""
    col = min(col, len(s) - 1)
    while col > 0 and s[col] in " ;":
        col -= 1
    return col


def fix(code, err):
    line_no, col, msg, shown = err
    lines = code.split("\n")
    if not 0 < line_no <= len(lines):
        return None
    s = lines[line_no - 1]
    # The compiler shows the line without its indentation, and only a window
    # of long lines: find the shown text in the real line.
    core = shown.strip()
    for cut in (len(core), 60, 40, 20):
        at = s.find(core[:cut]) if core else -1
        if at >= 0:
            col += at
            break
    else:
        return None
    m = re.search(r"undefined identifier '(\w+)'", msg)
    if m:
        name = m.group(1)
        decl = f"static s32 {name};"
        if re.search(rf"\b{name}\s*\(", s):
            decl = f"s32 {name}();"
        # Before the definition of the function that uses it.
        at = next((i for i in range(line_no - 1, -1, -1) if lines[i][:1].isalpha() and "(" in lines[i]
                   and not lines[i].rstrip().endswith(";")), line_no - 1)
        lines.insert(at, decl)
        return "\n".join(lines)
    def put(line):
        return "\n".join(lines[:line_no - 1] + [line] + lines[line_no:])

    if "function call does not match prototype" in msg or "call of non-function" in msg:
        # Function pointers m2c typed through M2C_FIELD: drop their parameter lists.
        new, n = re.subn(r"\(\*\*\)\([^()]+\)", "(**)()", code)
        if n:
            return new
        new, n = re.subn(r"\(\*\)\([^()]+\)", "(*)()", code)
        if n:
            return new
        m = re.search(r"\*(\([^()]*(?:\([^()]*\)[^()]*)*\))\(", s)
        if m:
            return put(s[:m.start()] + f"(*(s32 (**)()){m.group(1)})(" + s[m.end():])
        return None
    m = re.search(r"function call '(\w+)\(", msg)
    if m:
        name = m.group(1)
        new, n = re.subn(rf"^([A-Za-z][^\n(]*\b{name})\([^;{{\n)][^;{{\n]*\);", rf"\1();", code, flags=re.M)
        if n:
            return new
        # Defined in this file (often a recursive call m2c gave no arguments):
        # pad the call with zeros.
        want = re.search(r"does not match '\w+\(([^']*)\)'", msg)
        nparams = 0 if not want or want.group(1).strip() in ("", "void") else want.group(1).count(",") + 1
        if f"{name}()" in s and nparams:
            return put(s.replace(f"{name}()", f"{name}({', '.join(['0'] * nparams)})", 1))
        return None
    end = token_end(s, col)
    if "pointer/array required" in msg:
        # *(expr), *ident or x[...] before the caret.
        for j in range(end, -1, -1):
            if s[j] == ")" and match_back(s, j) is not None:
                o = match_back(s, j)
                if o > 0 and s[o - 1] == "*" and not s[o + 1:o + 6].startswith("s32 *"):
                    return put(s[:o] + "(s32 *)" + s[o:])
            if s[j] == "[":
                st = j - 1
                while st >= 0 and (s[st].isalnum() or s[st] in "_"):
                    st -= 1
                ident = s[st + 1:j]
                if ident:
                    return put(s[:st + 1] + f"((s32 *){ident})" + s[j:])
            if s[j] == "*" and j + 1 < len(s) and (s[j + 1].isalpha() or s[j + 1] == "_") and \
                    (j == 0 or s[j - 1] in " (!~-+"):
                return put(s[:j + 1] + "(s32 *)" + s[j + 1:])
        return None
    m = re.search(r"illegal (implicit|explicit) conversion from '([^']*)' to '([^']*)'", msg)
    if m:
        frm, to = m.group(2), m.group(3)
        floaty = any(t in frm + to for t in ("float", "double"))
        if m.group(1) == "explicit":
            # (T)(x) with x of the wrong kind: convert through s32.
            pat = r"\(([\w ]+\*+)\)\s*" if "*" in to else r"\((f32|f64|float|double)\)\s*"
            casts = [c for c in re.finditer(pat, s) if c.start() <= end and not s.startswith("(s32)", c.end())]
            if not casts:
                return None
            k = casts[-1].end()
            return put(s[:k] + "(s32)" + s[k:])
        if "struct" in to or "(" in to:
            to = "void *" if "*" in to else None
            if to is None:
                return None
        if s[end] == ")":
            o = match_back(s, end)
            if o and (s[o - 1].isalnum() or s[o - 1] == "_"):
                end -= 1  # the caret is on a call's closing parenthesis: the last argument is wrong
        st = expr_start(s, end)
        while st <= end and s[st] == " ":
            st += 1
        if st > end:
            return None
        cast = f"({to})(s32)(" if floaty else f"({to})("
        return put(s[:st] + cast + s[st:end + 1] + ")" + s[end + 1:])
    if "illegal operand" in msg or "illegal use of" in msg:
        e2 = end
        while e2 > 0 and s[e2] in ") " and s[e2] == ")" and match_back(s, e2) is not None \
                and match_back(s, e2) < operand_start(s, e2 - 1):
            e2 -= 1  # the caret sits on a closing parenthesis of an enclosing group
        st2 = operand_start(s, e2)
        k = st2 - 1
        while k >= 0 and s[k] == " ":
            k -= 1
        op_end = k
        while k >= 0 and s[k] in "=!<>+-*/&|^%":
            k -= 1
        op = s[k + 1:op_end + 1]
        if not op or op in ("=",):
            return None
        e1 = k
        while e1 >= 0 and s[e1] == " ":
            e1 -= 1
        st1 = operand_start(s, e1)
        if st1 > e1:
            return None
        a, b = s[st1:e1 + 1].strip(), s[st2:e2 + 1].strip()
        return put(s[:st1] + f"(s32)({a}) {op} (s32)({b})" + s[e2 + 1:])
    return None


def retype_local(code, err, tried):
    """Last resort: a local pointer/float variable near the error becomes s32."""
    line_no, col, msg, shown = err
    lines = code.split("\n")
    s = lines[line_no - 1]
    names = re.findall(r"\b([a-z_]\w*)\b", shown)
    for name in reversed(names):
        if name in tried:
            continue
        pat = re.compile(rf"^(\s+)(?:[\w ]+?\s*\*+|f32|f64)\s*{re.escape(name)};", re.M)
        new, n = pat.subn(rf"\1s32 {name};", code, count=1)
        if n:
            tried.add(name)
            return new
    return None


def operand_start(s, end):
    """Start of the operand ending at s[end]: stops at brackets, commas,
    assignments and binary operators written with spaces around them."""
    depth = 0
    i = end
    while i >= 0:
        ch = s[i]
        if ch in CLOSE:
            depth += 1
        elif ch in OPEN:
            if depth == 0:
                return i + 1
            depth -= 1
        elif depth == 0 and ch in ",;{":
            return i + 1
        elif depth == 0 and ch == " " and i > 0 and s[i - 1] in "=!<>+-*/&|^%?:" and \
                (i < 2 or s[i - 2] == " " or s[i - 2] in "=!<>&|"):
            return i + 1
        i -= 1
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("draft")
    ap.add_argument("-o", "--out")
    ap.add_argument("--max", type=int, default=60)
    ap.add_argument("--partial", help="write the last attempt here when it still fails")
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()
    code = open(args.draft).read()
    ext = os.path.splitext(args.draft)[1]
    tried = set()
    for step in range(args.max):
        out = compile_errors(code, ext)
        if out is None:
            open(args.out or args.draft, "w").write(code)
            print(f"OK after {step} fixes")
            return 0
        err = parse_error(out)
        if args.verbose:
            print(err)
        new = fix(code, err) if err else None
        if (new is None or new == code) and err:
            new = retype_local(code, err, tried)
        if new is None or new == code:
            print(f"STUCK: {err}")
            break
        code = new
    else:
        print("GAVE UP")
    if args.partial:
        open(args.partial, "w").write(code)
    return 1


if __name__ == "__main__":
    sys.exit(main())
