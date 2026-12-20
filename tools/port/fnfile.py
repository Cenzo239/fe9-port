#!/usr/bin/env python3
"""Which source file holds the C to use for a function, and with which flags.

    python3 -I tools/port/fnfile.py fn_8001B134 [fn...]      one line per function
    python3 -I tools/port/fnfile.py --closure fn_8001B134     the closure's files

Order (docs/PORT_PREP.md, "for the port, take the C from the file the TSV names"):
  1. build/c_coverage.json "files" (non-exact functions: equiv copy or draft file)
  2. the unit config/GFEE01/splits.txt assigns the function's address to
Flags group: game (cflags_game), fepor (include/fepor), fepor_new (include/fepor_new),
sdk; read from build.ninja when the file is built, else guessed from the path.
"""
import bisect
import importlib.util
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
MAIN = os.path.join(os.path.dirname(ROOT), "decomp")  # main checkout holds build/


def _load(path_rel):
    for base in (ROOT, MAIN):
        p = os.path.join(base, path_rel)
        if os.path.exists(p):
            return p
    return None


def load_units():
    """[(start, end, unit)] for .text from splits.txt."""
    out = []
    unit = None
    for line in open(os.path.join(ROOT, "config/GFEE01/splits.txt")):
        if line and not line[0].isspace() and line.rstrip().endswith(":"):
            unit = line.strip()[:-1]
            continue
        m = re.match(r"\s+\.text\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", line)
        if m and unit:
            out.append((int(m.group(1), 16), int(m.group(2), 16), unit))
    out.sort()
    return out


def load_flags():
    """object source path -> flags group, from build.ninja."""
    p = _load("build.ninja")
    groups = {}
    if not p:
        return groups
    cur = None
    for line in open(p):
        m = re.match(r"build \S+\.o: mwcc(?:_sjis)? (\S+)", line)
        if m:
            cur = m.group(1)
            continue
        if cur and line.strip().startswith("cflags ="):
            fl = line
            if "include/fepor_new" in fl:
                g = "fepor_new"
            elif "include/fepor" in fl:
                g = "fepor"
            elif "-i src/game" in fl:
                g = "game"
            else:
                g = "sdk"
            groups[cur.replace("$ ", " ")] = g
            cur = None
    return groups


def guess_group(path, flags):
    if path in flags:
        return flags[path]
    if path.startswith("src/fepor/"):
        return "fepor"
    if path.startswith("src/game/"):
        return "game"
    return "sdk"


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if "--closure" in sys.argv:
        out = subprocess.run([sys.executable, "-I", os.path.join(HERE, "closure.py"), args[0], "--list"],
                             capture_output=True, text=True).stdout.splitlines()
        args = [l for l in out[2:] if l.strip()]
    spec = importlib.util.spec_from_file_location("sdk_calls", os.path.join(HERE, "sdk_calls.py"))
    sc = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(sc)
    inv = {v: k for k, v in sc.load_syms().items()}
    cov = json.load(open(_load("build/c_coverage.json")))
    klass = {f: k for k, lst in cov["functions"].items() for f in lst}
    units = load_units()
    starts = [u[0] for u in units]
    flags = load_flags()
    for fn in args:
        path = cov["files"].get(fn)
        if not path:
            a = inv.get(fn)
            i = bisect.bisect_right(starts, a) - 1 if a is not None else -1
            if i >= 0 and units[i][0] <= a < units[i][1]:
                u = units[i][2]
                for ext in ("", ".c", ".cpp", ".cp"):
                    cand = "src/" + u + ext if not u.startswith("src/") else u + ext
                    if os.path.isfile(os.path.join(ROOT, cand)):
                        path = cand
                        break
        print("%s\t%s\t%s\t%s" % (fn, klass.get(fn, "?"), path or "-", guess_group(path or "", flags)))


if __name__ == "__main__":
    main()
