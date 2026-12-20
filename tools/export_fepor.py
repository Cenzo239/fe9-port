#!/usr/bin/env python3
"""Export matched functions from this project into a fepor-decomp checkout.

Reverse of tools/port_fepor.py. For each function named on the command line
(our name, from one of our source files):
- symbols are renamed to fepor's names for the same address,
- file-scope declarations the function uses (prototypes, externs) move into
  the function body as block-scope declarations, like fepor writes them,
- typedefs and static inline helpers it uses are emitted right before it;
  a typedef/helper whose name already exists in the target file gets a
  _<ADDR> suffix,
- the result replaces fepor's definition in the unit that covers the
  address (found via their splits.txt), together with any pragma pair
  (`#pragma X on` ... `#pragma X reset`, push/pop) wrapping only that
  definition. If fepor has no definition yet, it is inserted before the
  next-higher-address function in that unit.

Pragmas of our file that are in effect for the function are re-emitted
around it inside `#pragma push` / `#pragma pop`.

The script only edits the fepor checkout; build it and check the function
in report.json (and that nothing else in the unit regressed) afterwards.

usage: tools/export_fepor.py <fepor-dir> <our-source.c> func [func ...]
"""
import os
import re
import sys

VERSION = "GFEE01"
IDENT = re.compile(r"\b[A-Za-z_]\w*\b")


def load_symbols(path):
    by_name, by_addr = {}, {}
    for line in open(path):
        m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);", line)
        if m:
            a = int(m.group(3), 16)
            by_name[m.group(1)] = a
            by_addr.setdefault(a, m.group(1))
    return by_name, by_addr


def load_splits(path):
    """[(start, end, unit)] for .text ranges."""
    out, unit = [], None
    for line in open(path):
        m = re.match(r"^(\S+\.(?:c|cp|cpp|C|s)):", line)
        if m:
            unit = m.group(1)
            continue
        m = re.match(r"\s+\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line)
        if m and unit:
            out.append((int(m.group(1), 16), int(m.group(2), 16), unit))
    return out


def strip_comments(text):
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: "" if m.group(0).startswith("//") else " ", text, flags=re.S)


def top_level_items(text):
    """Split C source into top-level items: ('pp', line) or ('code', text)."""
    items, i, n = [], 0, len(text)
    buf, depth = [], 0
    while i < n:
        if depth == 0 and not "".join(buf).strip() and text[i] == "#":
            j = text.find("\n", i)
            j = n if j < 0 else j
            items.append(("pp", text[i:j].strip()))
            i = j + 1
            buf = []
            continue
        c = text[i]
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            buf.append(text[i : j + 1])
            i = j + 1
            continue
        buf.append(c)
        i += 1
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                s = "".join(buf)
                head = s[: s.index("{")]
                if head.rstrip().endswith(")"):
                    items.append(("code", s.strip()))
                    buf = []
        elif c == ";" and depth == 0:
            items.append(("code", "".join(buf).strip()))
            buf = []
    if "".join(buf).strip():
        items.append(("code", "".join(buf).strip()))
    return items


def classify(item):
    s = re.sub(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)|__declspec\s*\([^)]*\)", "", item).strip()
    if s.startswith("typedef"):
        names = ("{" not in s and re.findall(r"\(\s*\*\s*(\w+)\s*\)\s*\(", s)) or re.findall(r"(\w+)\s*(?:\[[^\]]*\])*\s*;$", s)
        return "typedef", names[0] if names else None
    if "{" in s and s[: s.index("{")].rstrip().endswith(")"):
        m = re.search(r"(\w+)\s*\([^()]*(?:\([^()]*\)[^()]*)*\)\s*$", s[: s.index("{")])
        kind = "helper" if re.match(r"\s*(static|inline)", s) else "func"
        return kind, m.group(1) if m else None
    if re.match(r"(typedef\s+)?enum\s*\{", s) or re.match(r"enum\s*\{", s):
        return "enum", None
    if re.match(r"(struct|union|enum)\s+\w+\s*\{", s):
        return "tag", re.match(r"\w+\s+(\w+)", s).group(1)
    names = [n for n in re.findall(r"(\w+)\s*(?:\(|\[|;|=|,)", s) if n not in C_WORDS]
    return "decl", names[0] if names else None


