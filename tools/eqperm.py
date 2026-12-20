#!/usr/bin/env python3
"""Small source-level permuter for equivalent (regs/sched/remat) near misses.

  tools/eqperm.py score FILE fn            differing instructions of fn (full text, registers count)
  tools/eqperm.py diff FILE fn             side-by-side of the differing rows
  tools/eqperm.py perm FILE fn [-n N] [-j J] [--seed S] [--time SEC]
        random hill climb over the text of fn's definition in FILE; the best version goes to
        build/match/eqperm/<fn>.c (the function text only) and is printed when it is exact.
  tools/eqperm.py try FILE fn BODYFILE     score FILE with fn's definition replaced by BODYFILE
  tools/eqperm.py apply FILE fn BODYFILE   write that replacement into FILE
With EQ_BLIND=1 the score ignores registers (r0, r2-r31, f*): for drafts that should become
regs/sched-equivalent rather than exact.

The file is compiled with the flags build.ninja uses for it (check_regs.ninja_flags), cut
after fn (later functions can't change fn's code). Mutations: swap adjacent declarations or
simple statements, swap operands of commutative operators, flip comparisons, `!x` <-> `x == 0`,
split `T a = e;` into `T a; a = e;`. An exact result proves itself (same bytes as the original);
check it with check_regs.py / the build afterwards. The source file is never written.
"""
import concurrent.futures
import difflib
import os
import random
import re
import shlex
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_func as c  # noqa: E402
import check_regs  # noqa: E402
import draft_triage as dt  # noqa: E402

ROOT = c.ROOT
OUT = os.path.join(ROOT, "build/match/eqperm")
BLIND = bool(os.environ.get("EQ_BLIND"))


def find_def(text, fn):
    """(start, end) of fn's definition (from the start of its line to the closing brace)."""
    for m in re.finditer(r"^[^\n;{}#]*\b%s\s*\(" % re.escape(fn), text, re.M):
        prefix = text[m.start():m.end()].rsplit(fn, 1)[0]
        if re.search(r"[(=!<>&|]|\breturn\b", prefix):
            continue  # a call inside an expression (`if (fn_X(...)`), not a definition
        i = text.find("{", m.end())
        semi = text.find(";", m.end())
        if i < 0:
            return None  # only prototypes from here on
        if i < 0 or (0 <= semi < i and ")" in text[m.end():semi] and "(" not in text[text.rfind(")", m.end(), semi):semi]):
            # prototype, not a definition
            if 0 <= semi < i:
                continue
        depth = 0
        j = i
        while j < len(text):
            ch = text[j]
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
                if depth == 0:
                    return m.start(), j + 1
            j += 1
    return None


def rel(fnlist):
    base = fnlist[0][0]
    out = []
    for pc, ins in fnlist:
        ins = re.sub(r"\.L_([0-9A-F]+)", lambda m: ".L+%X" % (int(m.group(1), 16) - base), ins)
        ins = re.sub(r'"?@\d+"?', "@K", ins)
        ins = re.sub(r"(@K|lbl_8036[0-9A-F]+)@sda21", "K@sda21", ins)
        if BLIND:
            # EQ_BLIND=1: registers do not count (aim at regs/sched-equivalent drafts)
            ins = re.sub(r"\b(?:r(?:[02-9]|[12]\d|3[01])|f\d+)\b", "R", ins)
        out.append(ins)
    return out


def compile_text(src, text, tmpdir):
    nf = check_regs.ninja_flags(src)
    if nf:
        cc, flags = nf
    else:
        cc, flags = "GC/2.6", (c.FEPOR_FLAGS if check_regs.is_fepor(src) else c.DEFAULT_FLAGS)
    extra = "-i %s" % shlex.quote(os.path.dirname(os.path.abspath(src)))
    compiler = os.path.join(ROOT, "build/compilers", cc, "mwcceppc.exe")
    path = os.path.join(tmpdir, os.path.basename(src))
    open(path, "w").write(text)
    obj = os.path.join(tmpdir, "out.o")
    if os.path.exists(obj):
        os.remove(obj)
    r = subprocess.run([c.WIBO, compiler, *shlex.split(flags), *shlex.split(extra), "-c", path, "-o", obj],
                       cwd=ROOT, capture_output=True, text=True, stdin=subprocess.DEVNULL)
    if r.returncode != 0 or not os.path.exists(obj):
        if os.environ.get("EQ_DEBUG"):
            print(r.stdout[-3000:], r.stderr[-2000:])
        return None
    s = os.path.join(tmpdir, "out.s")
    subprocess.run([dt.DTK, "elf", "disasm", obj, s], capture_output=True, stdin=subprocess.DEVNULL)
    return dt.parse_fns(open(s, errors="replace").read())


