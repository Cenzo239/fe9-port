#!/usr/bin/env python3
"""Check that C is functionally plausible against the original, without matching bytes.

Compiles one file and compares each function with the original disassembly:
  - calls: same targets, same counts
  - indirect calls (bctrl): same count
  - global data: same .data/.bss/.sdata symbols referenced
  - memory offsets not on the stack, and compare/immediate constants: mostly the same
  - size: within --size-tolerance of the original

This catches wrong calls, wrong fields and wrong constants. It's evidence, not proof:
a swapped branch or a wrong comparison direction can still pass.

--args also compares call arguments: for every call (the k-th call of each target,
indirect calls in order) the highest argument register (r3-r10, f1-f8) written in
the straight-line code before it. A call whose original sets more argument registers
than ours usually means a dropped argument (m2c drafts with unprototyped calls or
vtable calls written as `f()`). Heuristic: arguments set in an earlier block or
passed through unchanged are not seen.

--strides flags pointer increments (`addi rX, rX, imm`) where ours steps 2/4/8 times
the original's: a typed pointer advanced by a byte count (m2c's `f32 *p; p += 0x54;`).

Usage: tools/check_equiv.py file.c [-v] [--fepor] [--cc GC/2.6] [--args] [--strides]

Ported from the Radiant Dawn project; flags as in check_func.py (cflags_game,
or cflags_fepor for files under src/fepor or with --fepor). For the stronger
register/schedule classification use check_regs.py.
Exit code is 0 only when every function that exists in the original passes.
"""
import argparse
import collections
import glob
import os
import re
import shlex
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_func as cf  # noqa: E402

ASM_GLOB = os.path.join(cf.ROOT, "build/GFEE01/asm/**/*.s")
DTK = os.path.join(cf.ROOT, "build/tools/dtk")
_INDEX = None

CALL_RE = re.compile(r"\b(bl|b)\s+([A-Za-z_@][\w@$.]*)")
SYM_RE = re.compile(r"\b(lbl_[0-9A-F]+)")
OFFSET_RE = re.compile(r"\s(-?0x[0-9a-fA-F]+|\d+)\((r\d+)\)")
CMP_RE = re.compile(r"\b(cmpwi|cmplwi|li|lis|subic|mulli|andi\.|ori|oris|xori)\b[^#\n]*?,\s*(-?0x[0-9a-fA-F]+|-?\d+)\s*$", re.M)
STRIP_RE = re.compile(r"/\*.*?\*/")


def asm_index():
    global _INDEX
    if _INDEX is None:
        _INDEX = {}
        for path in glob.glob(ASM_GLOB, recursive=True):
            text = open(path).read()
            for m in re.finditer(r"^\.fn (\S+?), \w+\n(.*?)^\.endfn \1$", text, re.M | re.S):
                _INDEX[m.group(1)] = m.group(2)
    return _INDEX


def data_sections():
    """symbol -> section, for telling mutable globals from pooled constants."""
    out = {}
    for line in open(cf.SYMBOLS):
        m = re.match(r"^(\S+) = (\S+):0x", line)
        if m:
            out[m.group(1)] = m.group(2)
    return out


def features(body, sections):
    lines = [STRIP_RE.sub("", ln).strip() for ln in body.split("\n")]
    insns = [ln for ln in lines if ln and not ln.startswith((".", "#")) and not ln.endswith(":")]
    calls = collections.Counter()
    data = set()
    offsets = collections.Counter()
    imms = collections.Counter()
    bctrl = 0
    for ln in insns:
        op = ln.split()[0]
        if op == "bctrl":
            bctrl += 1
        m = CALL_RE.match(ln)
        # _savegpr_N/_restgpr_N only depend on how many saved registers the allocator used.
        if m and not m.group(2).startswith((".L", "lbl_", "_savegpr_", "_restgpr_", "_savefpr_", "_restfpr_")):
            calls[m.group(2)] += 1
        for sym in SYM_RE.findall(ln):
            if sections.get(sym) in (".data", ".bss", ".sdata", ".sbss", ".sbss2"):
                data.add(sym)
        m = OFFSET_RE.search(ln)
        if m and m.group(2) not in ("r1", "r2", "r13", "r0") and "@" not in ln:
            offsets[int(m.group(1), 0)] += 1
        m = CMP_RE.search(ln)
        if m and "@" not in ln and op != "subic":
            imms[int(m.group(2), 0) & 0xFFFF] += 1
    return {"size": len(insns), "calls": calls, "data": data, "offsets": offsets, "imms": imms, "bctrl": bctrl}


NOT_DEST = ("st", "cmp", "b", "mt", "tw", "dcb", "icbi", "sync", "isync", "crclr", "crset", "crxor", "nop", "fcmp")