C_WORDS = {
    "void", "char", "short", "int", "long", "float", "double", "signed", "unsigned",
    "const", "volatile", "static", "extern", "inline", "struct", "union", "enum",
    "sizeof", "return", "if", "while", "for", "register", "typedef",
}


# Values our command line (-O4,p -inline auto, see configure.py) gives these.
DEFAULTS = {
    "dont_inline": "off",
    "auto_inline": "on",
    "optimization_level": "4",
    "optimize_for_size": "off",
    "global_optimizer": "on",
    "scheduling": "on",
    "peephole": "on",
    "opt_peephole": "on",
    "opt_common_subs": "on",
    "opt_strength_reduction": "on",
    "opt_loop_invariants": "on",
    "opt_propagation": "on",
    "opt_dead_code": "on",
    "opt_dead_assignments": "on",
    "opt_lifetimes": "on",
    "opt_unroll_loops": "off",
    "opt_vectorize_loops": "off",
    "use_lmw_stmw": "off",
    "fp_contract": "off",
    "inline_max_size": "256",
}


def pragma_state(text):
    """Names of pragmas set (and not reset/popped) at the end of text."""
    stack, saved = [], []
    for m in re.finditer(r"^\s*#pragma\s+(\w+)(?:\s+(\S+))?", text, re.M):
        name, val = m.group(1), m.group(2)
        if name == "push":
            saved.append(list(stack))
        elif name == "pop":
            stack = saved.pop() if saved else []
        elif val == "reset":
            for i in range(len(stack) - 1, -1, -1):
                if stack[i] == name:
                    del stack[i]
                    break
        elif val is not None and name not in ("once", "cplusplus", "inline"):
            stack.append(name)
    out = []
    for n in stack:
        if n not in out:
            out.append(n)
    return out


def split_params(func_text):
    """[(type, name)] of a definition's parameter list."""
    head = func_text[: func_text.index("{")]
    inner = head[head.index("(") + 1 : head.rindex(")")].strip()
    if inner in ("", "void"):
        return []
    out = []
    for p in inner.split(","):
        m = re.match(r"(.*?)(\w+)\s*$", p.strip())
        if m and m.group(1).strip():
            out.append((m.group(1).strip(), m.group(2)))
        else:
            out.append((p.strip(), ""))
    return out


# Types fepor's common.h already provides with the same meaning.
BASE_TYPES = {
    "s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "f32", "f64",
    "BOOL",
}

_hdr_cache = {}


