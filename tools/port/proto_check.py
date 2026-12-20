#!/usr/bin/env python3
"""Check the prototypes host_tu.py inserted (prototypes.tsv) against the original machine code.

host_tu.py gives a call without a prototype in scope (C's unprototyped `T f();` called with
arguments, or an undeclared callee in a C++ TU) the prototype of f's definition. MWCC compiled
these calls with C's default promotions (float -> double in f1.., integers in r3..); the host
now converts each argument to the definition's parameter type. That is what the callee reads
as long as the original passed every argument in the register class the definition expects.

For every row: the scope the prototype covers (unprototyped `T f();` at file scope: the
following functions up to the next file-scope declaration, minus those with a block-scope
declaration of their own; at block scope / undeclared: the enclosing function), its C functions
(a static inline helper missing from the asm stands for the functions that call it), and in
their original asm (build/GFEE01/asm) every `bl f` / `b f`. At each call a forward dataflow
over the function's CFG (a `bctr` reaches every block nothing else reaches: jump tables) says
for each argument register (r3-r10, f1-f8) where its value comes from on the paths to the
call: W written since the previous call, E the caller's own incoming register, R a previous
call's result (r3 / f1), X clobbered by a previous call. A register is `set` when no path has
X; it is a `strong` argument when written in the call's basic block and not read again before
the call (a dead write otherwise); written and then read, it may be a temporary.

The prototype's parameters give the registers the host call fills (int / pointer -> next GPR,
64-bit -> an aligned GPR pair, float / double -> next FPR), for as many parameters as the C
call has arguments (a lenient prototype `T f(a = 0, b = 0, ...)` defaults the others to 0; the
k-th C call of a function is paired with its k-th asm call when the counts agree).
Classification:

  match       every filled register is set in the original, no other register is a strong
              argument, and the callee (implicit_args flow arity) reads no register the host
              call leaves unfilled while the original set it
  mismatch    kind: class (a filled GPR not set and an unexpected FPR strong, or the reverse),
              fewer (filled registers the original did not set), more (unexpected strong
              registers: the original passed more), implicit (the callee reads a register the
              C call does not pass - fewer C arguments than the callee reads - but the
              original left the value there: the caller's own argument E or a call result R;
              the host passes nothing / 0. Fix: the missing argument in the C call)
  unresolved  no call site found (callee inlined in the original, intrinsic, ...)
  nocode      the call is in a static inline helper that nothing in the file calls
  stub        `long f(...)`: no C definition (host stub), nothing to compare

Usage: tools/port/proto_check.py [--rows TSV] [-o TSV] [--arity JSON] [-v]
       tools/port/proto_check.py --collect [-j N]   # rows from host_tu's fix loop itself:
            prototypes.tsv plus the lenient prototypes of unprototyped calls (which it omits)
            -> build/port-host/tu/prototypes_all.tsv (~80 s at -j 12)
  -> build/port-host/tu/proto_check.tsv (file, line, callee, prototype, params, class, kind,
     sites, callee_reads, detail) and a summary on stdout. --arity caches implicit_args.py
     --json output (recomputed when missing, ~45 s).
"""
import argparse
import collections
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.dirname(HERE))
import host_tu  # noqa: E402
import draft_triage as dt  # noqa: E402

ROOT = host_tu.ROOT
OUT = host_tu.OUT
GPR = ["r%d" % k for k in range(3, 11)]
FPR = ["f%d" % k for k in range(1, 9)]
ARGREGS = GPR + FPR
REGS = re.compile(r"\b(r\d+|f\d+)\b")
LBL = re.compile(r"\.L_([0-9A-F]{8})")


# ---------------------------------------------------------------- asm side

