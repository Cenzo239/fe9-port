#!/usr/bin/env python3
"""tools/strpool.py BASE LEN: print a C string literal holding LEN bytes of main.dol
starting at BASE (the last byte must be the terminating NUL, which is left implicit).
Used to pad a draft's string pool so that a literal lands at its original
@stringBase0 offset (see docs/MATCHING.md, "Fable round")."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dolread import rd


def literal(base, n):
    b = rd(base, n)
    assert b[-1] == 0, "range must end on a NUL"
    out = []
    for c in b[:-1]:
        if c in (0x22, 0x5C):
            out.append("\\" + chr(c))
        elif 0x20 <= c < 0x7F and c != 0x3F:
            out.append(chr(c))
        else:
            out.append("\\%03o" % c)
    return '"' + "".join(out) + '"'


def pad(base, n):
    """A static function whose only job is to hold the first n bytes of the pool."""
    return ("/* strings of other functions in this translation unit (pool padding, see docs/MATCHING.md) */\n"
            "static const char *StringPoolPad_%08X(void) { return %s; }\n" % (base, literal(base, n)))


def cstr(addr):
    """The NUL-terminated string at addr as a C literal."""
    n = 1
    while rd(addr + n - 1, 1) != b"\0":
        n += 1
    return literal(addr, n)


if __name__ == "__main__":
    if len(sys.argv) > 3 and sys.argv[3] == "-s":
        # strpool.py BASE OFF -s [OFF2 ...]: the pad up to the lowest OFF and each literal
        base = int(sys.argv[1], 16)
        offs = [int(x, 0) for x in [sys.argv[2]] + sys.argv[4:]]
        print(pad(base, min(offs)), end="")
        for o in offs:
            print("// +0x%X: %s" % (o, cstr(base + o)))
    else:
        print(literal(int(sys.argv[1], 16), int(sys.argv[2], 0)))