_ORIG = {}


def orig(fn):
    if fn not in _ORIG:
        _ORIG[fn] = rel(dt.asm_index()[fn])
    return _ORIG[fn]


def score_fns(fns, fn):
    if fns is None or fn not in fns:
        return 9999
    a, b = rel(fns[fn]), orig(fn)
    d = 0
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag != "equal":
            d += max(i2 - i1, j2 - j1)
    return d


class Unit:
    def __init__(self, src, fn):
        self.src, self.fn = src, fn
        text = open(src).read()
        se = find_def(text, fn)
        if se is None:
            raise SystemExit("%s: no definition of %s" % (src, fn))
        self.pre = text[:se[0]]
        self.body = text[se[0]:se[1]]
        # keep the rest only up to the next line (pragma resets after the function don't matter)

    def full(self, body):
        return self.pre + body + "\n"

    def score(self, body, tmpdir):
        return score_fns(compile_text(self.src, self.full(body), tmpdir), self.fn)


# ---- mutations -------------------------------------------------------------------------

TOK = re.compile(r"\s+|//[^\n]*|/\*.*?\*/|0x[0-9A-Fa-f]+[uUlL]*|\d+\.?\d*[fFuUlL]*|[A-Za-z_]\w*|->|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|.", re.S)
DECL = re.compile(r"^\s*(?:register\s+|const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+)*(?:s8|u8|s16|u16|s32|u32|s64|u64|f32|f64|int|char|short|long|float|double|void|BOOL|bool|[A-Z]\w*)\b[\s*]*\w+\s*(?:\[[^\]]*\])?\s*(?:=[^;]*)?;\s*$")
STMT_BAD = re.compile(r"\b(if|else|for|while|do|switch|case|default|return|goto|break|continue)\b|[{}]|^\s*#|:\s*$")


def lines_of(body):
    return body.split("\n")


def m_swap_lines(body, rng, decl):
    ls = lines_of(body)
    cand = []
    for i in range(1, len(ls) - 2):
        a, b = ls[i], ls[i + 1]
        if decl:
            if DECL.match(a) and DECL.match(b):
                cand.append(i)
        else:
            if a.strip().endswith(";") and b.strip().endswith(";") and not STMT_BAD.search(a) and \
                    not STMT_BAD.search(b) and not DECL.match(a) and not DECL.match(b):
                cand.append(i)
    if not cand:
        return None
    i = rng.choice(cand)
    ls[i], ls[i + 1] = ls[i + 1], ls[i]
    return "\n".join(ls)


def m_split_init(body, rng):
    ls = lines_of(body)
    cand = [i for i, l in enumerate(ls) if DECL.match(l) and "=" in l and "[" not in l.split("=")[0]]
    if not cand:
        return None
    i = rng.choice(cand)
    l = ls[i]
    lhs, rhs = l.split("=", 1)
    name = re.findall(r"\w+", lhs)[-1]
    ind = re.match(r"\s*", l).group(0)
    ls[i] = lhs.rstrip() + ";"
    # put the assignment after the last declaration of the block
    j = i + 1
    while j < len(ls) and DECL.match(ls[j]):
        j += 1
    ls.insert(j, "%s%s =%s" % (ind, name, rhs))
    return "\n".join(ls)


def toks(s):
    return [m.group(0) for m in TOK.finditer(s)]


