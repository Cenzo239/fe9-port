#!/usr/bin/env python3
"""List the library functions that game code calls directly (PoR / GFEE01).

Scans every `bl` in main.dol whose source lies in game code
(0x80005C18..0x80201FC4) and whose target is a library function (>= 0x80201FC4,
or a named function in .init), names it from config/GFEE01/symbols.txt and
groups it by SDK library.

    python3 -I tools/port/sdk_calls.py [--md] [--fifo]

--md   prints the grouped table used in docs/PORT_PLAN.md (Appendix A)
--fifo also counts `lis rX, 0xCC01` (direct GX write-gather pipe writes) in game code
"""
import os
import re
import struct
import sys
from collections import Counter, defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GAME_LO, GAME_HI = 0x80005C18, 0x80201FC4

GROUPS = [
    ("MSL", r"^(str|mem|s?n?printf|v?sprintf|f?printf|abs|labs|pow|sin|cos|tan|a?tan2?|acos|asin|sqrt|fmod|rand|srand|atoi|itoa|toupper|tolower|floor|ceil|exp|log|frexp|ldexp|modf|fabs|__fpclassify|qsort|bsearch|puts|fwrite|vprintf|__va_arg|exit|abort)"),
    ("Runtime", r"^(__save|__restore|__div|__mod|__cvt|__ptmf|__construct|__destroy|__register|__dl|__nw|__shr|__shl|_savegpr|_restgpr|__copy|__dt__|__ct__)"),
    ("MTX", r"^(PSMTX|PSVEC|PSQUAT|C_MTX|C_VEC|C_QUAT|MTX|VEC)"),
    ("GX", r"^(GX|__GX)"),
    ("OS", r"^(OS|__OS|DC|IC|LC|PPC|__init|__sys)"),
    ("DVD", r"^(DVD|__DVD)"),
    ("CARD", r"^(CARD|__CARD)"),
    ("PAD", r"^(PAD|__PAD)"),
    ("VI", r"^(VI|__VI)"),
    ("AI", r"^(AI|__AI)"),
    ("AR/ARQ", r"^(AR|ARQ|__AR)"),
    ("DSP", r"^(DSP|__DSP)"),
    ("SI", r"^(SI|__SI)"),
    ("EXI", r"^(EXI|__EXI)"),
    ("THP", r"^(THP|__THP)"),
    ("GBA", r"^(GBA|__GBA)"),
    ("Debug", r"^(DB|TRK|Init|OdemuExi|__TRK)"),
]


def load_dol():
    d = open(os.path.join(ROOT, "orig/GFEE01/sys/main.dol"), "rb").read()
    offs = struct.unpack(">18I", d[0:0x48])
    addrs = struct.unpack(">18I", d[0x48:0x90])
    sizes = struct.unpack(">18I", d[0x90:0xD8])
    return [(addrs[i], d[offs[i]:offs[i] + sizes[i]]) for i in range(7) if sizes[i]]


def load_syms():
    syms = {}
    rx = re.compile(r"^(\S+) = \.(\w+):0x([0-9A-Fa-f]+); // type:function")
    for line in open(os.path.join(ROOT, "config/GFEE01/symbols.txt")):
        m = rx.match(line)
        if m:
            syms[int(m.group(3), 16)] = m.group(1)
    return syms


def group_of(name):
    for g, rx in GROUPS:
        if re.match(rx, name):
            return g
    return "other"


def main():
    syms = load_syms()
    calls = Counter()
    fifo = 0
    for base, data in load_dol():
        for i in range(0, len(data), 4):
            pc = base + i
            if not (GAME_LO <= pc < GAME_HI):
                continue
            w = struct.unpack(">I", data[i:i + 4])[0]
            if (w >> 26) == 18 and (w & 3) == 1:  # bl
                off = w & 0x03FFFFFC
                if off & 0x02000000:
                    off -= 0x04000000
                t = (pc + off) & 0xFFFFFFFF
                if t >= GAME_HI or t < GAME_LO:
                    calls[syms.get(t, "0x%08X" % t)] += 1
            if (w >> 26) == 15 and ((w >> 16) & 31) == 0 and (w & 0xFFFF) == 0xCC01:
                fifo += 1
    by = defaultdict(list)
    for n, c in calls.items():
        by[group_of(n)].append((c, n))
    rows = sorted(by.items(), key=lambda kv: -sum(c for c, _ in kv[1]))
    if "--md" in sys.argv:
        print("| Group | Functions | Call sites | Functions (call sites) |")
        print("|---|---:|---:|---|")
        for g, lst in rows:
            lst.sort(key=lambda x: (-x[0], x[1]))
            print("| %s | %d | %d | %s |" % (g, len(lst), sum(c for c, _ in lst),
                                            ", ".join("`%s` (%d)" % (n, c) for c, n in lst)))
        print("\nTotal: %d functions, %d call sites." % (len(calls), sum(calls.values())))
    else:
        for g, lst in rows:
            print("%-8s %4d functions %6d calls" % (g, len(lst), sum(c for c, _ in lst)))
        print("total    %4d functions %6d calls" % (len(calls), sum(calls.values())))
    if "--fifo" in sys.argv:
        print("lis rX,0xCC01 in game code: %d" % fifo)


if __name__ == "__main__":
    main()
