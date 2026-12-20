#!/usr/bin/env python3
"""Compare switch jump tables of a draft with the original, case by case.

For every jump table of a function (ours: the compiler's `@N` tables, original:
`jumptable_X`), the case blocks are summarised by what they do: the calls (bl
targets) and global symbols referenced from the case label until the block
leaves (b / blr / bctr), following fall-through. Tables are paired in the order
the function first references them; cases are paired by index.

A case whose summary differs is reported; when another case of ours has exactly
the original's summary the report says which (a likely swapped case). Blocks that
reference nothing (pure arithmetic, returns of constants) compare their
immediates (`li` values) instead. It's a heuristic like check_equiv.py: shared
tails and compiler block reordering can make equal code look different, so read
the asm before changing anything.

Usage: tools/check_switch.py FILE [-v] [--fepor] [--cc GC/x]
Exit 0 when every compared case matches.
"""
import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_equiv as ce  # noqa: E402
import check_func as cf  # noqa: E402

ADDR_RE = re.compile(r"^/\* ([0-9A-F]{8}) ")
FN_RE = re.compile(r"^\.fn (\S+?), \w+\n(.*?)^\.endfn \1$", re.M | re.S)


def parse_body(body):
    """[(addr, label_or_None, insn)] with labels attached to the next instruction."""
    out = []
    pending = []
    for ln in body.split("\n"):
        s = ln.strip()
        if not s:
            continue
        if s.endswith(":") and not s.startswith("/*"):
            pending.append(s[:-1])
            continue
        m = ADDR_RE.match(s)
        if not m:
            continue
        insn = ce.STRIP_RE.sub("", s).strip()
        out.append((int(m.group(1), 16), pending, insn))
        pending = []
    return out


def summary(insns, start, labels, limit=80, ncalls=1):
    """First calls, symbols and li immediates from insns[start], following
    fall-through and unconditional `b` (so different block layouts compare equal)."""
    calls, syms, imms = [], [], []
    k = start
    jumps = 0
    steps = 0
    while 0 <= k < len(insns) and steps < limit and len(calls) < ncalls:
        steps += 1
        insn = insns[k][2]
        parts = insn.replace(",", " ").split()
        k += 1
        if not parts:
            continue
        op = parts[0]
        if op == "bl" and len(parts) > 1:
            calls.append(parts[1])
        for sym in re.findall(r"\b(lbl_[0-9A-F]+|fn_[0-9A-F]+)", insn):
            # pooled constants (.sdata2/.rodata) are named locally in our objects: skip them
            if op != "bl" and (sym.startswith("fn_") or _sections().get(sym) in (".data", ".bss", ".sdata", ".sbss")):
                syms.append(sym)
        if op == "li" and len(parts) >= 3:
            imms.append(parts[2])
        if op in ("blr", "bctr"):
            break
        if op == "b" and len(parts) > 1:
            if parts[1] in labels and jumps < 4:
                k = labels[parts[1]]
                jumps += 1
                continue
            break
    return tuple(calls), tuple(sorted(set(syms))), tuple(imms[:4])


def table_refs(insns):
    """Table names in the order the function first references them."""
    seen = []
    for _, _, insn in insns:
        for t in re.findall(r"(jumptable_[0-9A-F]+|\"@\d+\")@ha", insn):
            if t not in seen:
                seen.append(t)
    return seen


_STARTS = {}
_SECT = None


def _sections():
    global _SECT
    if _SECT is None:
        _SECT = ce.data_sections()
    return _SECT


def fn_start(fn):
    if fn not in _STARTS:
        body = ce.asm_index().get(fn, "")
        m = re.search(r"/\* ([0-9A-F]{8}) ", body)
        _STARTS[fn] = int(m.group(1), 16) if m else 0
    return _STARTS[fn]


def orig_tables():
    """jumptable name -> [(fn, offset)] from the original data asm."""
    out = {}
    for path in ce.glob.glob(os.path.join(cf.ROOT, "build/GFEE01/asm/**/*.s"), recursive=True):
        text = open(path).read()
        if "jumptable_" not in text:
            continue
        for m in re.finditer(r"^\.obj (jumptable_[0-9A-F]+), \w+\n(.*?)^\.endobj \1", text, re.M | re.S):
            ents = re.findall(r"\.4byte (\w+)\+0x([0-9A-F]+)|\.4byte (\w+)$|\.rel (\w+), \.L_([0-9A-F]{8})", m.group(2), re.M)
            lst = []
            for a, b, c, d, e in ents:
                if d:
                    lst.append((d, int(e, 16) - fn_start(d)))
                else:
                    lst.append((a or c, int(b, 16) if b else 0))
            out[m.group(1)] = lst
    return out


