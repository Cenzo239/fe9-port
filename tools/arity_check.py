#!/usr/bin/env python3
"""Compare the argument counts of calls inside functions with what the callee's asm reads.

  tools/implicit_args.py --json build/match/arity.json
  tools/arity_check.py build/match/arity.json [--tsv | FN:FILE ...] [--ctx]

For every call `callee(...)` in the definition of each function (default: the equivalent
functions of docs/EQUIVALENT.tsv, wip files skipped), the prototype in scope (block scope
first, else the last file-scope declaration/definition before the function) gives the
integer and float parameter counts. Reported:

  MORE   the prototype has more integer (or float) parameters than the callee's asm reads
         (a fake argument used to force a register, or an unused real parameter);
  FEWER  the prototype / call passes fewer integer (or float) arguments than the asm reads
         (the value is left in a register by accident: pass it explicitly);
  ARGS   the call passes another number of arguments than its prototype has.

--ctx prints, for FEWER, the instructions of the original that last wrote each missing
register before every `bl callee` (what to pass). Arity comes from implicit_args.py (CFG
dataflow); it undercounts unused parameters, so MORE is a lead, not a proof.
"""
import sys, os, re, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import draft_triage as dt  # noqa: E402

FLOAT = re.compile(r"^\s*(const\s+)?(f32|f64|float|double)\b(?!\s*\*)")
KW = {"if", "while", "for", "switch", "return", "sizeof", "else", "do", "case"}


def split(pl):
    out = []; d = 0; cur = ""
    for ch in pl:
        if ch in "([{": d += 1
        elif ch in ")]}": d -= 1
        if ch == "," and d == 0: out.append(cur); cur = ""
        else: cur += ch
    if cur.strip(): out.append(cur)
    return out


def counts(ps):
    if not ps or [p.strip() for p in ps] == ["void"]:
        return 0, 0, False
    var = any("..." in p for p in ps)
    ps = [p for p in ps if "..." not in p]
    nf = sum(1 for p in ps if FLOAT.match(p))
    return len(ps) - nf, nf, var


PROTO = re.compile(r"(?:^|[;{}\n])[ \t]*(?:extern\s+(?:\"C\"\s+)?)?(?:static\s+)?(?:inline\s+)?"
                   r"[A-Za-z_][\w \t\*]*?[\s\*]\b(%s)\s*\(([^;{}()]*)\)\s*([;{])")


def protos(text, name):
    return [(m.start(1), m.group(2)) for m in re.finditer(PROTO.pattern % re.escape(name), text)]


def calls(body, name):
    for m in re.finditer(r"(?<![\w.>])%s\s*\(" % re.escape(name), body):
        pre = body[max(0, m.start() - 60):m.start()]
        # skip prototypes: preceded by a type word
        if re.search(r"(?:\bvoid|\bs32|\bu32|\bs16|\bu16|\bs8|\bu8|\bf32|\bf64|\bint|\bchar|\*|\bM2C_UNK|\bBOOL|\bstruct\s+\w+|\b\w+_t)\s*$", pre):
            continue
        i = m.end(); d = 1
        while i < len(body) and d:
            if body[i] == "(": d += 1
            elif body[i] == ")": d -= 1
            i += 1
        yield m.start(), body[m.end():i - 1]


def ctx(fn, callee, regs, idx):
    ins = idx.get(fn) or []
    out = []
    for k, (pc, i) in enumerate(ins):
        if i.split(" ")[0] == "bl" and i.split(" ", 1)[1].strip() == callee:
            parts = []
            for r in regs:
                w = None
                for pc2, i2 in reversed(ins[max(0, k - 40):k]):
                    mn, _, ops = i2.partition(" ")
                    if mn in ("bl", "blr", "bctrl") or mn.startswith("b") and mn not in ("bl",) and False:
                        break
                    first = ops.split(",")[0].strip()
                    if first == r and not mn.startswith(("st", "cmp", "b", "mt")):
                        w = "%x: %s" % (pc2, i2); break
                    if mn == "bl":
                        break
                parts.append("%s <- %s" % (r, w or "(unset since call/entry)"))
            out.append("    bl@%x: %s" % (pc, "; ".join(parts)))
    return out


def check(fn, src, ar, idx, show):
    try: t = open(src).read()
    except Exception: return []
    d = eqperm.find_def(t, fn)
    if not d: return []
    a, b = d; body = t[a:b]
    head = body[:body.find("{") + 1]
    res = []
    names = set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", body[len(head):]))
    for name in sorted(names):
        if name in KW or name not in ar or name == fn: continue
        ni, nfl = ar[name]
        pr = protos(body, name)
        if pr: pl = pr[-1][1]
        else:
            pr = [p for p in protos(t[:a], name)]
            if not pr: continue
            pl = pr[-1][1]
        pi, pf, var = counts(split(pl))
        if var: continue
        msgs = []
        if pi > ni or pf > nfl:
            msgs.append("MORE proto(%d i, %d f) asm(%d i, %d f)" % (pi, pf, ni, nfl))
        if pi < ni or pf < nfl:
            msgs.append("FEWER proto(%d i, %d f) asm(%d i, %d f)" % (pi, pf, ni, nfl))
        for pos, args in calls(body[len(head):], name):
            na = len(split(args)) if args.strip() and args.strip() != "void" else 0
            if na != pi + pf:
                msgs.append("ARGS call passes %d, proto has %d" % (na, pi + pf)); break
        for msg in msgs:
            res.append("%s\t%s\t%s(%s)\t%s" % (fn, name, name, " ".join(pl.split()), msg))
            if show and msg.startswith("FEWER") and pi < ni:
                res += ctx(fn, name, ["r%d" % (3 + k) for k in range(pi, ni)], idx)
    return res


def main():
    ar = json.load(open(sys.argv[1]))
    show = "--ctx" in sys.argv
    jobs = []
    rest = [x for x in sys.argv[2:] if not x.startswith("--")]
    if rest:
        for x in rest:
            fn, src = x.split(":", 1); jobs.append((fn, src))
    else:
        for l in open("docs/EQUIVALENT.tsv"):
            if l.startswith("#"): continue
            fn, cls, w, sz, src = l.rstrip("\n").split("\t")
            if cls == "unplaced" or "/wip/" in src: continue
            jobs.append((fn, src))
    idx = dt.asm_index() if show else {}
    for fn, src in jobs:
        for line in check(fn, src, ar, idx, show):
            print(line + ("" if line.startswith("    ") else "\t" + src))


if __name__ == "__main__":
    main()