def header_names(fepor, text):
    """Typedef/struct/function names declared by the headers text includes."""
    inc = os.path.join(fepor, "include")
    seen, names, todo = set(), set(), re.findall(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', text, re.M)
    while todo:
        h = todo.pop()
        if h in seen:
            continue
        seen.add(h)
        path = os.path.join(inc, h)
        if not os.path.exists(path):
            continue
        if path not in _hdr_cache:
            t = strip_comments(open(path, errors="replace").read())
            n = set(re.findall(r"\b(?:struct|union|enum)\s+(\w+)", t))
            n |= set(re.findall(r"(\w+)\s*(?:\[[^\]]*\])*\s*;", t))
            n |= set(re.findall(r"(\w+)\s*\(", t))
            n |= set(re.findall(r"#\s*define\s+(\w+)", t))
            _hdr_cache[path] = (n, re.findall(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', t, re.M))
        n, sub = _hdr_cache[path]
        names |= n
        todo += sub
    return names


def brace_depths(text):
    """Brace depth at every offset (strings, chars and comments skipped)."""
    depth, out, i, n = 0, [0] * (len(text) + 1), 0, len(text)
    while i < n:
        c = text[i]
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            for k in range(i, min(j + 1, n)):
                out[k] = depth
            i = j + 1
            continue
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                out[k] = depth
            i = j
            continue
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
        out[i] = depth
        i += 1
    return out


_depth_cache = {}


def at_file_scope(text, pattern):
    """True if pattern matches a line that is outside every function body."""
    key = id(text), len(text)
    if key not in _depth_cache:
        _depth_cache.clear()
        _depth_cache[key] = brace_depths(text)
    dep = _depth_cache[key]
    return any(dep[m.start()] == 0 for m in re.finditer(pattern, text, re.M))


def find_def(text, name):
    """(start, end) of a function definition of `name` in text, or None."""
    for m in re.finditer(r"^[^\n#;{}]*\b" + re.escape(name) + r"\s*\(", text, re.M):
        j = m.end()
        depth = 1
        while depth and j < len(text):
            depth += {"(": 1, ")": -1}.get(text[j], 0)
            j += 1
        k = j
        while k < len(text) and text[k] in " \t\r\n":
            k += 1
        if k < len(text) and text[k] == "{":
            depth, k = 0, k
            while True:
                if text[k] == "{":
                    depth += 1
                elif text[k] == "}":
                    depth -= 1
                    if depth == 0:
                        break
                k += 1
            return m.start(), k + 1
    return None


def widen_pragmas(text, start, end):
    """Grow (start, end) to include pragma pairs that wrap only this def."""
    while True:
        before = text[:start].rstrip("\n").rsplit("\n", 1)
        prev = before[-1].strip()
        after = text[end:].lstrip("\n").split("\n", 1)
        nxt = after[0].strip()
        mp = re.match(r"#pragma\s+(\w+)\s+(on|off|\d+)$", prev)
        ok = (mp and re.match(r"#pragma\s+%s\s+reset$" % mp.group(1), nxt)) or (
            prev == "#pragma push" and nxt == "#pragma pop"
        )
        if not ok:
            return start, end
        start = len(before[0]) + 1 if len(before) > 1 else 0
        end = len(text) - len(after[1]) if len(after) > 1 else len(text)


def main():
    fepor, our_src, funcs = sys.argv[1], sys.argv[2], sys.argv[3:]
    ours_n, _ = load_symbols(f"config/{VERSION}/symbols.txt")
    theirs_n, theirs_a = load_symbols(os.path.join(fepor, "config", VERSION, "symbols.txt"))
    splits = load_splits(os.path.join(fepor, "config", VERSION, "splits.txt"))

    def their_name(n):
        a = ours_n.get(n)
        t = theirs_a.get(a) if a is not None else None
        return t if t and re.match(r"^[A-Za-z_]\w*$", t) else n

    src = strip_comments(open(our_src).read())
    # rename only file-scope names (not struct members or locals that
    # happen to share a name with some symbol)
    top = {classify(t)[1] for k, t in top_level_items(src) if k == "code"} - {None}
    # block-scope declarations name globals too: prototypes and externs
    top |= set(re.findall(r"^\s*(?:extern\s+)?[A-Za-z_][\w\s\*]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*;", src, re.M))
    top |= set(re.findall(r"\bextern\s+[^;(]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;", src))
    top |= set(re.findall(r"\b((?:fn|lbl)_[0-9A-F]{8})\b", src))
    src = IDENT.sub(lambda m: their_name(m.group(0)) if m.group(0) in top else m.group(0), src)
    items = top_level_items(src)

    # pragma state in effect before each item
    table, active = [], []
    for kind, s in items:
        if kind == "pp":
            m = re.match(r"#pragma\s+(\w+)\s+(\S+)$", s)
            if m and m.group(2) == "reset":
                for i in range(len(active) - 1, -1, -1):
                    if active[i][0] == m.group(1):
                        del active[i]
                        break
            elif m and m.group(1) not in ("once",):
                active.append((m.group(1), s))
            continue
        k, name = classify(s)
        table.append((k, name, s, [p for _, p in active]))

    decls = {n: s for k, n, s, _ in table if k == "decl" and n}
    # enumerators of anonymous enums count as types named by each constant
    for i, (k, n, t, p) in enumerate(table):
        if k in ("enum", "typedef", "tag") and re.search(r"\benum\b[^{;]*\{", t):
            body = t[t.index("{") + 1 : t.rindex("}")]
            for c in re.findall(r"(?:^|,)\s*(\w+)", body):
                table.append(("enumc", c, t, p))
    types = {}
    for k, n, t, _ in table:
        if k in ("typedef", "tag", "enumc") and n:
            types.setdefault(n, []).append(t)
    types = {n: "\n".join(v) for n, v in types.items()}
    helpers = {n: (s, p) for k, n, s, p in table if k == "helper" and n}
    defs = {n: (s, p) for k, n, s, p in table if k == "func" and n}

    def ren_text(code, renames):
        return IDENT.sub(lambda m: renames.get(m.group(0), m.group(0)), code)

    file_scope = []

    def with_decls_text(code, own, renames, target=""):
        code = ren_text(code, renames)
        visible = header_names(fepor, target) if target else set()
        used = [
            d
            for d in decls
            if d != own
            and re.search(r"(?<![.>])\b%s\b" % re.escape(d), code)  # not a struct member
            # functions fepor's headers already declare: use their prototype
            and not (d in visible and re.search(r"\b%s\s*\(" % re.escape(d), decls[d]))
        ]
        if not used:
            return code
        i = code.index("{") + 1
        head, body = code[:i], code[i:]
        lines = []
        for d in used:
            decl = ren_text(decls[d], renames)
            is_func = re.search(r"\b%s\s*\(" % re.escape(d), decl)
            if not is_func and at_file_scope(target, r"^(?![ \t])(?!(?:return|goto|case|else|if|while|do|sizeof)\b)(?:[A-Za-z_]\w*[\s\*]+)+%s\s*(?:\[[^\]]*\])?\s*(?:=|;|:)" % re.escape(d)) and not decl.startswith("extern"):
                continue  # fepor's file already has this object (same TU)
            if not is_func and (decl.startswith("static") or re.search(r"\]\s*:\s*\(?\s*0x|\w\s*:\s*\(?\s*0x", decl)):
                file_scope.append(decl)
                continue
            if not is_func and not decl.startswith("extern"):
                # a definition in our TU: inside a function it must stay a
                # reference to the global object
                decl = "extern " + re.sub(r"\s*=.*;$", ";", decl, flags=re.S)
            m = re.match(r"extern\s+(.+?)\s*\b%s\b\s*(\[[^\]]*\])?\s*;$" % re.escape(d), decl)
            fds = list(re.finditer(r"^extern\b[^\n(]*\b%s\b[^\n]*;" % re.escape(d), target, re.M))
            # prefer a declaration with a complete type (arrays with a size)
            fds.sort(key=lambda x: not re.search(r"\[\s*\w+\s*\]", x.group(0)))
            fd = fds[0] if fds else None
            if m and fd:
                # fepor declares this object at file scope with another
                # type: repeat its declaration (it may come later in the
                # file) and use the object's address with our type
                t = m.group(1)
                if fd.group(0).strip() != decl.strip():
                    lines.append(f"\n    {fd.group(0).strip()}")
                else:
                    lines.append(f"\n    {decl}")
                    continue
                acc = f"(({t} *){d})" if m.group(2) else f"(*({t} *)&{d})"
                body = re.sub(r"\b%s\b" % re.escape(d), acc.replace("\\", "\\\\"), body)
                continue
            if is_func:
                decl = re.sub(r"^(static|inline)\s+(?:(static|inline)\s+)?", "", decl)
            lines.append(f"\n    {decl}")
        return head + "".join(lines) + body

    def insert_at(target, name):
        span = find_def(target, name)
        if span:
            return span[0]
        a = theirs_n.get(name, 0)
        later = sorted((x, n) for n, x in theirs_n.items() if x > a and find_def(target, n))
        return find_def(target, later[0][1])[0] if later else len(target)

    for f in funcs:
        file_scope.clear()
        tf = their_name(f)
        if tf not in defs and tf in helpers:
            # static in our TU, but a symbol of its own in fepor: keep its linkage
            hs, hp = helpers.pop(tf)
            defs[tf] = (re.sub(r"^\s*static\s+", "", hs), hp)
        if tf not in defs:
            sys.exit(f"{f}: no definition in {our_src}")
        addr = theirs_n[tf]
        unit = next((u for s, e, u in splits if s <= addr < e), None)
        if unit is None:
            sys.exit(f"{f}: {addr:08X} is not in a fepor source unit")
        path = os.path.join(fepor, "src", unit)
        target = open(path).read()
        body, pragmas = defs[tf]

        visible = header_names(fepor, target)
        # collect helpers / types / decls used (transitively)
        need_h, need_t, seen = [], [], set()

        def walk(code):
            for ident in IDENT.findall(code):
                if ident in seen:
                    continue
                seen.add(ident)
                if ident in helpers and ident != tf:
                    walk(helpers[ident][0])
                    need_h.append(ident)
                elif ident in BASE_TYPES:
                    continue
                elif ident in types:
                    walk(types[ident])
                    need_t.append(ident)
                elif ident in decls:
                    if not (ident in visible and re.search(r"\b%s\s*\(" % re.escape(ident), decls[ident])):
                        walk(decls[ident])

        walk(body)
        # source order is a valid declaration order (the walk is not, for
        # mutually referencing types)
        order = {n: i for i, (k, n, t, _) in reversed(list(enumerate(table))) if n}
        need_t.sort(key=lambda n: order.get(n, 0))
        need_h.sort(key=lambda n: order.get(n, 0))
        renames, reuse = {}, set()
        visible = header_names(fepor, target)
        for n in need_t:
            t = types[n]
            if "enum" in t and "{" in t:
                body_e = t[t.index("{") + 1 : t.rindex("}")]
                for c in re.findall(r"(?:^|,)\s*(\w+)", body_e):
                    if c in visible or re.search(r"\b%s\b" % re.escape(c), target):
                        renames[c] = f"{c}_{addr:08X}"
        for n in need_t + need_h:
            text = types[n] if n in types else helpers[n][0]
            if n in visible:
                renames[n] = f"{n}_{addr:08X}"
            elif re.search(r"\b%s\b" % re.escape(n), target):
                before = target[: insert_at(target, tf)]  # must be defined before our function
                at_col0 = lambda t: re.search(r"(?:^|\n)" + re.escape(t), before)
                if at_col0(ren_text(text, renames)) or at_col0(with_decls_text(text, n, renames)):
                    reuse.add(n)  # same definition already emitted (earlier export)
                else:
                    renames[n] = f"{n}_{addr:08X}"

        parts = []
        want = set(need_t) - reuse
        emitted = []
        for k, n, t, _ in table:
            if k in ("typedef", "tag", "enum") and (n in want or (re.search(r"\benum\b[^{;]*\{", t) and any(
                    c in want for c in re.findall(r"(?:^|,)\s*(\w+)", t[t.index("{") + 1 : t.rindex("}")])))):
                if t not in emitted:
                    emitted.append(t)
                    parts.append(ren_text(t, renames))
        for h in need_h:
            if h in reuse:
                continue
            hs = helpers[h][0]
            old = find_def(target, h)
            if old and "inline" not in hs[: hs.index("{")]:
                # a real (non-inline) function fepor already has: call theirs
                renames.pop(h, None)
                if old[0] > insert_at(target, tf):
                    proto = target[old[0] : old[1]]
                    parts.append(proto[: proto.index("{")].rstrip() + ";")
                continue
            parts.append(with_decls_text(hs, h, renames, target))
        body_out = with_decls_text(body, tf, renames, target)
        # callers elsewhere in fepor's file use fepor's parameter types: keep
        # those in the signature where they differ and convert inside
        old = find_def(target, tf)
        if old:
            old_params = split_params(target[old[0] : old[1]])
            head, rest = body_out.split("{", 1)
            new_params = split_params(body_out)
            simple = lambda t: re.fullmatch(r"[\w\s\*]+", t) and "register" not in t
            old_head = target[old[0] : old[1]]
            old_ret = old_head[: old_head.index(tf)].strip()
            new_ret = head[: head.index(tf)].strip()
            kind = lambda t: "ptr" if "*" in t else ("flt" if re.search(r"\b(f32|f64|float|double)\b", t) else "int")
            if (
                old_ret != new_ret
                and simple(old_ret)
                and simple(new_ret)
                and kind(old_ret) == kind(new_ret) == "int"
                and "asm" not in new_ret.split()
                and "static" not in new_ret.split()
                and "inline" not in new_ret.split()
            ):
                # keep fepor's return type too (their headers declare it)
                head = old_ret + " " + head[head.index(tf) :]
                body_out = head + "{" + rest
            if "asm" in head.split() or "__declspec" in head:
                old_params = []
            if (
                old_params
                and len(old_params) == len(new_params)
                and all(simple(t) for t, _ in old_params + new_params)
                and all(kind(o) == kind(n) != "flt" for (o, _), (n, _) in zip(old_params, new_params) if o.replace(" ", "") != n.replace(" ", ""))
            ):
                conv, sig = [], []
                for (ot, on), (nt, nn) in zip(old_params, new_params):
                    if ot.replace(" ", "") == nt.replace(" ", "") or not nn:
                        sig.append(f"{nt} {nn}".strip())
                    else:
                        star = lambda t: re.sub(r"\s*\*\s*$", " *", t)
                        sp = lambda t: "" if t.endswith("*") else " "
                        sig.append(f"{star(ot)}{sp(star(ot))}{nn}_")
                        conv.append(f"\n    {star(nt)}{sp(star(nt))}{nn} = ({nt.strip()}){nn}_;")
                if conv:
                    i = head.index("(", head.index(tf))
                    head = head[: i + 1] + ", ".join(sig) + ")"
                    body_out = head + " {" + "".join(conv) + rest
        parts.append(body_out)
        # file-scope statics of our TU that fepor's file does not have yet
        seen_fs = []
        for d in file_scope:
            # an object fepor knows by address lives in fepor's data: refer to
            # it, never define a second copy here
            m = re.match(r"static\s+(.*?)\b([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*(?:__attribute__.*)?;$", d.strip(), re.S)
            if m and m.group(2) in theirs_n:
                d = f"extern {m.group(1).strip()} {m.group(2)}{m.group(3)};"
            if d not in seen_fs:
                seen_fs.append(d)
        parts[-1:-1] = seen_fs
        file_scope.clear()
        out = "\n".join(parts)
        out = re.sub(r"\n[ \t]*\(void\)0\s*;", "", out)  # empty ASSERT expansions

        span = find_def(target, tf)
        if span:
            s, e = widen_pragmas(target, *span)
        else:
            # insert before the next function (by address) defined in the file
            later = sorted(
                (a, n) for n, a in theirs_n.items() if a > addr and find_def(target, n)
            )
            if later:
                s, _ = widen_pragmas(target, *find_def(target, later[0][1]))
            else:
                s = len(target)
            e = s
        # pragmas still in effect in the target file at this point would leak
        # into our function: set them back to our command-line defaults
        own = {re.match(r"#pragma\s+(\w+)", p).group(1) for p in pragmas}
        reset = [
            f"#pragma {n} {DEFAULTS[n]}"
            for n in pragma_state(target[:s])
            if n not in own and n in DEFAULTS
        ]
        unknown = [n for n in pragma_state(target[:s]) if n not in own and n not in DEFAULTS]
        if unknown:
            print(f"warning: {f}: pragmas active in target with unknown default: {unknown}")
        if pragmas or reset:
            out = "#pragma push\n" + "\n".join(reset + pragmas) + "\n" + out + "\n#pragma pop"
        if span:
            # pragma lines inside fepor's old body still apply to later code
            inner = re.findall(r"^[ \t]*#pragma[^\n]*", target[span[0] : span[1]], re.M)
            if inner:
                out += "\n" + "\n".join(l.strip() for l in inner)
            if not target[e:].startswith("\n"):
                out += "\n"
        else:
            out = ("\n\n" if e == len(target) else "") + out + "\n\n"
        target = target[:s] + out + target[e:]
        open(path, "w").write(target)
        print(f"{f} -> {tf} @ {addr:08X} in src/{unit}{' (new)' if not span else ''}")


if __name__ == "__main__":
    main()
