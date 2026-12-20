#!/usr/bin/env python3
"""Replace m2c's carry idiom for "x if x <= k (unsigned) else 0".

`subfc t, x, k; subfe t, t, t; andc d, x, t` comes out of m2c as
    t = k - x; ... x & ~((t - t) - !M2C_CARRY)
and M2C_CARRY is 0 in m2c_prelude.h, so the expression is always 0. The carry is
set when k >= x (unsigned), so the mask is 0 then and -1 otherwise: the value is
`((u32) x <= (u32) k ? x : 0)`.

Usage: tools/fix_m2c_carry.py files...   (prints what it changed and what it left)
"""
import re
import sys

for p in sys.argv[1:]:
    s = open(p).read()
    n = 0

    def rep(m):
        global n
        x, t = m.group(1), m.group(2)
        a = re.search(r"\b%s = (.+?) - \(?%s\)?[;,)]" % (re.escape(t), re.escape(x)), s)
        if not a:
            return m.group(0)
        k = a.group(1).strip()
        n += 1
        return f"(((u32) ({x}) <= (u32) ({k})) ? ({x}) : 0)"

    s2 = re.sub(r"\b(\w+) & ~\(\((\w+) - \2\) - !M2C_CARRY\)", rep, s)
    left = s2.count("M2C_CARRY")
    if s2 != s:
        open(p, "w").write(s2)
    print(f"{p}: {n} fixed, {left} M2C_CARRY left")