def srcs_dsts(mn, regs):
    """source / destination registers of one instruction (as implicit_args._sd)"""
    if mn.startswith("st") or mn.startswith("cmp") or mn in (
            "mtctr", "mtlr", "mtspr", "mtcrf", "dcbf", "dcbi", "dcbst", "dcbz", "icbi", "tw",
            "twi", "mtmsr", "mtfsf", "mtsr") or mn.startswith("psq_st") or mn.startswith("b"):
        if mn.startswith("stmw") or mn.startswith("stswi"):
            return regs[1:], []
        if re.match(r"st\w*ux?$", mn) and "u" in mn[2:]:
            return regs, regs[1:2]
        return regs, []
    if mn == "lmw":
        return regs[1:], []
    s, d = regs[1:], regs[:1]
    if mn in ("rlwimi", "insrwi", "inslwi"):
        s = regs
    if re.match(r"(lbzu|lhzu|lwzu|lhau|lfsu|lfdu|lbzux|lhzux|lwzux|lfsux|lfdux)$", mn):
        d = regs[:2]
    return s, d


def is_call(mn):
    return mn in ("bl", "bctrl", "blrl")


def cfg(ins):
    at = {pc: k for k, (pc, _) in enumerate(ins)}
    leaders = {0}
    for k, (pc, i) in enumerate(ins):
        mn, _, ops = i.partition(" ")
        if mn.startswith("b") and not is_call(mn):
            if k + 1 < len(ins):
                leaders.add(k + 1)
            m = LBL.search(ops)
            if m and int(m.group(1), 16) in at:
                leaders.add(at[int(m.group(1), 16)])
    starts = sorted(leaders)
    blocks = [(st, starts[n + 1] if n + 1 < len(starts) else len(ins)) for n, st in enumerate(starts)]
    bidx = {st: n for n, (st, en) in enumerate(blocks)}
    succs = []
    for st, en in blocks:
        mn, _, ops = ins[en - 1][1].partition(" ")
        m = LBL.search(ops)
        tgt = bidx.get(at.get(int(m.group(1), 16), -1)) if m else None
        if mn in ("blr", "bctr", "rfi") or (mn == "b" and not m):
            out = []
        elif mn == "b":
            out = [tgt]
        elif mn.startswith("b") and not is_call(mn) and not mn.endswith("lr") and not mn.endswith("ctr"):
            out = [tgt, bidx.get(en)]
        elif mn.startswith("b") and not is_call(mn):   # beqlr etc.
            out = [bidx.get(en)]
        else:
            out = [bidx.get(en)] if en < len(ins) else []
        succs.append([x for x in out if x is not None])
    # jump tables: a `bctr` block may go to every block nothing else reaches
    preds = {t for ss in succs for t in ss}
    orphans = [b for b in range(1, len(blocks)) if b not in preds]
    for b, (st, en) in enumerate(blocks):
        if ins[en - 1][1] == "bctr":
            succs[b] = succs[b] + orphans
    return blocks, succs


def step(state, mn, ops):
    """state: reg -> frozenset of origins (E entry, W written, R call result, X clobbered)"""
    if is_call(mn):
        for r in ARGREGS:
            state[r] = frozenset("R") if r in ("r3", "f1") else frozenset("X")
        return
    if mn.startswith("b"):
        return
    _, d = srcs_dsts(mn, REGS.findall(ops.split("#")[0]))
    for r in d:
        if r in state:
            state[r] = frozenset("W")


def call_states(ins, targets):
    """[(pc, mnemonic, {reg: (origins, temp)})] for every bl/b to one of targets"""
    blocks, succs = cfg(ins)
    IN = [None] * len(blocks)
    IN[0] = {r: frozenset("E") for r in ARGREGS}
    work = [0]
    while work:
        b = work.pop()
        st, en = blocks[b]
        s = dict(IN[b])
        for pc, i in ins[st:en]:
            mn, _, ops = i.partition(" ")
            step(s, mn, ops)
        for t in succs[b]:
            if IN[t] is None:
                IN[t] = dict(s)
                work.append(t)
            else:
                new = {r: IN[t][r] | s[r] for r in ARGREGS}
                if new != IN[t]:
                    IN[t] = new
                    work.append(t)
    out = []
    for b, (st, en) in enumerate(blocks):
        if IN[b] is None:
            continue
        s = dict(IN[b])
        temp = {}   # reg -> written in this block, then read before the call
        for pc, i in ins[st:en]:
            mn, _, ops = i.partition(" ")
            tgt = ops.strip()
            if mn in ("bl", "b") and tgt in targets:
                # temp: True (written in this block, then read), False (written in this
                # block, not read again: an argument), None (not written in this block)
                out.append((pc, mn, {r: (s[r], temp.get(r)) for r in ARGREGS}))
            sr, d = srcs_dsts(mn, REGS.findall(ops.split("#")[0])) if not mn.startswith("b") else ([], [])
            for r in sr:
                if r in temp:
                    temp[r] = True
            for r in d:
                if r in s:
                    temp[r] = False
            if is_call(mn):
                temp = {}
            step(s, mn, ops)
    return sorted(out)


