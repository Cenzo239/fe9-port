#!/usr/bin/env python3
# tools/port/floatargs_scan.py (run from the repo root): scan generated host TUs: calls to functions whose definition (defs.tsv) has float params,
# where the call passes a different argument list shape (count / int-vs-float order)
import re, sys, os, glob, collections
ROOT = "build/port-host/tu"
defs = {}
for l in open(ROOT + "/defs.tsv"):
    p = l.rstrip("\n").split("\t")
    if len(p) < 3: continue
    name, ret, params = p[0], p[1], p[2]
    ps = [] if params.strip() in ("void", "") else [x.strip() for x in params.split(",")]
    defs[name] = ps
def isfloat(t): return re.match(r"^(const\s+)?(f32|f64|float|double)\b", t) is not None
fdefs = {n: ps for n, ps in defs.items() if any(isfloat(t) for t in ps) and "..." not in ps}
def split_args(s, i):
    # s[i] == '(' ; return list of args and end index
    depth = 0; args = []; cur = ""; j = i
    while j < len(s):
        c = s[j]
        if c in "([{": depth += 1
        if c in ")]}":
            depth -= 1
            if depth == 0:
                if cur.strip() or args: args.append(cur.strip())
                return args, j
        if c == "," and depth == 1: args.append(cur.strip()); cur = ""
        elif depth >= 1 and not (depth == 1 and c == "(" and j == i): cur += c
        j += 1
    return None, j
callre = re.compile(r"\b(fn_[0-9A-F]{8}|[A-Za-z_]\w*)\s*\(")
out = collections.defaultdict(list)
for f in glob.glob(ROOT + "/gen/**/*.cpp", recursive=True) + glob.glob(ROOT + "/gen/**/*.c", recursive=True):
    if f.endswith(".c") and os.path.exists(f + ".cpp"): continue
    src = open(f, errors="replace").read()
    for m in callre.finditer(src):
        n = m.group(1)
        if n not in fdefs: continue
        # skip declarations / definitions: preceded by a type word on the same line start
        ls = src.rfind("\n", 0, m.start()) + 1
        pre = src[ls:m.start()]
        if re.search(r"^\s*(extern\s+)?(static\s+)?(inline\s+)?[\w\s\*<>]+$", pre) and not re.search(r"(=|return|\(|,)\s*$", pre) and pre.strip() and not pre.strip().endswith(("=", "(", ",")):
            # likely a declaration "T fn(" -- check by looking for ';' or '{' after ')'
            pass
        args, end = split_args(src, m.end() - 1)
        if args is None: continue
        after = src[end + 1:end + 3]
        tail = src[end + 1:end + 40].lstrip()
        if tail.startswith("{") or (tail.startswith(";") and re.search(r"\b(void|s32|u32|f32|int|u8|s16|u16|s8|M2C_UNK|f64)\b[\s\*]*$", pre.strip()[:-0] if False else pre)):
            continue   # definition or declaration
        if any(re.search(r"\b(s32|u32|f32|u8|s16|u16|s8|int|float|double|void)\s*\*?\s*$", a) for a in args if " " in a and "=" in a): continue
        ps = fdefs[n]
        if len(args) != len(ps):
            line = src.count("\n", 0, m.start()) + 1
            out[n].append((f, line, len(args), len(ps), ", ".join(args)[:120]))
for n in sorted(out):
    for f, line, na, np, a in out[n]:
        print(f"{n}\t{np} params\t{na} args\t{f.replace(ROOT + '/gen/', '')}:{line}\t{a}")