def ours_tables(text):
    """table name -> [label] from our object's disassembly."""
    out = {}
    for m in re.finditer(r"^\.obj (\"@\d+\"), \w+\n(.*?)^\.endobj \1", text, re.M | re.S):
        ents = re.findall(r"\.rel \S+, (\.L_[0-9A-F]+)", m.group(2))
        if ents:  # string literals are "@N" objects too
            out[m.group(1)] = ents
    return out


def compile_obj(args):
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
    tmp = tempfile.mkdtemp(prefix="switch_")
    try:
        obj = os.path.join(tmp, "out.o")
        r = subprocess.run([cf.WIBO, cc, *shlex.split(flags), "-c", args.source, "-o", obj],
                           cwd=cf.ROOT, capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(obj):
            print(r.stdout + r.stderr)
            return None
        dis = os.path.join(tmp, "out.s")
        subprocess.run([ce.DTK, "elf", "disasm", obj, dis], capture_output=True, text=True)
        return open(dis).read() if os.path.exists(dis) else None
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def describe(s):
    calls, syms, imms = s
    if calls or syms:
        return "calls " + ",".join(calls) + (" syms " + ",".join(sorted(set(syms))) if syms else "")
    return "li " + ",".join(imms)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("source")
    ap.add_argument("--cc", default=None)
    ap.add_argument("--fepor", action="store_true", default=None)
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()
    text = compile_obj(args)
    if text is None:
        print("COMPILE FAILED")
        return 2
    index = ce.asm_index()
    otabs = orig_tables()
    mytabs = ours_tables(text)
    ok = True
    checked = 0
    for m in FN_RE.finditer(text):
        name = m.group(1)
        if name not in index:
            continue
        mine = parse_body(m.group(2))
        orig = parse_body(index[name])
        if not orig:
            continue
        base = orig[0][0]
        o_refs = [t for t in table_refs(orig) if t in otabs]
        m_refs = [t for t in table_refs(mine) if t in mytabs]
        if not o_refs:
            continue
        if len(o_refs) != len(m_refs):
            print(f"  FAIL {name}: {len(o_refs)} jump tables in the original, {len(m_refs)} in ours")
            ok = False
            continue
        my_label = {}
        for k, (_, labels, _) in enumerate(mine):
            for lab in labels:
                my_label[lab] = k
        o_addr = {a: k for k, (a, _, _) in enumerate(orig)}
        o_lab = {}
        for k, (_, labels, _) in enumerate(orig):
            for lab in labels:
                o_lab[lab] = k
        bad = []
        for ti, (ot, mt) in enumerate(zip(o_refs, m_refs)):
            oents, ments = otabs[ot], mytabs[mt]
            if len(oents) != len(ments):
                bad.append(f"table {ti}: {len(oents)} cases vs {len(ments)}")
                continue
            osum = [summary(orig, o_addr.get(base + off, 0), o_lab) if fn == name else None for fn, off in oents]
            msum = [summary(mine, my_label[lab], my_label) if lab in my_label else None for lab in ments]
            for ci, (a, b) in enumerate(zip(osum, msum)):
                if a is None or b is None or a == b:
                    continue
                # same calls and symbols, only immediates differ: report only if neither has calls/syms
                if (a[0] or a[1] or b[0] or b[1]) and a[:2] == b[:2]:
                    continue
                hint = [str(j) for j, x in enumerate(msum) if x == a and j != ci]
                bad.append(f"table {ti} case {ci}: ours {describe(b)} | original {describe(a)}"
                           + (f" (ours case {','.join(hint)} has it)" if hint else ""))
        checked += 1
        if bad:
            ok = False
            print(f"  FAIL {name}")
            for b in bad[:12]:
                print(f"       {b}")
            if len(bad) > 12:
                print(f"       ... {len(bad) - 12} more")
        else:
            print(f"  PASS {name}")
    if not checked:
        print("no switch functions from the original found in this file")
        return 1
    print("SWITCHES OK" if ok else "SWITCHES DIFFER")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
