#!/usr/bin/env python3
"""Put an m2c draft's stack variables back on one stack frame.

m2c names stack slots after their offset (`sp10C` = 0x10C(r1), `unksp9` = 0x9(r1)).
Its drafts declare them as separate locals, often with a guessed 4-byte type
(`M2C_UNK sp10C;` for a 0x40-byte GXLightObj), and repair_draft.py turned slots it
could not place into invented file-scope `static` variables (`static s32 sp550;`,
really element [0][3] of the matrix at sp544). Both are wrong at run time:
PSMTXConcat(&sp544, ...) writes 48 bytes into a 4-byte local, and the static is
never written by the code that fills the matrix.

This rewrites a draft so that every `spX` / `unkspX` of a function is a view into
one frame buffer at its original offset:

    union { f64 align; u8 b[0x5A0]; } m2c_stk;      /* first statement */
    #define sp544 (*(M2C_UNK (*)[...])&m2c_stk.b[0x544])   (arrays)
    #define sp550 (*(f32 *)&m2c_stk.b[0x550])              (scalars)

so overlapping slots alias exactly as in the original. Types of invented statics
come from the width of the original's first access to that offset (stb/sth/stw/
stfs/stfd...). The result is not meant to match, only to be correct.

  tools/m2c_frame.py --check FILE...   list functions that need it (invented statics,
                                       or address-taken slots smaller than the gap to
                                       the next slot)
  tools/m2c_frame.py --fix FILE...     rewrite (only functions that need it)
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_equiv as ce  # noqa: E402

SIZES = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "M2C_UNK": 4,
         "M2C_UNK8": 1, "M2C_UNK16": 2, "M2C_UNK32": 4, "f64": 8, "s64": 8, "u64": 8, "M2C_UNK64": 8}
WIDTH = {"stb": "u8", "lbz": "u8", "stbu": "u8", "lbzu": "u8", "sth": "s16", "lha": "s16", "lhz": "u16",
         "stw": "s32", "lwz": "s32", "stfs": "f32", "lfs": "f32", "stfd": "f64", "lfd": "f64",
         "psq_st": "f32", "psq_l": "f32"}
LOCAL = re.compile(r"^    ((?:const )?(?:unsigned |signed )?[A-Za-z_]\w*(?: \*+| )?)\s*((?:unk)?sp[0-9A-F]+)(\[[^\]]+\])?;(\s*/\*.*\*/)?\s*$")
STATIC = re.compile(r"^static ([A-Za-z_]\w*(?: \*+)?)\s*((?:unk)?sp[0-9A-F]+);\s*$")
FUNC = re.compile(r"^(?!static )\S[^;]*\b(fn_[0-9A-F]{8}|[A-Za-z_]\w*)\s*\([^;]*\)\s*\{\s*$")


def off(name):
    return int(name[5:] if name.startswith("unksp") else name[2:], 16)


def asm_info(fn):
    body = ce.asm_index().get(fn)
    if body is None:
        return None, {}
    m = re.search(r"stwu r1, -(0x[0-9a-fA-F]+|\d+)\(r1\)", body)
    frame = int(m.group(1), 0) if m else None
    widths = {}
    for ln in body.split("\n"):
        ln = ce.STRIP_RE.sub("", ln).strip()
        mm = re.match(r"^(\w+)\s+\w+,\s*(-?0x[0-9a-fA-F]+|\d+)\(r1\)", ln)
        if mm and mm.group(1) in WIDTH:
            widths.setdefault(int(mm.group(2), 0), WIDTH[mm.group(1)])
    return frame, widths


def split_functions(lines):
    """[(start, open_brace_line, end)] for each top-level function definition."""
    out = []
    i = 0
    while i < len(lines):
        m = FUNC.match(lines[i])
        if m:
            depth = 0
            for j in range(i, len(lines)):
                depth += lines[j].count("{") - lines[j].count("}")
                if depth == 0 and j > i:
                    out.append((m.group(1), i, j))
                    i = j
                    break
        i += 1
    return out


def analyse(lines, fname, start, end, statics):
    locals_ = {}
    for k in range(start + 1, end):
        m = LOCAL.match(lines[k])
        if m:
            locals_[m.group(2)] = (m.group(1).strip(), m.group(3), k)
    body = "\n".join(lines[start:end + 1])
    used_statics = {n: t for n, t in statics.items() if re.search(r"\b%s\b" % n, body)}
    names = set(locals_) | set(used_statics)
    if not names:
        return None
    offsets = sorted({off(n) for n in names})
    small = []
    for n, (t, arr, _) in locals_.items():
        if arr or not re.search(r"&%s\b" % n, body):
            continue
        sz = SIZES.get(t, 4 if "*" in t else None)
        if sz is None:
            continue
        nxt = [o for o in offsets if o > off(n)]
        gap = (nxt[0] - off(n)) if nxt else None
        if gap is not None and gap > sz:
            small.append(f"{n}({t}, gap {gap})")
    return locals_, used_statics, small


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+")
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--check", action="store_true")
    g.add_argument("--fix", action="store_true")
    ap.add_argument("--all", action="store_true", help="--fix: also functions with only small slots")
    args = ap.parse_args()
    for path in args.files:
        lines = open(path).read().split("\n")
        statics = {}
        static_lines = {}
        for k, ln in enumerate(lines):
            m = STATIC.match(ln)
            if m:
                statics[m.group(2)] = m.group(1).strip()
                static_lines[m.group(2)] = k
        changed = False
        # process functions from the bottom so line numbers stay valid
        for fname, start, end in reversed(split_functions(lines)):
            a = analyse(lines, fname, start, end, statics)
            if not a:
                continue
            locals_, used_statics, small = a
            if not used_statics and not small:
                continue
            if args.check:
                print(f"{path}\t{fname}\tstatics {sorted(used_statics)}\tsmall {small}")
                continue
            frame, widths = asm_info(fname)
            if frame is None:
                print(f"{path}: {fname}: no stack frame in the original, skipped")
                continue
            if not used_statics and not args.all:
                pass
            defs = []
            for n, (t, arr, k) in sorted(locals_.items(), key=lambda x: off(x[0])):
                if arr:
                    defs.append(f"#define {n} (*({t} (*){arr})&m2c_stk.b[0x{off(n):X}])")
                else:
                    defs.append(f"#define {n} (*({t} *)&m2c_stk.b[0x{off(n):X}])")
                lines[k] = None
            for n in sorted(used_statics, key=off):
                t = widths.get(off(n), used_statics[n])
                defs.append(f"#define {n} (*({t} *)&m2c_stk.b[0x{off(n):X}])")
            undefs = [f"#undef {d.split()[1]}" for d in defs]
            top = max(off(n) for n in list(locals_) + list(used_statics))
            size = max(frame, top + 0x40)
            # insert the frame as the first declaration
            lines[start] = lines[start] + f"\n    union {{ f64 align; u8 b[0x{size:X}]; }} m2c_stk; /* m2c stack slots at their original offsets (tools/m2c_frame.py) */"
            lines[end] = lines[end] + "\n" + "\n".join(undefs)
            lines[start] = "\n".join(defs) + "\n" + lines[start]
            changed = True
        if changed:
            used = set()
            text = "\n".join(l for l in lines if l is not None)
            for n, k in static_lines.items():
                pass
            # drop statics that are now macros
            out = []
            for ln in text.split("\n"):
                m = STATIC.match(ln)
                if m and re.search(r"#define %s \(" % m.group(2), text):
                    continue
                out.append(ln)
            open(path, "w").write("\n".join(out))
            print(f"{path}: rewritten")


if __name__ == "__main__":
    main()
