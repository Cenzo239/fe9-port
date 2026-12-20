#!/usr/bin/env python3
"""Call-graph closure of a game function (direct `bl`, optionally tail `b`).

    python3 -I tools/port/closure.py fn_8001B134 [--tail] [--list]

Prints the number of game functions and their code size, and the library
functions reached. Indirect calls (vtables, function pointers) are not followed.
"""
import bisect
import importlib.util
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("sdk_calls", os.path.join(HERE, "sdk_calls.py"))
sc = importlib.util.module_from_spec(spec)
spec.loader.exec_module(sc)


def main():
    root = sys.argv[1]
    tail = "--tail" in sys.argv
    syms = sc.load_syms()
    inv = {v: k for k, v in syms.items()}
    addrs = sorted(syms)
    text = sc.load_dol()

    def rd(a):
        for b, d in text:
            if b <= a < b + len(d):
                return struct.unpack(">I", d[a - b:a - b + 4])[0]
        return 0

    def end_of(a):
        i = bisect.bisect_right(addrs, a)
        return addrs[i] if i < len(addrs) else a + 4

    seen, lib, todo = set(), set(), [inv[root]]
    while todo:
        f = todo.pop()
        if f in seen:
            continue
        seen.add(f)
        e = end_of(f)
        for pc in range(f, e, 4):
            w = rd(pc)
            if (w >> 26) == 18 and ((w & 1) or tail):
                off = w & 0x03FFFFFC
                if off & 0x02000000:
                    off -= 0x04000000
                t = (pc + off) & 0xFFFFFFFF
                if t in syms and not (f <= t < e):
                    if sc.GAME_LO <= t < sc.GAME_HI:
                        todo.append(t)
                    else:
                        lib.add(syms[t])
    size = sum(end_of(f) - f for f in seen)
    print("%s: %d game functions, 0x%X bytes; %d library functions" % (root, len(seen), size, len(lib)))
    print("library:", " ".join(sorted(lib)))
    if "--list" in sys.argv:
        for f in sorted(seen):
            print(syms[f])


if __name__ == "__main__":
    main()