def operand_end(t, i):
    """index after the primary/postfix expression starting at t[i] (skipping spaces)."""
    n = len(t)
    while i < n and t[i].isspace():
        i += 1
    if i >= n:
        return None
    if t[i] in ("*", "&", "!", "-", "~"):
        e = operand_end(t, i + 1)
        return e
    if t[i] == "(":
        d = 0
        while i < n:
            if t[i] == "(":
                d += 1
            elif t[i] == ")":
                d -= 1
                if d == 0:
                    i += 1
                    break
            i += 1
        # a cast is followed by an operand
        if i < n and (re.match(r"[\w(*&]", t[i]) and not t[i].isspace()):
            return operand_end(t, i)
    elif re.match(r"[\w.]", t[i]):
        i += 1
    else:
        return None
    while i < n:
        if t[i] in (".", "->") and i + 1 < n:
            i += 2
        elif t[i] in ("[", "("):
            op, cl = t[i], "]" if t[i] == "[" else ")"
            d = 0
            while i < n:
                if t[i] == op:
                    d += 1
                elif t[i] == cl:
                    d -= 1
                    if d == 0:
                        i += 1
                        break
                i += 1
        elif t[i] in ("++", "--"):
            i += 1
        else:
            break
    return i


COMM = {"+", "*", "&", "|", "^", "==", "!="}
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
BEFORE_OK = {"(", ",", "=", "return", "&&", "||", "?", ":", "!", ";", "{", "+=", "-=", "|=", "&=", "^=", "*="}
AFTER_OK = {")", ",", ";", "]", "&&", "||", "?", ":"}


def m_operands(body, rng):
    t = toks(body)
    cand = []
    for i, x in enumerate(t):
        if x in COMM or x in FLIP:
            # left operand: scan back for a start position s with operand_end(t, s) == i (modulo spaces)
            j = i - 1
            while j >= 0 and t[j].isspace():
                j -= 1
            le = j + 1
            found = None
            for s in range(j, max(-1, j - 40), -1):
                if t[s].isspace():
                    continue
                e = operand_end(t, s)
                if e is not None and e == le:
                    p = s - 1
                    while p >= 0 and t[p].isspace():
                        p -= 1
                    if p >= 0 and t[p] in BEFORE_OK:
                        found = s
                if t[s] in (";", "{", "}"):
                    break
            if found is None:
                continue
            k = i + 1
            re_ = operand_end(t, k)
            if re_ is None:
                continue
            q = re_
            while q < len(t) and t[q].isspace():
                q += 1
            if q >= len(t) or t[q] not in AFTER_OK:
                continue
            cand.append((found, le, i, re_))
    if not cand:
        return None
    s, le, i, e = rng.choice(cand)
    left = "".join(t[s:le]).strip()
    right = "".join(t[i + 1:e]).strip()
    op = t[i]
    if op in FLIP:
        op = FLIP[op]
    return "".join(t[:s]) + right + " " + op + " " + left + "".join(t[e:])


def m_not(body, rng):
    opts = []
    for m in re.finditer(r"!\s*([A-Za-z_][\w.>\-\[\]]*(?:\([^()]*\))?)(?=\s*[)&|])", body):
        opts.append((m.start(), m.end(), "%s == 0" % m.group(1)))
    for m in re.finditer(r"\(\s*([A-Za-z_][\w.>\-\[\]]*)\s*==\s*0\s*\)", body):
        opts.append((m.start(), m.end(), "(!%s)" % m.group(1)))
    for m in re.finditer(r"\(\s*([A-Za-z_][\w.>\-\[\]]*)\s*!=\s*0\s*\)", body):
        opts.append((m.start(), m.end(), "(%s)" % m.group(1)))
    if not opts:
        return None
    s, e, r = rng.choice(opts)
    return body[:s] + r + body[e:]


INT_TYPES = ["s8", "u8", "s16", "u16", "s32", "u32"]


def m_type(body, rng):
    ls = lines_of(body)
    cand = [i for i, l in enumerate(ls) if DECL.match(l) and re.match(r"\s*(s8|u8|s16|u16|s32|u32)\s+\w+\s*[;=]", l)]
    if not cand:
        return None
    i = rng.choice(cand)
    m = re.match(r"(\s*)(s8|u8|s16|u16|s32|u32)\b", ls[i])
    nt = rng.choice([t for t in INT_TYPES if t != m.group(2)])
    ls[i] = m.group(1) + nt + ls[i][m.end():]
    return "\n".join(ls)