# ---------------------------------------------------------------- C side

def parse_row(proto):
    """'unprototyped: (P)' / 'undeclared: RET NAME(P)' -> params text"""
    kind, _, rest = proto.partition(": ")
    rest = rest.strip()
    o = rest.find("(")
    d, k = 0, o
    for k in range(o, len(rest)):
        d += (rest[k] == "(") - (rest[k] == ")")
        if d == 0:
            break
    return kind, rest[:o].strip(), rest[o + 1:k]


def param_classes(params):
    """-> ([class...], variadic); class I (int/pointer), L (64-bit), F (float/double)"""
    ps, d, a = [], 0, 0
    for k, ch in enumerate(params):
        d += (ch == "(") - (ch == ")")
        if ch == "," and d == 0:
            ps.append(params[a:k])
            a = k + 1
    ps.append(params[a:])
    out, var = [], False
    for p in ps:
        p = re.sub(r"=\s*0\s*$", "", p.strip()).strip()
        if p in ("", "void"):
            continue
        if p == "...":
            var = True
            continue
        if "*" in p:
            out.append("I")
        elif re.search(r"\b(float|double|f32|f64)\b", p):
            out.append("F")
        elif re.search(r"\b(s64|u64|long\s+long)\b", p):
            out.append("L")
        else:
            out.append("I")
    return out, var


def expected_regs(classes):
    """argument registers of each parameter, in order ([] when it goes to the stack)"""
    g, f, out = 0, 0, []
    for c in classes:
        if c == "F":
            out.append([FPR[f]] if f < 8 else [])
            f += 1
        elif c == "L":
            g += g % 2   # pairs start at r3, r5, r7, r9
            out.append([GPR[k] for k in (g, g + 1) if k < 8])
            g += 2
        else:
            out.append([GPR[g]] if g < 8 else [])
            g += 1
    return out


FUNC_OPEN = re.compile(r"\)\s*(?:const\s*)?(?:__attribute__\s*\(\([^)]*\)\)\s*)?$")


