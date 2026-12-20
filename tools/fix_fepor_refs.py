#!/usr/bin/env python3
"""Fix fepor functions whose code matches but that reference the wrong symbol.

port_fepor.py renamed symbols by address, and some data symbols came out one
object off (e.g. lbl_80290BA4 where the original uses lbl_80290BD0). Such
functions match byte for byte but not in objdiff, and check_func.py reports
"+0x.. -> lbl_X+0x0 but original uses 0xY". For each such report where 0xY is
the address of a symbol lbl_Y (plus an offset inside it when the use has an
offset), and every use of lbl_X in that function is wrong the same way, this
replaces lbl_X with lbl_Y inside the function and keeps the change only if
the unit's matched set grows and nothing breaks.

Usage: tools/fix_fepor_refs.py src/fepor/auto/text_X.c [...]
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from patch_fepor import find_def  # noqa: E402


def symbols():
    pat = re.compile(r"^(\S+) = \S+:0x([0-9A-Fa-f]+);")
    by_addr = {}
    for line in open(os.path.join(ROOT, "config/GFEE01/symbols.txt")):
        m = pat.match(line)
        if m:
            by_addr.setdefault(int(m.group(2), 16), m.group(1))
    return by_addr


def check(path):
    r = subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools/check_func.py"), "--fepor", path],
                       capture_output=True, text=True, cwd=ROOT)
    return r.stdout


def main():
    by_addr = symbols()
    total = 0
    for src in sys.argv[1:]:
        out = check(src)
        ok = set(re.findall(r"^  OK   (\S+)", out, re.M))
        # Functions whose only problem is references.
        cands = {}
        for m in re.finditer(r"^  DIFF (\S+): (\d+) wrong reference\(s\)\n((?:       [^\n]*\n)*)", out, re.M):
            name = m.group(1)
            if not re.search(r"^  DIFF %s: 0 of \d+ words differ" % re.escape(name), out, re.M):
                continue
            fixes = {}
            good = True
            for r in re.finditer(r"-> (lbl_[0-9A-F]{8})\+0x0 but original uses 0x([0-9A-F]+)", m.group(3)):
                tgt = int(r.group(2), 16)
                new = by_addr.get(tgt)
                if not new or not new.startswith("lbl_"):
                    good = False
                    break
                if fixes.get(r.group(1), new) != new:
                    good = False
                    break
                fixes[r.group(1)] = new
            if good and fixes and len(re.findall(r"^       \+", m.group(3), re.M)) == len(
                    re.findall(r"-> lbl_[0-9A-F]{8}\+0x0 but original uses", m.group(3))):
                cands[name] = fixes
        if not cands:
            continue
        code = open(src).read()
        for name, fixes in cands.items():
            span = find_def(code, name)
            if not span:
                continue
            body = code[span[0]:span[1]]
            # Block-scope declarations of lbl_X sit inside the body; file-scope ones
            # are added next to the function if needed.
            newbody = body
            for old, new in fixes.items():
                newbody = re.sub(r"\b%s\b" % old, new, newbody)
            extra = ""
            for old, new in fixes.items():
                if not re.search(r"extern[^;\n]*\b%s\b" % new, newbody):
                    decl = re.search(r"^extern[^;\n]*\b%s\b[^;\n]*;" % old, code, re.M)
                    if decl and not re.search(r"^extern[^;\n]*\b%s\b" % new, code, re.M):
                        extra += decl.group(0).replace(old, new) + "\n"
            trial = code[:span[0]] + extra + newbody + code[span[1]:]
            open(src, "w").write(trial)
            out2 = check(src)
            ok2 = set(re.findall(r"^  OK   (\S+)", out2, re.M))
            if name in ok2 and ok <= ok2:
                code, ok = trial, ok2
                total += 1
                print(f"OK   {name} in {src}: {fixes}")
            else:
                open(src, "w").write(code)
                print(f"FAIL {name} in {src}: {fixes}")
    print(f"{total} functions fixed")


if __name__ == "__main__":
    main()
