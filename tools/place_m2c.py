#!/usr/bin/env python3
"""Turn matched function drafts into game units (source file + split + object).

Drafts are standalone C files (one function each, as written by
tools/m2c_pipeline.py --write into build/m2c/match/, or by hand) that
tools/check_func.py reports as OK. Functions that sit in an auto-split unit
(no source yet) are grouped into runs of neighbouring functions; each run
becomes src/game/r<unit start>/fn_<first>.c with a .text split in
config/GFEE01/splits.txt and a NonMatching entry in
config/GFEE01/game_objects.txt. Every file is checked again after merging; a
run that no longer matches (conflicting declarations, auto-inlining) is cut
into smaller runs.

Usage: tools/place_m2c.py [--dry-run] [--nonmatching] build/m2c/match/*.c
"""
import argparse
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
SYMBOLS = os.path.join(ROOT, "config/GFEE01/symbols.txt")
SPLITS = os.path.join(ROOT, "config/GFEE01/splits.txt")
OBJECTS = os.path.join(ROOT, "config/GFEE01/game_objects.txt")
REPORT = os.path.join(ROOT, "build/GFEE01/report.json")
PRELUDE = '#include "m2c_prelude.h"\n'
# Starts of the auto-split .text units before function-level units were carved
# out of them; new files go to src/game/r<region start>/ so directories stay
# stable while splits fragment the auto units.
REGIONS = [0x80016F40, 0x8005F84C, 0x800AE5A8, 0x801101D0, 0x8013CDCC, 0x80143784,
           0x8014A928, 0x801CCED4, 0x801FC634]


def region_of(addr):
    starts = [r for r in REGIONS if r <= addr]
    return f"{max(starts):08X}" if starts else f"{addr:08X}"


def text_functions():
    pat = re.compile(r"^(\S+) = \.text:0x([0-9A-Fa-f]+); // type:function size:0x([0-9A-Fa-f]+)")
    out = []
    for line in open(SYMBOLS):
        m = pat.match(line)
        if m:
            out.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1)))
    out.sort()
    return out


def unit_of():
    r = json.load(open(REPORT))
    res = {}
    for u in r["units"]:
        for f in u.get("functions", []):
            res[f["name"]] = u["name"]
    return res


def strip_prelude(code):
    """Drop the HEADER + m2c macros a pipeline draft starts with."""
    i = code.rfind("#endif\n")
    if i >= 0 and "M2C_MACROS_H" in code[:i + 1]:
        code = code[i + len("#endif\n"):]
    code = code.replace('#include "m2c_prelude.h"\n', "")
    return code.strip() + "\n"


DECL = re.compile(r"^(?:extern\s+)?[\w\s\*]+?\b((?:fn|lbl|func)_[0-9A-Fa-f]+|\w+)\s*(\(\)|\[[^\]]*\])?\s*;\s*$")


def split_decls(body):
    """Split a draft body into top-level declarations and the rest."""
    decls, rest = [], []
    for line in body.splitlines():
        m = DECL.match(line)
        if m and not line.startswith(" ") and "(" not in line.replace("()", ""):
            decls.append((m.group(1), line.strip()))
        else:
            rest.append(line)
    return decls, "\n".join(rest).strip() + "\n"


def merge(drafts):
    """Concatenate draft bodies. Single-line top-level declarations (externs,
    prototypes, typedefs, inline helpers) that already appeared earlier in the
    file are dropped; different definitions of the same name make the compile
    fail, and the caller then splits the run."""
    seen = set()
    out = [PRELUDE]
    for _name, body in drafts:
        if "#pragma use_lmw_stmw on" in body:
            body = body.replace("#pragma use_lmw_stmw on\n", "").strip() + "\n"
            body = "#pragma use_lmw_stmw on\n" + body + "#pragma use_lmw_stmw reset\n"
        depth = 0
        lines = []
        for line in body.splitlines():
            if depth == 0 and line and not line[0].isspace() and line.rstrip().endswith((";", "}")) \
                    and line.count("{") == line.count("}") and not line.startswith("}"):
                if line in seen:
                    continue
                seen.add(line)
            depth += line.count("{") - line.count("}")
            lines.append(line)
        out.append("\n".join(lines) + "\n")
    return "\n".join(out)


def check(path, names, nonmatching=False):
    r = subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools/check_func.py"), path],
                       capture_output=True, text=True, cwd=ROOT)
    ok = set(re.findall(r"^  OK   (\S+)", r.stdout, re.M))
    if nonmatching and "COMPILE FAILED" not in r.stdout:
        ok |= set(re.findall(r"^  DIFF (\S+?):", r.stdout, re.M))
    return all(n in ok for n in names), r.stdout