class CFile:
    def __init__(self, path):
        self.path = path
        self.text = open(os.path.join(ROOT, path), errors="replace").read()
        self.m = host_tu.mask_text(self.text)
        self.line_at = []
        self.funcs = []   # (name, start, end) offsets of the body braces
        self._scan()

    def _scan(self):
        m = self.m
        stack = []
        for k, c in enumerate(m):
            if c == "{":
                stack.append(k)
            elif c == "}" and stack:
                o = stack.pop()
                head = m[max(0, o - 400):o]
                if FUNC_OPEN.search(head) and not any(f[1] < o < f[2] for f in self.funcs[-1:]):
                    # matching ( of the parameter list
                    p = head.rstrip()
                    p = re.sub(r"(const|__attribute__\s*\(\([^)]*\)\))\s*$", "", p).rstrip()
                    d, j = 0, len(p) - 1
                    while j >= 0:
                        d += (p[j] == ")") - (p[j] == "(")
                        if d == 0:
                            break
                        j -= 1
                    nm = re.search(r"([A-Za-z_][\w:~]*)\s*$", p[:j])
                    if nm and nm.group(1).split("::")[-1] not in host_tu.C_KEYWORDS | {"switch", "while", "if", "for"}:
                        self.funcs.append((nm.group(1), o, k))
        # keep outermost bodies only
        self.funcs.sort(key=lambda f: f[1])
        outer = []
        for f in self.funcs:
            if outer and outer[-1][1] < f[1] < outer[-1][2]:
                continue
            outer.append(f)
        self.funcs = outer
        self.nl = [k for k, c in enumerate(self.text) if c == "\n"]

    def is_inline(self, f):
        st = max(self.m.rfind(c, 0, f[1] - 1) for c in ";}") + 1
        hd = self.m[st:f[1]]
        return re.search(r"\binline\b", hd[:hd.find(f[0].split("::")[-1] + "(") if f[0] in hd else len(hd)]) is not None

    def has_decl(self, a, b, name):
        """a declaration of name in m[a:b] (statement-initial type words before it)"""
        for mm in re.finditer(r"(?<![\w.>])%s\s*\(" % re.escape(name), self.m[a:b]):
            p = a + mm.start()
            st = max(self.m.rfind(c, a, p) for c in ";{}") + 1
            pre = self.m[max(st, a):p]
            if re.fullmatch(r"\s*(extern\s+(\"C\"\s+)?)?(static\s+)?[A-Za-z_][\w\s\*]*", pre) and \
                    not re.search(r"\b(return|else|do|case|goto)\b", pre):
                return p
        return None

    def decl_scope(self, line, name):
        """functions an unprototyped declaration on this line covers: its own function (block
        scope), or the following functions up to the next file-scope declaration, except those
        with a block-scope declaration of their own"""
        f = self.func_at(line)
        if f:
            return [f]
        p = self.offset(line + 1)
        out = []
        prev_end = p
        for g in self.funcs:
            if g[1] < p:
                continue
            if self.has_decl(prev_end, g[1], name) is not None and out:
                break
            prev_end = g[2]
            if self.calls(g, name) and self.has_decl(g[1], g[2], name) is None:
                out.append(g)
        return out

    def offset(self, line):
        return 0 if line <= 1 else self.nl[line - 2] + 1

    def func_at(self, line):
        p = self.offset(line)
        for f in self.funcs:
            if f[1] <= p <= f[2]:
                return f
        return None

    def call_nargs(self, f, name):
        """argument count of every call of name in f's body"""
        out = []
        for mm in re.finditer(r"(?<![\w.>])%s\s*\(" % re.escape(name), self.m[f[1]:f[2]]):
            j = f[1] + mm.end()
            p = f[1] + mm.start()
            st = max(self.m.rfind(c, 0, p) for c in ";{}") + 1
            pre = self.m[st:p]
            if re.fullmatch(r"\s*(extern\s+(\"C\"\s+)?)?(static\s+)?[A-Za-z_][\w\s\*]*", pre) and \
                    not re.search(r"\b(return|else|do|case|goto)\b", pre):
                continue   # a declaration
            d, k, n, empty = 1, j, 0, True
            while k < len(self.m) and d:
                ch = self.m[k]
                if ch in "([{":
                    d += 1
                elif ch in ")]}":
                    d -= 1
                elif ch == "," and d == 1:
                    n += 1
                if d and not ch.isspace():
                    empty = False
                k += 1
            out.append(0 if empty else n + 1)
        return out

    def calls(self, f, name):
        return [mm.start() for mm in re.finditer(r"(?<![\w.>])%s\s*\(" % re.escape(name), self.m[f[1]:f[2]])]


_ASM = None


def asm():
    global _ASM
    if _ASM is None:
        _ASM = dt.asm_index()
    return _ASM


def asm_names(cf, f, seen=None):
    """asm functions that hold the code of C function f (itself, or for an inline helper /
    C++ method name the functions that call it / the mangled symbol)"""
    seen = seen if seen is not None else set()
    name = f[0]
    if name in seen:
        return []
    seen.add(name)
    if name in asm():
        return [name]
    short = name.split("::")[-1]
    if "::" in name:
        cls = name.split("::")[-2]
        cand = [n for n in asm() if n.startswith(short + "__") and cls in n]
        if cand:
            return cand
    out = []
    for g in cf.funcs:
        if g is not f and cf.calls(g, short):
            out += asm_names(cf, g, seen)
    return out


# ---------------------------------------------------------------- checking