def call_args(body):
    """[(target, max int arg reg, max float arg reg)] per call, in order.

    An argument register counts when it is written in the straight-line code
    before the call and not read again before it (a register read in between
    was a temporary)."""
    lines = [STRIP_RE.sub("", ln).strip() for ln in body.split("\n")]
    out = []
    live = set()
    for ln in lines:
        if not ln or ln.startswith((".", "#")):
            continue
        if ln.endswith(":"):
            live = set()
            continue
        parts = ln.replace(",", " ").replace("(", " ").replace(")", " ").split()
        op = parts[0]
        if op == "bctrl" or (op == "bl" and len(parts) > 1):
            tgt = "<indirect>" if op == "bctrl" else parts[1]
            if not tgt.startswith(("_savegpr_", "_restgpr_", "_savefpr_", "_restfpr_")):
                ints = [int(r[1:]) - 2 for r in live if r[0] == "r"]
                flts = [int(r[1:]) for r in live if r[0] == "f"]
                out.append((tgt, max(ints, default=0), max(flts, default=0)))
            live = set()
            continue
        if op.startswith("b"):
            live = set()
            continue
        dest_first = not op.startswith(NOT_DEST) and len(parts) >= 2
        srcs = parts[2:] if dest_first else parts[1:]
        for r in srcs:
            live.discard(r)
        if dest_first:
            d = parts[1]
            if re.fullmatch(r"r([3-9]|10)", d) or re.fullmatch(r"f[1-8]", d):
                live.add(d)
            else:
                live.discard(d)
    return out


def compare_args(ours_body, orig_body, ordered=False):
    """Calls where the original writes more argument registers than ours.

    By default the calls of each target are compared as multisets (both sides sorted),
    so calls that the compiler emitted in a different order (switch cases, hoisted
    blocks) don't show up; ordered=True compares the k-th call with the k-th call."""
    def group(lst):
        g = collections.defaultdict(list)
        for t, i, f in lst:
            g[t].append((i, f))
        return g
    go, gr = group(call_args(ours_body)), group(call_args(orig_body))
    bad = []
    for tgt, lst in gr.items():
        mine = go.get(tgt, [])
        if ordered:
            pairs = list(zip(mine, lst))
        else:
            n = min(len(mine), len(lst))
            mi_s = sorted((i for i, _ in mine), reverse=True)[:n]
            or_s = sorted((i for i, _ in lst), reverse=True)[:n]
            mf_s = sorted((f for _, f in mine), reverse=True)[:n]
            of_s = sorted((f for _, f in lst), reverse=True)[:n]
            pairs = [((a, b), (c, d)) for a, b, c, d in zip(mi_s, mf_s, or_s, of_s)]
        for k, ((mi, mf), (i, f)) in enumerate(pairs):
            if i > mi or f > mf:
                bad.append(f"{tgt}#{k + 1} int {mi}<{i}" if i > mi else f"{tgt}#{k + 1} float {mf}<{f}")
    return bad


INC_RE = re.compile(r"^addi\s+(r\d+),\s*(r\d+),\s*(-?0x[0-9a-fA-F]+|-?\d+)$")


def strides(body):
    """Pointer/counter increments `addi rX, rX, imm` (same register, not r1)."""
    out = collections.Counter()
    for ln in body.split("\n"):
        ln = STRIP_RE.sub("", ln).strip()
        m = INC_RE.match(ln)
        if m and m.group(1) == m.group(2) and m.group(1) not in ("r1", "r2", "r13"):
            out[int(m.group(3), 0)] += 1
    return out


