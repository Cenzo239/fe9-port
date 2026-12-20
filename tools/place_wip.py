#!/usr/bin/env python3
"""Put non-matching function drafts into wip/ directories (RD layout).

Each draft is a standalone file named after its function (fn_X.c or .cpp,
as written by tools/m2c_pipeline.py --drafts into <out>/draft/, or by hand).
It goes to

  src/game/r<region>/wip/<name>.c     game code (region as in place_m2c.py)
  src/<lib dir>/wip/<name>.c          library code (directory of the nearest
                                      preceding library unit)

with a one-line header and `#include "m2c_prelude.h"` instead of the inline
m2c prelude. wip/ files are never built (configure.py only builds what
config/GFEE01/*objects* lists); tools/c_coverage.py counts their functions
as `draft`. Each file must compile with check_func.py (cflags_game, GC/2.6);
files that don't are not written. A draft that already matches is reported
as MATCH (place it with tools/place_m2c.py instead).

Usage: tools/place_wip.py [--origin m2c|ghidra|hand] [--force] [--dry-run] drafts...
"""
import argparse
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import place_m2c  # noqa: E402

GAME_END = 0x80201FC4  # start of the runtime/SDK libraries


def lib_dirs():
    """Sorted (address, src dir) of every library unit with a source file."""
    out = []
    report = json.load(open(place_m2c.REPORT))
    for u in report["units"]:
        src = u.get("metadata", {}).get("source_path")
        if not src or u.get("metadata", {}).get("auto_generated"):
            continue
        parts = src.split("/")
        if parts[1] in ("game", "fepor"):
            continue
        d = "/".join(parts[:3]) if parts[1] == "dolphin" and len(parts) > 3 else "/".join(parts[:2])
        for f in u.get("functions", []):
            out.append((int(f["metadata"]["virtual_address"]), d))
    return sorted(out)


def dest_dir(addr, libs):
    if addr < GAME_END:
        region = place_m2c.region_of(addr) if addr >= place_m2c.REGIONS[0] else "80005C18"
        return f"src/game/r{region}/wip"
    prev = [d for a, d in libs if a <= addr]
    return (prev[-1] if prev else "src/Runtime") + "/wip"


def compiles(path):
    r = subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools/check_func.py"), path],
                       capture_output=True, text=True, cwd=ROOT)
    if "COMPILE FAILED" in r.stdout:
        err = re.search(r"\((\d{5})\) ([^\n]*)", r.stdout)
        return "fail", (err.group(0)[:80] if err else r.stdout.strip()[-200:])
    if r.returncode == 0:
        return "match", ""
    d = re.findall(r"(\d+) of (\d+) words differ", r.stdout)
    return "mismatch", (f"{d[0][0]}/{d[0][1]}" if d else "size/refs")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("drafts", nargs="+")
    ap.add_argument("--origin", default="m2c")
    ap.add_argument("--force", action="store_true", help="overwrite existing wip files")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()
    funcs = {name: addr for addr, _size, name in place_m2c.text_functions()}
    libs = lib_dirs()
    counts = {}
    for draft in args.drafts:
        name, ext = os.path.splitext(os.path.basename(draft))
        if name not in funcs:
            print(f"SKIP {name}: not a function in symbols.txt")
            continue
        rel_dir = dest_dir(funcs[name], libs)
        dest = os.path.join(ROOT, rel_dir, name + ext)
        if os.path.exists(dest) and not args.force:
            print(f"SKIP {name}: {os.path.relpath(dest, ROOT)} exists")
            continue
        body = place_m2c.strip_prelude(open(draft).read())
        head = f"/* wip draft ({args.origin}): {name}. Not built; compiles with cflags_game but does not match. */\n"
        code = head + place_m2c.PRELUDE + "\n" + body
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        existed = os.path.exists(dest)
        old = open(dest).read() if existed else None
        open(dest, "w").write(code)
        status, note = compiles(dest)
        if status == "fail" or args.dry_run:
            if existed:
                open(dest, "w").write(old)
            else:
                os.remove(dest)
        if status != "fail" and not args.dry_run:
            open(dest, "w").write(code.replace("but does not match", f"but does not match ({note})")
                                  if status == "mismatch" else
                                  code.replace("but does not match", "and matches (place it with place_m2c.py)"))
        counts[status] = counts.get(status, 0) + 1
        print(f"{status.upper():8} {name} {os.path.relpath(dest, ROOT)} {note}")
    print(counts)
    return 0


if __name__ == "__main__":
    sys.exit(main())