def judge(passed, st, var, reads):
    """-> (ok, kind, detail). passed: the registers the host call fills from the C arguments;
    reads: the callee's own argument registers (flow arity)"""
    def isset(r):
        o, _t = st[r]
        return "X" not in o
    def strong(r):
        o, t = st[r]
        return o == frozenset("W") and t is False
    missing = [r for r in passed if not isset(r)]
    extra = [r for r in ARGREGS if r not in passed and strong(r)]
    if var:
        extra = []   # arguments past the named parameters go to the variadic area
    # an expected register the original only inherited (caller's own argument / a call's
    # result) while it wrote a register of the other class: count it as missing
    weak = [r for r in passed if r not in missing and "W" not in st[r][0]]
    if any(w[0] != e[0] for w in weak for e in extra):
        missing += [w for w in weak if any(w[0] != e[0] for e in extra)]
    # registers the callee reads that the host call does not fill from a C argument (none,
    # or a defaulted parameter = 0), but the original call left set: an implicit argument
    implicit = [r for r in reads if r not in passed and r not in extra and isset(r)]
    if not missing and not extra and not implicit:
        return True, "match", ""
    if not missing and not extra:
        return False, "implicit", "callee reads %s, set by the original call [%s]" % (
            ",".join(implicit), " ".join(regs_str_one(st, r) for r in implicit))
    mg = [r for r in missing if r[0] == "r"]
    mf = [r for r in missing if r[0] == "f"]
    eg = [r for r in extra if r[0] == "r"]
    ef = [r for r in extra if r[0] == "f"]
    if (mg and ef) or (mf and eg):
        kind = "class"
    elif missing and not extra:
        kind = "fewer"
    elif extra and not missing:
        kind = "more"
    else:
        kind = "mixed"
    det = []
    if missing:
        det.append("not set: " + ",".join(missing))
    if extra:
        det.append("extra: " + ",".join(extra))
    if implicit:
        det.append("implicit: " + ",".join(implicit))
    return False, kind, "; ".join(det)


def regs_str_one(st, r):
    o, t = st[r]
    s = "".join(sorted(o))
    return r + ("" if s == "W" and t is False else "(" + s + ("t" if t else "") + ")")


def regs_str(st):
    return " ".join(regs_str_one(st, r) for r in ARGREGS if "X" not in st[r][0])


def _report(src):
    os.environ["HTU_NO_SLOT32"] = "1"
    r = host_tu.process(src, False)
    return [(src, l, n, why) for k, n, l, why in r["report"] if k == "proto"] + \
        [(src, l, n, "unprototyped-lenient" + why.split("differs", 1)[1]) for k, n, l, why in r["report"]
         if k == "proto-lenient" and why.startswith("unprototyped")]