def compare_strides(ours_body, orig_body):
    """Increments ours has where the original has a 2x/4x/8x smaller (or larger) one:
    typed-pointer arithmetic with a byte offset (`f32 *p; p += 0x10`), m2c's favourite."""
    a, b = strides(ours_body), strides(orig_body)
    extra, missing = a - b, b - a
    bad = []
    for v in sorted(extra):
        for k in (2, 4, 8):
            if v % k == 0 and (v // k) in missing:
                bad.append(f"{v}={k}x{v // k}")
                break
    return bad


def similarity(a, b):
    total = sum((a | b).values())
    return 1.0 if not total else sum((a & b).values()) / total


def compare(name, ours, orig, size_tol):
    problems = []
    if ours["calls"] != orig["calls"]:
        missing = orig["calls"] - ours["calls"]
        extra = ours["calls"] - orig["calls"]
        if missing or extra:
            problems.append(f"calls: missing {dict(missing)} extra {dict(extra)}")
    if ours["bctrl"] != orig["bctrl"]:
        problems.append(f"indirect calls: {ours['bctrl']} vs {orig['bctrl']}")
    if ours["data"] != orig["data"]:
        problems.append(f"data: missing {sorted(orig['data'] - ours['data'])[:5]} extra {sorted(ours['data'] - ours['data'] & orig['data'])[:5]}")
    # Register allocation and inlining shift these a little, so small differences are fine.
    if sum(orig["offsets"].values()) >= 4 and similarity(ours["offsets"], orig["offsets"]) < 0.7:
        problems.append(f"field offsets differ: missing {dict(orig['offsets'] - ours['offsets'])} extra {dict(ours['offsets'] - orig['offsets'])}")
    elif sum(orig["offsets"].values()) < 4 and set(orig["offsets"]) - set(ours["offsets"]):
        problems.append(f"field offsets missing: {sorted(set(orig['offsets']) - set(ours['offsets']))}")
    if sum(orig["imms"].values()) >= 4 and similarity(ours["imms"], orig["imms"]) < 0.6:
        problems.append(f"constants differ: missing {dict(orig['imms'] - ours['imms'])} extra {dict(ours['imms'] - orig['imms'])}")
    elif sum(orig["imms"].values()) < 4 and set(orig["imms"]) - set(ours["imms"]):
        problems.append(f"constants missing: {sorted(set(orig['imms']) - set(ours['imms']))}")
    ratio = ours["size"] / max(1, orig["size"])
    if abs(ratio - 1) > size_tol and abs(ours["size"] - orig["size"]) > 6:
        problems.append(f"size: {ours['size']} instructions vs {orig['size']}")
    return problems


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("source")
    ap.add_argument("--cc", default=None)
    ap.add_argument("--fepor", action="store_true", default=None)
    ap.add_argument("--extra", default="")
    ap.add_argument("--size-tolerance", type=float, default=0.35)
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("--args", action="store_true", help="also compare argument registers per call")
    ap.add_argument("--strides", action="store_true", help="also flag pointer increments scaled by 2/4/8 (typed pointer + byte offset)")
    ap.add_argument("--ordered", action="store_true", help="--args: compare the k-th call with the k-th call (default: per-target multisets)")
    args = ap.parse_args()

    # Built files: compiler and flags from build.ninja (fepor units need -lang=c, SDK units GC/1.2.5n).
    nf = None
    if args.fepor is None and args.cc is None:
        import check_regs
        nf = check_regs.ninja_flags(args.source)
    if args.fepor is None:
        args.fepor = os.path.abspath(args.source).startswith(os.path.join(cf.ROOT, "src/fepor") + os.sep)
    if nf:
        ccname, flags = nf
    else:
        ccname, flags = args.cc or "GC/2.6", (cf.FEPOR_FLAGS if args.fepor else cf.DEFAULT_FLAGS)
    cc = os.path.join(cf.ROOT, "build/compilers", ccname, "mwcceppc.exe")
    tmp = tempfile.mkdtemp(prefix="equiv_")
    try:
        obj = os.path.join(tmp, "out.o")
        r = subprocess.run([cf.WIBO, cc, *shlex.split(flags), *shlex.split(args.extra), "-c", args.source, "-o", obj],
                           cwd=cf.ROOT, capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(obj):
            print(r.stdout + r.stderr)
            print("COMPILE FAILED")
            return 2
        dis = os.path.join(tmp, "out.s")
        d = subprocess.run([DTK, "elf", "disasm", obj, dis], capture_output=True, text=True)
        if not os.path.exists(dis):
            print(d.stdout + d.stderr)
            print("DISASM FAILED")
            return 2
        text = open(dis).read()
    finally:
        pass
    sections = data_sections()
    index = asm_index()
    all_ok = True
    checked = 0
    for m in re.finditer(r"^\.fn (\S+?), \w+\n(.*?)^\.endfn \1$", text, re.M | re.S):
        name = m.group(1)
        if name not in index:
            continue
        checked += 1
        problems = compare(name, features(m.group(2), sections), features(index[name], sections), args.size_tolerance)
        if args.args:
            bad = compare_args(m.group(2), index[name], args.ordered)
            if bad:
                problems.append("call args: " + ", ".join(bad[:8]) + (" ..." if len(bad) > 8 else ""))
        if args.strides:
            bad = compare_strides(m.group(2), index[name])
            if bad:
                problems.append("strides: " + ", ".join(bad))
        if problems:
            all_ok = False
            print(f"  FAIL {name}")
            for p in problems:
                print(f"       {p}")
        else:
            print(f"  PASS {name}")
    shutil.rmtree(tmp, ignore_errors=True)
    if not checked:
        print("no functions from the original found in this file")
        return 1
    print("EQUIV" if all_ok else "NOT EQUIV")
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
