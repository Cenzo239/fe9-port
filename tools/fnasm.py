#!/usr/bin/env python3
"""Print the original disassembly of one or more functions (from build/GFEE01/asm).

Usage: tools/fnasm.py fn_800A011C [fn_...]
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASM = os.path.join(ROOT, "build/GFEE01/asm")


def find(name):
    for path in glob.glob(os.path.join(ASM, "**/*.s"), recursive=True):
        text = open(path, errors="replace").read()
        m = re.search(r"^\.fn %s, .*?^\.endfn %s$" % (re.escape(name), re.escape(name)), text, re.S | re.M)
        if m:
            return m.group(0)
    return None


def compact(text):
    """Instructions only: drop address/bytes comments, prologue/epilogue noise kept."""
    out = []
    for line in text.splitlines():
        m = re.match(r"/\* [0-9A-F]{8} [0-9A-F]{8}\s+(?:[0-9A-F]{2} ){4}\*/\s*(.*)", line)
        if m:
            out.append("  " + m.group(1))
        elif line.startswith(".L_"):
            out.append(line)
        elif line.startswith(".fn"):
            out.append(line.split(",")[0][4:] + ":")
    return "\n".join(out)


if __name__ == "__main__":
    args = sys.argv[1:]
    c = "-c" in args
    for n in [a for a in args if a != "-c"]:
        t = find(n)
        print((compact(t) if c else t) if t else f"{n}: not found")
