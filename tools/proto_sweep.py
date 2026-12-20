#!/usr/bin/env python3
"""Give unprototyped callees in m2c drafts the float parameters they take.

m2c declares callees as `T fn_X();`. In C an unprototyped call promotes f32
arguments to double (int->float conversions come out as `fsub` instead of
`fsubs`, `frsp` disappears), and m2c often passes integer temporaries that
merely happen to sit in r5/r6 as extra arguments (fn_8013EF00). For every
such callee that reads floating-point argument registers on entry (found by a
linear scan of its assembly up to the first call/return), this tries
prototypes `T fn_X(<n int>, <n float>)` with f32 or f64 floats, and in each
call drops surplus arguments in front of the float ones. A variant is kept
when check_func reports fewer differing words for the file (no function that
matched stops matching).

Usage: tools/proto_sweep.py FILE... [-w]
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import lit_sweep  # noqa: E402  (score/ok helpers)
import fnasm  # noqa: E402

READ_ALL = re.compile(r"^(st|cmp|mt|tw|dcb|icbi|psq_st)")
STOP = re.compile(r"^(bl|blr|b|bctr|bctrl|rfi)$")


_FNS = None


def fn_lines(name):
    global _FNS
    if _FNS is None:
        import glob
        _FNS = {}
        for path in glob.glob(os.path.join(fnasm.ASM, "**/*.s"), recursive=True):
            text = open(path, errors="replace").read()
            for m in re.finditer(r"^\.fn (\S+?), .*?^\.endfn \1$", text, re.S | re.M):
                _FNS.setdefault(m.group(1), m.group(0))
    t = _FNS.get(name)
    return fnasm.compact(t).splitlines()[1:] if t else None


def entry_params(name):
    """(n_int, n_float) argument registers read before written on entry."""
    lines = fn_lines(name)
    if not lines:
        return None
    written = set()
    rd_i, rd_f = set(), set()
    for ln in lines:
        m = re.match(r"\s*([a-z_.0-9]+)\s*(.*)$", ln)
        if not m or ln.strip().startswith(".") or ln.strip().endswith(":"):
            continue
        op, rest = m.group(1), m.group(2)
        if STOP.match(op):
            break
        regs = re.findall(r"\b([rf])(\d+)\b", rest)
        if not regs:
            continue
        if READ_ALL.match(op) or op.startswith("b"):
            srcs, dst = regs, []
        else:
            srcs, dst = regs[1:], regs[:1]
            if op in ("stwu", "lwzu", "lbzu", "lhzu", "lfsu", "lfdu"):
                srcs = regs
        for k, n in srcs:
            n = int(n)
            if (k, n) in written:
                continue
            if k == "r" and 3 <= n <= 10:
                rd_i.add(n)
            if k == "f" and 1 <= n <= 8:
                rd_f.add(n)
        for k, n in dst:
            written.add((k, int(n)))
    ni = max(rd_i) - 2 if rd_i else 0
    nf = max(rd_f) if rd_f else 0
    return ni, nf


def split_args(s, start):
    """Arguments of the call whose '(' is at s[start]; returns (list, end)."""
    depth, i, cur, out = 0, start, "", []
    while i < len(s):
        c = s[i]
        if c == "(":
            depth += 1
            if depth > 1:
                cur += c
        elif c == ")":
            depth -= 1
            if depth == 0:
                if cur.strip():
                    out.append(cur.strip())
                return out, i
            cur += c
        elif c == "," and depth == 1:
            out.append(cur.strip())
            cur = ""
        else:
            cur += c
        i += 1
    return None, None


def apply(text, name, ret, ni, nf, ftype):
    params = ", ".join(["M2C_UNK"] * ni + [ftype] * nf) or "void"
    text = re.sub(r"^(\s*)%s\s+%s\(\);" % (re.escape(ret), name), r"\g<1>%s %s(%s);" % (ret, name, params),
                  text, flags=re.M)
    out, pos = "", 0
    for m in re.finditer(r"\b%s\s*\(" % name, text):
        if m.start() < pos:
            continue
        line_start = text.rfind("\n", 0, m.start()) + 1
        if re.match(r"\s*(extern\s+)?[\w\s\*]+\b%s\s*\(" % name, text[line_start:m.end()]) and \
                text[line_start:m.start()].strip() and not re.search(r"[=(,;]|\breturn\b", text[line_start:m.start()]):
            continue  # the declaration itself
        args, end = split_args(text, m.end() - 1)
        if args is None:
            continue
        need = ni + nf
        if len(args) > need:
            args = args[:ni] + args[len(args) - nf:] if nf else args[:ni]
        elif len(args) < need:
            return None
        out += text[pos:m.end() - 1] + "(" + ", ".join(args) + ")"
        pos = end + 1
    return out + text[pos:]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+")
    ap.add_argument("-w", action="store_true")
    a = ap.parse_args()
    for f in a.files:
        text = open(f).read()
        decls = re.findall(r"^\s*([\w][\w \*]*?)\s+(fn_[0-9A-F]{8})\(\);", text, re.M)
        cands = []
        for ret, name in decls:
            p = entry_params(name)
            if p and p[1] > 0:
                cands.append((ret, name, p))
        if not cands:
            continue
        fepor = "/fepor/" in os.path.abspath(f)
        base = lit_sweep.score(f, text, None, fepor)
        if base is None or base[0] == 0:
            continue
        best, bt = base, text
        for ret, name, (ni, nf) in cands:
            for ftype in ("f32", "f64"):
                cand = apply(bt, name, ret, ni, nf, ftype)
                if cand is None or cand == bt:
                    continue
                s = lit_sweep.score(f, cand, None, fepor)
                if lit_sweep.ok(s, best):
                    best, bt = s, cand
                    break
        tag = "MATCH" if best[0] == 0 else ("better" if best[0] < base[0] else "same")
        print("%-6s %s %d -> %d %s" % (tag, f, base[0], best[0], [c[1] for c in cands]), flush=True)
        if a.w and bt is not text:
            open(f, "w").write(bt)


if __name__ == "__main__":
    main()
