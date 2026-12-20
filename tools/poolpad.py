#!/usr/bin/env python3
"""tools/poolpad.py BASE OFF [OFF...]: print a `static void StringPool_BASE(const char **p)`
that pools, in order, everything in main.dol's string pool at BASE up to the last OFF, with
the strings at the given offsets as separate literals (so later uses of the same literal in
the file land on their original offsets, in any order of use). Also prints `#define S_OFF`
macros for those literals. See docs/MATCHING.md (string pools)."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dolread import rd


def lit(b):
    out = []
    for c in b:
        if c in (0x22, 0x5C):
            out.append("\\" + chr(c))
        elif 0x20 <= c < 0x7F and c != 0x3F:
            out.append(chr(c))
        else:
            out.append("\\%03o" % c)
    return '"' + "".join(out) + '"'


def cstr(base, off):
    b = rd(base + off, 0x400)
    return b[:b.index(0)]


def gen(base, offs):
    offs = sorted(set(offs))
    lines, defs, pos = [], [], 0
    for o in offs:
        if o > pos:
            chunk = rd(base + pos, o - pos)
            assert chunk[-1] == 0, "offset 0x%X is not at a string start" % o
            lines.append("    *p = %s;" % lit(chunk[:-1]))
        s = cstr(base, o)
        lines.append("    *p = S_%X;" % o)
        defs.append("#define S_%X %s" % (o, lit(s)))
        pos = o + len(s) + 1
    return ("/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */\n"
            + "\n".join(defs) + "\nstatic void StringPool_%08X(const char **p) {\n" % base + "\n".join(lines) + "\n}\n")


if __name__ == "__main__":
    print(gen(int(sys.argv[1], 16), [int(x, 16) for x in sys.argv[2:]]), end="")