def add_split(path_rel, start, end):
    text = open(SPLITS).read()
    block = f"{path_rel}:\n\t.text       start:0x{start:08X} end:0x{end:08X}\n\n"
    if f"{path_rel}:\n" in text:
        return
    # Insert before the first block whose .text starts later.
    pos = None
    for m in re.finditer(r"^(\S[^\n]*):\n((?:\t[^\n]*\n)*)", text, re.M):
        t = re.search(r"\.text\s+start:0x([0-9A-Fa-f]+)", m.group(2))
        if t and int(t.group(1), 16) > start:
            pos = m.start()
            break
    if pos is None:
        text = text.rstrip("\n") + "\n\n" + block
    else:
        text = text[:pos] + block + text[pos:]
    open(SPLITS, "w").write(text)


def add_object(src_rel):
    lines = open(OBJECTS).read().splitlines() if os.path.exists(OBJECTS) else []
    if any(src_rel in line for line in lines):
        return
    lines.append(f"NonMatching {src_rel}")
    open(OBJECTS, "w").write("\n".join(lines) + "\n")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("drafts", nargs="+")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--nonmatching", action="store_true",
                    help="also place drafts that compile but do not match yet "
                         "(the unit stays NonMatching, so main.dol is unchanged)")
    ap.add_argument("--max", type=lambda x: int(x, 16), default=0xFFFFFFFF,
                    help="only place functions below this address (hex)")
    args = ap.parse_args()

    funcs = text_functions()
    index = {n: i for i, (_a, _s, n) in enumerate(funcs)}
    units = unit_of()
    drafts = {}
    placed_already = set()
    exts = {}
    for m in re.finditer(r"^game/r[0-9A-F]{8}/\S+:\n\t\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)",
                         open(SPLITS).read(), re.M):
        lo, hi = int(m.group(1), 16), int(m.group(2), 16)
        placed_already.update(n for a, _s, n in funcs if lo <= a < hi)
    for p in args.drafts:
        name = os.path.splitext(os.path.basename(p))[0]
        if name in drafts:
            continue  # first draft given wins (e.g. hand-written before m2c)
        if name not in index:
            print(f"skip {name}: not a .text function")
            continue
        u = units.get(name, "")
        if name in placed_already or funcs[index[name]][0] >= args.max:
            continue
        if not u.startswith("main/auto_"):
            print(f"skip {name}: in {u or 'no unit'}")
            continue
        drafts[name] = strip_prelude(open(p).read())
        exts[name] = os.path.splitext(p)[1]

    # Runs of neighbouring functions in the same auto unit.
    names = sorted(drafts, key=lambda n: index[n])
    runs = []
    for n in names:
        if runs and index[runs[-1][-1]] + 1 == index[n] and units[runs[-1][-1]] == units[n] \
                and exts[runs[-1][-1]] == exts[n]:
            runs[-1].append(n)
        else:
            runs.append([n])

    placed = 0
    for run in runs:
        pending = [run]
        while pending:
            group = pending.pop(0)
            unit = units[group[0]]
            ustart = region_of(funcs[index[group[0]]][0])
            d = os.path.join(ROOT, "src/game", f"r{ustart}")
            rel = f"game/r{ustart}/{group[0]}{exts[group[0]]}"
            path = os.path.join(ROOT, "src", rel)
            code = merge([(n, drafts[n]) for n in group])
            ok = False
            if code is not None:
                os.makedirs(d, exist_ok=True)
                existed = os.path.exists(path)
                if existed:
                    print(f"exists: {rel}, skipping")
                    break
                open(path, "w").write(code)
                ok, out = check(path, group, args.nonmatching)
                if not ok:
                    os.remove(path)
            if not ok:
                if len(group) == 1:
                    print(f"FAIL {group[0]} on its own")
                    continue
                h = len(group) // 2
                pending[:0] = [group[:h], group[h:]]
                continue
            last = index[group[-1]]
            start = funcs[index[group[0]]][0]
            end = funcs[last + 1][0] if last + 1 < len(funcs) else funcs[last][0] + funcs[last][1]
            if args.dry_run:
                os.remove(path)
            else:
                add_split(rel, start, end)
                add_object(rel)
            placed += len(group)
            print(f"placed {rel}: {', '.join(group)}")
    print(f"{placed} functions placed")


if __name__ == "__main__":
    main()
