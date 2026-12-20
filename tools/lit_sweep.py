#!/usr/bin/env python3
"""Try float literals in place of `extern f32/f64 lbl_...` .sdata2 constants.

MWCC schedules a pooled literal differently from a load of an extern
(MATCHING.md: fn_8005FA14, fn_80067304), and m2c always writes the extern.
For each FILE, every .sdata2 float/double symbol it references is replaced
by its value (read from main.dol), first all together, then greedily one at
a time; a variant is kept when check_func reports fewer differing words for
the file's non-matching functions (or a match).

Usage: tools/lit_sweep.py FILE... [-w] [--only fn,fn] [--fepor] [--in-funcs]
  -w writes improved files back (only full matches unless --keep-better).
  --in-funcs (with --only) substitutes only inside the bodies of the --only functions and
  scores every function of the file, so other (exact) functions keep their externs.
"""
import argparse
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import dolread  # noqa: E402

SYMS = {}
for line in open(os.path.join(ROOT, "config/GFEE01/symbols.txt")):
    m = re.match(r"(lbl_[0-9A-F]{8}) = \.sdata2:0x([0-9A-F]+);.*data:(float|double)", line)
    if m:
        SYMS[m.group(1)] = (int(m.group(2), 16), m.group(3))


def literal(name):
    a, kind = SYMS[name]
    if kind == "float":
        v = struct.unpack(">f", dolread.rd(a, 4))[0]
        for p in range(6, 12):
            s = "%.*g" % (p, v)
            if struct.unpack(">f", struct.pack(">f", float(s)))[0] == v:
                break
        if "e" not in s and "." not in s and "inf" not in s and "nan" not in s:
            s += ".0"
        return None if ("inf" in s or "nan" in s) else "%sf" % s
    v = struct.unpack(">d", dolread.rd(a, 8))[0]
    s = repr(v)
    return None if ("inf" in s or "nan" in s) else s


def score(path, text, only, fepor):
    ext = os.path.splitext(path)[1]
    tmp = os.path.join(os.path.dirname(path), "lit_tmp_%d%s" % (os.getpid(), ext))
    open(tmp, "w").write(text)
    cmd = [sys.executable, os.path.join(ROOT, "tools/check_func.py"), tmp]
    if only:
        cmd += ["--only", ",".join(only)]
    if fepor:
        cmd.append("--fepor")
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    os.unlink(tmp)
    if "COMPILE FAILED" in r.stdout or r.returncode not in (0, 1):
        return None
    tot = 0
    funcs = {}
    for m in re.finditer(r"^  (OK|DIFF)\s+(\S+?)[: ]", r.stdout, re.M):
        funcs.setdefault(m.group(2), 0)
    for m in re.finditer(r"^  DIFF (\S+): (?:size 0x([0-9A-F]+), want 0x([0-9A-F]+))?", r.stdout, re.M):
        pass
    for fn in funcs:
        w = re.search(r"^  DIFF %s: (\d+) of \d+ words" % re.escape(fn), r.stdout, re.M)
        sz = re.search(r"^  DIFF %s: size" % re.escape(fn), r.stdout, re.M)
        if w:
            funcs[fn] = int(w.group(1)) + (1000 if sz else 0)
        elif sz:
            funcs[fn] = 2000
    tot = sum(funcs.values())
    return tot, funcs


def ok(s, best):
    """Better in total and no function that matched stops matching."""
    if s is None or s[0] >= best[0]:
        return False
    return all(s[1].get(fn, 0) == 0 for fn, v in best[1].items() if v == 0)


def bodies(text, fns):
    """(start, end) of the bodies of the named function definitions."""
    out = []
    for fn in fns:
        for m in re.finditer(r"(?m)^[A-Za-z_][^\n;=(]*\b%s\s*\([^;{}]*\)\s*\{" % re.escape(fn), text):
            i = m.end(); d = 1
            while d and i < len(text):
                d += {"{": 1, "}": -1}.get(text[i], 0); i += 1
            out.append((m.end(), i))
    return out


def subst(text, names, within=None):
    if within:
        rs = bodies(text, within)
        out, last = [], 0
        for a, b in sorted(rs):
            out.append(text[last:a]); out.append(subst(text[a:b], names)); last = b
        out.append(text[last:])
        return "".join(out)
    for n in names:
        lit = literal(n)
        text = re.sub(r"^[^\n]*\bextern\b[^\n;]*\b%s\b[^\n]*;[^\n]*\n" % n,
                      lambda m: m.group(0) if "," in m.group(0) else "", text, flags=re.M)
        text = "".join(l if re.search(r"\bextern\b", l) else
                       re.sub(r"(?<![&\w])%s\b" % n, "(%s)" % lit, l)
                       for l in text.splitlines(True))
    return text


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+")
    ap.add_argument("-w", action="store_true")
    ap.add_argument("--keep-better", action="store_true")
    ap.add_argument("--only")
    ap.add_argument("--fepor", action="store_true")
    ap.add_argument("--in-funcs", action="store_true")
    a = ap.parse_args()
    only = a.only.split(",") if a.only else None
    for f in a.files:
        text = open(f).read()
        body = re.sub(r"^[^\n]*\bextern\b[^\n]*\n", "", text, flags=re.M)
        within = only if (a.in_funcs and only) else None
        sc_only = None if within else only
        if within:
            body = "".join(body[x:y] for x, y in bodies(body, within))
        names = sorted({n for n in re.findall(r"\blbl_[0-9A-F]{8}\b", body)
                        if n in SYMS and literal(n) and not re.search(r"&\s*%s\b" % n, body)})
        if not names:
            continue
        a.fepor = a.fepor or "/fepor/" in os.path.abspath(f)
        base = score(f, text, sc_only, a.fepor)
        if base is None or base[0] == 0:
            continue
        best, bt = base, text
        cand = subst(text, names, within)
        s = score(f, cand, sc_only, a.fepor)
        if ok(s, best):
            best, bt = s, cand
        for n in names:
            if n not in bt:
                continue
            cand = subst(bt, [n], within)
            if cand == bt:
                continue
            s = score(f, cand, sc_only, a.fepor)
            if ok(s, best):
                best, bt = s, cand
        tag = "MATCH" if best[0] == 0 else ("better" if best[0] < base[0] else "same")
        print("%-6s %s %d -> %d %s" % (tag, f, base[0], best[0], names), flush=True)
        if a.w and bt is not text and (best[0] == 0 or a.keep_better):
            open(f, "w").write(bt)


if __name__ == "__main__":
    main()
