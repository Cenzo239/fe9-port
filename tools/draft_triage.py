#!/usr/bin/env python3
"""Rank non-matching functions by how far their code is from the original.

For each source file: compile it (compiler/flags as check_regs.py picks them),
disassemble with dtk, and compare every function with the original assembly
(build/GFEE01/asm) at instruction level, registers ignored:

  ops     instructions inserted/deleted/replaced by mnemonic (difflib alignment)
  args    aligned instructions with the same mnemonic but other non-register
          operands (offsets, immediates, branch shapes)
  size    our size minus the original's, in instructions

Usage:
  tools/draft_triage.py FILE... [--only fn,fn] [-j N] [--tsv out.tsv] [-d]
  -d prints the register-blind diff of each function.
"""
import argparse
import concurrent.futures
import difflib
import glob
import os
import re
import shlex
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_func as c  # noqa: E402
import check_regs  # noqa: E402

ROOT = c.ROOT
ASM = os.path.join(ROOT, "build/GFEE01/asm")
DTK = os.path.join(ROOT, "build/tools/dtk")
_ASM_INDEX = None


def asm_index():
    global _ASM_INDEX
    if _ASM_INDEX is None:
        _ASM_INDEX = {}
        for path in glob.glob(os.path.join(ASM, "**/*.s"), recursive=True):
            _ASM_INDEX.update(parse_fns(open(path, errors="replace").read()))
    return _ASM_INDEX


LINE = re.compile(r"^/\* ([0-9A-F]+) [0-9A-F]+\s+(?:[0-9A-F]{2} ){4}\*/\s*(.*)$")


def parse_fns(text):
    out, cur, name = {}, None, None
    for line in text.splitlines():
        if line.startswith(".fn "):
            name = line[4:].split(",")[0].strip()
            cur = []
        elif line.startswith(".endfn ") and cur is not None:
            out[name] = cur
            cur = None
        elif cur is not None:
            m = LINE.match(line)
            if m:
                cur.append((int(m.group(1), 16), m.group(2).split("#")[0].strip()))
    return out


REG = re.compile(r"\b(?:r|f|cr)\d+\b")


def norm(item):
    pc, ins = item
    m = re.search(r"\.L_([0-9A-F]+)$", ins)
    d = ("+" if int(m.group(1), 16) > pc else "-") if m else ""
    ins = re.sub(r'"?[@A-Za-z_$][\w$@.]*"?@(ha|h|l|sda21|sda2)', r"S@\1", ins)
    ins = re.sub(r"\.L_[0-9A-F]+|\blbl_[0-9A-F]+\b", "L", ins)
    mn, _, ops = ins.partition(" ")
    if mn == "bl":
        ops = "F"
    elif mn.startswith("b") and ops:
        ops = re.sub(r"[^,\s]+$", "L" + d, ops)
    return mn, REG.sub("R", ops.strip())


def compare(ours, theirs):
    a = [norm(x) for x in ours]
    b = [norm(x) for x in theirs]
    sm = difflib.SequenceMatcher(None, [x[0] for x in a], [x[0] for x in b], autojunk=False)
    ops = args = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            args += sum(1 for k in range(i2 - i1) if a[i1 + k][1] != b[j1 + k][1])
        else:
            ops += max(i2 - i1, j2 - j1)
    return ops, args, len(a) - len(b)


def diff_text(ours, theirs):
    a = [" ".join(norm(x)) for x in ours]
    b = [" ".join(norm(x)) for x in theirs]
    return "\n".join(difflib.unified_diff(a, b, "ours", "orig", lineterm="", n=2))


def compile_fns(src):
    nf = check_regs.ninja_flags(src)
    if nf:
        cc, flags = nf
    else:
        cc, flags = "GC/2.6", (c.FEPOR_FLAGS if check_regs.is_fepor(src) else c.DEFAULT_FLAGS)
    extra = f"-i {shlex.quote(os.path.dirname(src))}"
    compiler = os.path.join(ROOT, "build/compilers", cc, "mwcceppc.exe")
    os.makedirs(os.path.join(ROOT, "build/tmp"), exist_ok=True)
    with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, "build/tmp")) as tmp:
        obj = os.path.join(tmp, "out.o")
        r = subprocess.run([c.WIBO, compiler, *shlex.split(flags), *shlex.split(extra), "-c", src, "-o", obj],
                           cwd=ROOT, capture_output=True, text=True)
        if r.returncode != 0 or not os.path.exists(obj):
            return None
        s = os.path.join(tmp, "out.s")
        subprocess.run([DTK, "elf", "disasm", obj, s], capture_output=True)
        return parse_fns(open(s, errors="replace").read())


def triage(src, only=None):
    fns = compile_fns(src)
    if fns is None:
        return src, None
    idx = asm_index()
    res = {}
    for name, ins in fns.items():
        if only and name not in only:
            continue
        if name not in idx:
            continue
        res[name] = compare(ins, idx[name]) + (len(idx[name]), ins, idx[name])
    return src, res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+")
    ap.add_argument("--only")
    ap.add_argument("-j", type=int, default=8)
    ap.add_argument("--tsv")
    ap.add_argument("-d", action="store_true")
    a = ap.parse_args()
    only = set(a.only.split(",")) if a.only else None
    os.chdir(ROOT)
    check_regs.ninja_flags("build.ninja")
    asm_index()
    rows = []
    with concurrent.futures.ThreadPoolExecutor(a.j) as ex:
        for src, res in ex.map(lambda f: triage(f, only), a.files):
            if res is None:
                print(f"{src}: COMPILE FAILED")
                continue
            for name, (ops, args, size, n, ours, theirs) in sorted(res.items()):
                rows.append((name, ops, args, size, n, src))
                if not a.tsv or a.d:
                    print(f"{name}\tops {ops}\targs {args}\tsize {size:+d}\tn {n}\t{src}")
                if a.d and (ops or args):
                    print(diff_text(ours, theirs))
    if a.tsv:
        with open(a.tsv, "w") as f:
            for r in rows:
                f.write("\t".join(str(x) for x in r) + "\n")


if __name__ == "__main__":
    main()
