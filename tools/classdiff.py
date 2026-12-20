#!/usr/bin/env python3
"""Compare check_regs classes of a source file and of a variant of it.

  tools/classdiff.py SRC                   classes of every function in SRC
  tools/classdiff.py SRC VARIANT [FN]      changes from SRC to VARIANT (VARIANT is compiled with
                                           SRC's build.ninja flags and include dir)
A change is WORSE when a function's class gets worse (exact < equivalent < other) or, at the
same class, its differing-word count rises; FN (the function being worked on) may change
within its class. Prints OK or BAD. Used by pragma_strip.py and arg_sweep.py.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import check_regs
EQ = {"renamed", "regs", "slots", "sched", "remat"}
def cls(src, path):
    nf = check_regs.ninja_flags(src)
    extra = "-i %s" % os.path.dirname(src)
    if nf:
        return check_regs.check_file(path, extra, cc=nf[0], flags=nf[1])
    return check_regs.check_file(path, extra)
def rank(c):
    if c is None: return 3
    if c[0] == "exact": return 0
    if c[0] in EQ: return 1
    return 2
def compare(src, var, focus=None):
    a = cls(src, src); b = cls(src, var)
    if b is None: return None, []
    lines = []; bad = False
    for f in sorted(set(a) | set(b)):
        x, y = a.get(f), b.get(f)
        if x != y:
            worse = rank(y) > rank(x) or (rank(y) == rank(x) == 2 and (y[1] if y else 9999) > x[1])
            if f != focus and x != y and (rank(y) > rank(x) or (rank(y) == rank(x) and (y[1] if y else 9999) > (x[1] if x else 0))): worse = True
            lines.append("%s %s -> %s%s" % (f, x, y, " WORSE" if worse else ""))
            bad |= worse
    return (not bad), lines
if __name__ == "__main__":
    if len(sys.argv) == 2:
        for f, v in sorted(cls(sys.argv[1], sys.argv[1]).items()): print(f, v)
    else:
        ok, lines = compare(sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else None)
        print("\n".join(lines)); print("OK" if ok else "BAD")
