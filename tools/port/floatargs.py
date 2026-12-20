"""floatargs.py: host_tu pass "floatargs" (P4, docs/port/P7_APP.md round 4).

m2c drafts sometimes call a function with more arguments than its definition has: values that
were only left in r4.. (GPRs) on the console, listed before the float arguments (f1..). The
console ignores them. On the host the call goes through the definition's prototype (host_tu
declares unprototyped callees with the definition's parameter types, extra arguments variadic),
so a stray int lands in the first float parameter and every float argument shifts by one
(fn_801DCD3C -> fn_800067BC: the save dialog drawn at scale 2).

For calls to fn_XXXXXXXX whose definition has float parameters and which pass MORE arguments
than it has, the arguments are rebuilt the way the PowerPC ABI assigns them: the integer /
pointer arguments in order to the integer / pointer parameters, the float arguments in order to
the float parameters, leftovers dropped. An argument counts as float when it mentions a float
literal, an f32 / f64 cast or field, a local declared f32 / f64, or a label that symbols.txt marks
data:float / data:double. Calls where the split does not give enough of either kind are left
alone. The rewritten call must compile: when the TU declares the callee with the draft's own
argument list (the extra int as an int parameter), the arm64 ABI already puts ints and floats in
separate registers, the rewrite then fails to compile and the call stays as it is.
"""
import os
import re

_FLOAT_LBL = None
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))


def float_labels():
    global _FLOAT_LBL
    if _FLOAT_LBL is None:
        _FLOAT_LBL = set()
        f = os.path.join(ROOT, "config", "GFEE01", "symbols.txt")
        if os.path.exists(f):
            for l in open(f, errors="replace"):
                if "data:float" in l or "data:double" in l:
                    _FLOAT_LBL.add(l.split("=", 1)[0].strip())
    return _FLOAT_LBL


FLOAT_TYPE = r"(?:f32|f64|float|double)"
FLOAT_LIT = re.compile(r"(?<![\w.])(?:\d+\.\d*|\.\d+)(?:[eE][-+]?\d+)?f?(?![\w.])|\b\d+(?:\.\d*)?[eE][-+]?\d+f?\b")
CALL_RX = re.compile(r"\b(fn_[0-9A-F]{8})\s*\(")


def is_float_param(t):
    return re.match(r"^\s*(?:const\s+)?" + FLOAT_TYPE + r"\s*$", t) is not None


def args_of(m, j):
    """m[j] == '(' -> (list of (start, end), index of ')') or None"""
    d = 0
    out = []
    a = j + 1
    for k in range(j, len(m)):
        ch = m[k]
        if ch in "([{":
            d += 1
        elif ch in ")]}":
            d -= 1
            if d == 0:
                if m[a:k].strip() or out:
                    out.append((a, k))
                return out, k
        elif ch == "," and d == 1:
            out.append((a, k))
            a = k + 1
    return None


def apply(lines, src, lang, fixes, report, proto_of, mask_text, compile_tu, raw=False):
    text = "\n".join(lines)
    m = mask_text(text)
    fvars = set(re.findall(r"\b" + FLOAT_TYPE + r"\s+(?:\*\s*)?(\w+)\s*[;,=)\[]", m))
    flbl = float_labels()

    def floaty(a):
        if re.search(r"\(\s*" + FLOAT_TYPE + r"\s*\)", a) or re.search(r"\b" + FLOAT_TYPE + r"\s*\*", a):
            return True
        if FLOAT_LIT.search(a):
            return True
        for w in re.findall(r"\b[A-Za-z_]\w*\b", a):
            if w in fvars or w in flbl:
                return True
        return False

    edits = []
    for mm in CALL_RX.finditer(m):
        name = mm.group(1)
        pr = proto_of(name)
        if not pr or not pr[1] or pr[1] == "void" or "..." in pr[1]:
            continue
        params = [p.strip() for p in pr[1].split(",")]
        if not any(is_float_param(p) for p in params):
            continue
        r = args_of(m, mm.end() - 1)
        if not r:
            continue
        spans, close = r
        if len(spans) <= len(params):
            continue
        # a declaration / definition, not a call: `T fn_X(T a, ...)`
        ls = m.rfind("\n", 0, mm.start()) + 1
        pre = m[ls:mm.start()]
        if re.match(r"^\s*(?:extern\s+(?:\"C\"\s+)?)?(?:static\s+)?[\w\s\*<>:]+\s*\**\s*$", pre) and not re.search(
                r"\b(return|else|case)\b|[=(,!&|?:+\-]\s*$", pre) and pre.strip():
            continue
        args = [text[s:e].strip() for s, e in spans]
        ints = [a for a in args if not floaty(mask_text(a))]
        flts = [a for a in args if floaty(mask_text(a))]
        ni = sum(1 for p in params if not is_float_param(p))
        nf = len(params) - ni
        if len(ints) < ni or len(flts) < nf:
            report.append(("floatargs-skip", name, 0, ", ".join(args)[:80]))
            continue
        ii = iter(ints[:ni])
        ff = iter(flts[:nf])
        new = [next(ff) if is_float_param(p) else next(ii) for p in params]
        if new == args[:len(params)] and len(args) == len(params):
            continue
        edits.append((mm.end(), close, ", ".join(new)))
    if not edits:
        return lines

    def build(es):
        t = text
        for a, b, s in sorted(es, reverse=True):
            t = t[:a] + s + t[b:]
        return t.split("\n")

    cand = build(edits)
    ok, _d = compile_tu(cand, src, lang, raw)

    if ok:
        fixes["floatargs"] += len(edits)
        return cand
    good = []
    for e in edits:
        ok, _d = compile_tu(build(good + [e]), src, lang, raw)
        if ok:
            good.append(e)
        else:
            report.append(("floatargs-reject", "", 0, text[e[0]:e[1]][:80]))
    if good:
        fixes["floatargs"] += len(good)
        return build(good)
    return lines