def collect(j):
    from concurrent.futures import ProcessPoolExecutor
    host_tu.def_index()
    rows = set()
    with ProcessPoolExecutor(j) as ex:
        for res in ex.map(_report, host_tu.default_files(), chunksize=4):
            rows.update(res)
    path = os.path.join(OUT, "prototypes_all.tsv")
    with open(path, "w") as fh:
        fh.write("file\tline\tfunction\tprototype\n")
        for row in sorted(rows):
            fh.write("%s\t%d\t%s\t%s\n" % row)
    return path


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--arity", default=os.path.join(OUT, "arity.json"))
    ap.add_argument("--rows", default=os.path.join(OUT, "prototypes.tsv"))
    ap.add_argument("-o", default=os.path.join(OUT, "proto_check.tsv"))
    ap.add_argument("-v", action="store_true")
    ap.add_argument("--collect", action="store_true",
                    help="run host_tu's fix loop on every file and check all inserted prototypes, "
                         "including the lenient ones of unprototyped calls (not in prototypes.tsv)")
    ap.add_argument("-j", type=int, default=os.cpu_count())
    a = ap.parse_args()
    if a.collect:
        a.rows = collect(a.j)
    if not os.path.exists(a.arity):
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "implicit_args.py"), "--json", a.arity],
                       stdout=subprocess.DEVNULL, check=True, cwd=ROOT)
    arity = json.load(open(a.arity))
    rows = [l.rstrip("\n").split("\t") for l in open(a.rows)][1:]
    files = {}
    res = []
    for path, line, callee, proto in rows:
        line = int(line)
        callee = re.sub(r"__h\d+$", "", callee)   # alias names (host_tu alias-*) of one symbol
        if path not in files:
            files[path] = CFile(path)
        cf = files[path]
        kind, _ret, params = parse_row(proto)
        classes, var = param_classes(params)
        per = expected_regs(classes)
        if kind.startswith("unprototyped"):   # the line of `T f();`: its scope
            scope = cf.decl_scope(line, callee)
        else:
            f = cf.func_at(line)
            scope = [f] if f else []
        names = []
        for f in scope:
            for n in asm_names(cf, f):
                if n not in names:
                    names.append(n)
        sites = []
        for n in names:
            for pc, mn, st in call_states(asm()[n], {callee}):
                sites.append((n, pc, mn, st))
        ar = arity.get(callee)
        reads = "%d+%df" % tuple(ar) if ar else "?"
        pclass = "".join(classes) + ("..." if var else "")
        if classes == [] and var:
            res.append((path, line, callee, proto, pclass, "stub", "no C definition: host stub",
                        len(sites), reads, ""))
            continue
        if not names and scope and all(cf.is_inline(f) for f in scope):
            res.append((path, line, callee, proto, pclass, "nocode", "inline helper never called in this file",
                        0, reads, "scope " + ",".join(f[0] for f in scope)))
            continue
        if not sites:
            res.append((path, line, callee, proto, pclass, "unresolved",
                        "no call site" if names else "no asm function", 0, reads,
                        "scope " + ",".join(f[0] for f in scope) if scope else "no enclosing function"))
            continue
        rd = ([r for r in GPR[:ar[0]]] + [r for r in FPR[:ar[1]]]) if ar else []
        # the host fills the parameters the C call has arguments for (fewest of the calls in
        # scope); a lenient prototype (`= 0, ...`) defaults the rest to 0
        # (the k-th call of a function in C <-> its k-th call in the asm when the counts agree)
        ncs = [n for f in scope for n in cf.call_nargs(f, callee)]
        nc0 = min(ncs) if ncs else len(classes)
        site_nc = {}
        for f in scope:
            fs = [x for x in sites if x[0] == f[0]]
            cn = cf.call_nargs(f, callee)
            if fs and len(fs) == len(cn):
                site_nc.update({(x[0], x[1]): n for x, n in zip(fs, cn)})
        bad = []
        for n, pc, mn, st in sites:
            nc = site_nc.get((n, pc), nc0)
            passed = [r for rs in per[:nc] for r in rs]
            ok, k, det = judge(passed, st, var or nc > len(classes), rd)
            if not ok:
                bad.append((k, "%s@%08X %s [%s]" % (n, pc, det, regs_str(st))))
        if not bad:
            res.append((path, line, callee, proto, pclass, "match", "", len(sites), reads, ""))
        else:
            kinds = sorted({k for k, _ in bad})
            res.append((path, line, callee, proto, pclass, "mismatch", "/".join(kinds), len(sites), reads,
                        "%d/%d sites: " % (len(bad), len(sites)) + " | ".join(d for _, d in bad[:3])))
    with open(a.o, "w") as fh:
        fh.write("file\tline\tcallee\tprototype\tparams\tclass\tkind\tsites\tcallee_reads\tdetail\n")
        for r in res:
            fh.write("\t".join(str(x) for x in r) + "\n")
    c = collections.Counter(r[5] for r in res)
    print("rows %d: match %d, mismatch %d, unresolved %d, nocode %d, stub %d" % (
        len(res), c["match"], c["mismatch"], c["unresolved"], c["nocode"], c["stub"]))
    for cls in ("mismatch", "unresolved", "nocode", "stub"):
        k = collections.Counter(r[6] for r in res if r[5] == cls)
        print("  %s: %s" % (cls, ", ".join("%s %d" % kv for kv in k.most_common())))
    byc = collections.Counter((r[2], r[3].split(": ", 1)[1], r[6], r[8]) for r in res if r[5] == "mismatch")
    print("mismatching callees (rows):")
    for (cal, pr, k, rd), n in byc.most_common(None if a.v else 40):
        print("  %4d  %-10s reads %-6s %s" % (n, k, rd, pr if cal in pr else cal + " " + pr))
    print("->", os.path.relpath(a.o, ROOT))


if __name__ == "__main__":
    main()