def m_cast(body, rng):
    opts = []
    for m in re.finditer(r"\*\((s8|u8|s16|u16) \*\)", body):
        t = m.group(1)
        o = {"s8": "u8", "u8": "s8", "s16": "u16", "u16": "s16"}[t]
        opts.append((m.start(), m.end(), "(%s)*(%s *)" % (t, o)))
    for m in re.finditer(r"\((s8|u8|s16|u16)\)\s*\*\((s8|u8|s16|u16) \*\)", body):
        opts.append((m.start(), m.end(), "*(%s *)" % m.group(1)))
    if not opts:
        return None
    s, e, r = rng.choice(opts)
    return body[:s] + r + body[e:]


MUTS = [
    (1, m_type),
    (1, m_cast),
    (3, lambda b, r: m_swap_lines(b, r, True)),
    (2, lambda b, r: m_swap_lines(b, r, False)),
    (3, m_operands),
    (1, m_not),
    (1, m_split_init),
]


def mutate(body, rng):
    for _ in range(20):
        tot = sum(w for w, _ in MUTS)
        x = rng.uniform(0, tot)
        for w, f in MUTS:
            x -= w
            if x <= 0:
                break
        nb = f(body, rng)
        if nb and nb != body:
            return nb
    return None


def perm(src, fn, n, jobs, seed, tlimit, start=None):
    u = Unit(src, fn)
    if start:
        u.body = open(start).read()
    rng = random.Random(seed)
    os.makedirs(OUT, exist_ok=True)
    tmps = [tempfile.mkdtemp(dir=os.path.join(ROOT, "build/tmp")) for _ in range(jobs)]
    base = u.score(u.body, tmps[0])
    print("%s: base score %d" % (fn, base), flush=True)
    best, best_s = u.body, base
    cur, cur_s = u.body, base
    seen = {u.body}
    t0 = time.time()
    it = 0
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        while it < n and time.time() - t0 < tlimit:
            cands = []
            for k in range(jobs):
                b = cur
                for _ in range(rng.choice((1, 1, 1, 2, 3))):
                    nb = mutate(b, rng)
                    if nb:
                        b = nb
                if b not in seen:
                    seen.add(b)
                    cands.append(b)
            if not cands:
                it += 1
                continue
            res = list(ex.map(lambda a: (u.score(a[1], tmps[a[0]]), a[1]), enumerate(cands)))
            it += len(cands)
            for s, b in res:
                if s < best_s:
                    best, best_s = b, s
                    open(os.path.join(OUT, fn + ".c"), "w").write(b)
                    print("  iter %d: score %d" % (it, s), flush=True)
                if s <= cur_s or rng.random() < 0.02:
                    cur, cur_s = b, s
            if best_s == 0:
                break
            if rng.random() < 0.01:
                cur, cur_s = best, best_s
    print("%s: best %d (base %d) after %d tries" % (fn, best_s, base, it))
    if best_s < base:
        print("".join(difflib.unified_diff(u.body.splitlines(True), best.splitlines(True), "old", "new")))
    return best_s, base


def main():
    a = sys.argv[1:]
    if len(a) < 3:
        print(__doc__)
        return 1
    cmd, src, fn = a[0], a[1], a[2]
    os.chdir(ROOT)
    check_regs.ninja_flags(src)
    os.makedirs(os.path.join(ROOT, "build/tmp"), exist_ok=True)
    if cmd in ("score", "try", "diff"):
        u = Unit(src, fn)
        body = open(a[3]).read() if len(a) > 3 else u.body
        with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, "build/tmp")) as t:
            fns = compile_text(src, u.full(body), t)
            print(score_fns(fns, fn))
            if cmd != "score" and fns and fn in fns:
                for l in difflib.unified_diff(rel(fns[fn]), orig(fn), "ours", "orig", lineterm="", n=2):
                    print(l)
        return 0
    if cmd == "apply":
        text = open(src).read()
        se = find_def(text, fn)
        body = open(a[3]).read().rstrip("\n")
        open(src, "w").write(text[:se[0]] + body + text[se[1]:])
        print("replaced %s in %s" % (fn, src))
        return 0
    if cmd == "perm":
        def opt(k, d):
            return type(d)(a[a.index(k) + 1]) if k in a else d
        s, b = perm(src, fn, opt("-n", 2000), opt("-j", 6), opt("--seed", 1), opt("--time", 600.0), opt("--start", ""))
        return 0 if s == 0 else 2
    print(__doc__)
    return 1


if __name__ == "__main__":
    sys.exit(main())
