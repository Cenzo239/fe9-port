#!/usr/bin/env python3
"""Rewrite m2c's byte-offset pointer arithmetic on typed pointers.

m2c prints `addi r6, r6, 4` on a `u32 *` local as `var_r6 += 4;`, which in C steps
4 elements (16 bytes). This rewrites `p += K;` / `p -= K;` / `p = p + K;` for locals
declared `T *p;` (T of known size n > 1, K a multiple of n) to `p += K/n;`.
Only function-local declarations of the form `    T *name;` are considered.

Usage: tools/fix_m2c_strides.py [--dry] files...
Check the result with `tools/check_equiv.py FILE --strides`.
"""
import re
import sys

SIZES = {"s8": 1, "u8": 1, "char": 1, "s16": 2, "u16": 2, "M2C_UNK16": 2, "s32": 4, "u32": 4,
         "f32": 4, "int": 4, "M2C_UNK": 4, "M2C_UNK32": 4, "f64": 8, "s64": 8, "u64": 8, "M2C_UNK64": 8}
DECL = re.compile(r"^    (?:volatile )?([A-Za-z_]\w*)\s*(\*+)\s*([A-Za-z_]\w*);\s*$")
FUNC = re.compile(r"^\S.*\)\s*\{\s*$")


def num(s):
    return int(s, 0)


def fix(text):
    out = []
    lines = text.split("\n")
    sizes = {}
    changed = 0
    for ln in lines:
        if FUNC.match(ln):
            sizes = {}
        m = DECL.match(ln)
        if m:
            base, stars, name = m.groups()
            n = 4 if len(stars) > 1 else SIZES.get(base)
            if n:
                sizes[name] = n
        def rep(m):
            nonlocal changed
            name, op, k = m.group(1), m.group(2), m.group(3)
            n = sizes.get(name)
            if not n or n == 1 or num(k) % n:
                return m.group(0)
            changed += 1
            return f"{name} {op} {hex(num(k) // n) if k.startswith('0x') else num(k) // n};"
        ln2 = re.sub(r"\b([A-Za-z_]\w*) ([+-]=) (0x[0-9A-Fa-f]+|\d+);", rep, ln)
        def rep2(m):
            nonlocal changed
            name, name2, op, k = m.group(1), m.group(2), m.group(3), m.group(4)
            n = sizes.get(name2)
            if name != name2 or not n or n == 1 or num(k) % n:
                return m.group(0)
            changed += 1
            return f"{name} = {name2} {op} {hex(num(k) // n) if k.startswith('0x') else num(k) // n};"
        ln2 = re.sub(r"\b([A-Za-z_]\w*) = \(?([A-Za-z_]\w*) ([+-]) (0x[0-9A-Fa-f]+|\d+)\)?;", rep2, ln2)
        out.append(ln2)
    return "\n".join(out), changed


def main():
    dry = "--dry" in sys.argv
    for p in [a for a in sys.argv[1:] if a != "--dry"]:
        text = open(p).read()
        new, n = fix(text)
        if n:
            print(f"{p}: {n}")
            if not dry:
                open(p, "w").write(new)


if __name__ == "__main__":
    main()
