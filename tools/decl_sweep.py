#!/usr/bin/env python3
"""Reorder the top-level local declarations of equivalent functions (greedy hill climb).

  tools/decl_sweep.py [-j N] [--max-decls K] [--from-folds] [--full] [FN ...]

Declaration order changes MWCC's register colouring when values are born in the same block
(round 3: the icon-slot setters; round 5: fn_801976A4 after a fold). The declarations at the
start of the function body are split one name per line (`s32 a, *b;` -> `s32 a; s32 *b;`);
names without an initialiser move, initialised ones keep their order. Moves tried: each name
to the front, to the back, and each adjacent swap (--full: every position and every pair); the best one is kept and the search goes
on from there until nothing lowers the eqperm score. The result must pass classdiff (exact,
or the same class with fewer words); the variant goes to build/match/decl_sweep/<fn>/.
--from-folds also starts the climb from every fold of tools/fold_sweep.py (a far fold only
counts when the result is exact). --from-swaps also starts it from every swap of two adjacent
simple statements (assignments or calls on one line each, outside the declarations); a swap can
change the meaning, so a swap start only counts when the result is exact (round 7: fn_802590E0
needed a swapped pair of loads plus two declaration moves; neither helped alone).
"""
import sys, os, re, tempfile, concurrent.futures
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import classdiff  # noqa: E402
import fnrows  # noqa: E402
DRAFTS = "--drafts" in sys.argv  # drafts of build/c_coverage.json, scored by objdiff fuzzy
if DRAFTS:
    fnrows.use_fuzzy(eqperm)

BASE = r"(?:(?:register|const|volatile|unsigned|signed|struct|union|enum)\s+)*[A-Za-z_]\w*"
LINE = re.compile(r"^([ \t]*)(" + BASE + r")\s+([^;(){}=]+?);[ \t]*$")
NOTTYPE = {"return", "goto", "break", "continue", "case", "default", "else", "do", "if", "while", "for", "switch", "extern", "static"}


def parse(body):
    """-> (prefix, entries, suffix): entries are (indent, type, declarator) of the leading decls."""
    i = body.index("{") + 1
    lines = body[i:].split("\n")
    head = lines[0]
    lines = lines[1:]
    k = 0
    entries = []
    keep = []  # (index in entries order, raw line) for lines we cannot split (externs, protos, inits)
    order = []
    while k < len(lines):
        l = lines[k]
        if l.count(";") > 1 and "{" not in l and "}" not in l and "//" not in l and "/*" not in l:
            # several declarations / prototypes on one line: split them when every piece is one
            ind = re.match(r"^[ \t]*", l).group(0)
            pieces = [ind + x.strip() + ";" for x in l.split(";")[:-1]]
            if l.split(";")[-1].strip() == "" and all(
                    (LINE.match(x) and "=" not in x) or re.match(r"^\s*extern\b", x)
                    or re.match(r"^\s*" + BASE + r"[\s*]+\w+\s*\([^;]*\)\s*;\s*$", x) for x in pieces):
                lines[k:k + 1] = pieces
                continue
        if not l.strip():
            order.append(("raw", l)); k += 1; continue
        m = LINE.match(l)
        if m and m.group(2).split()[-1] not in NOTTYPE and m.group(2).split()[0] not in NOTTYPE:
            ty = m.group(2)
            parts = [p.strip() for p in m.group(3).split(",")]
            if all(re.fullmatch(r"\**\s*[A-Za-z_]\w*(\s*\[[^\]]*\])*", p) for p in parts):
                for p in parts:
                    order.append(("decl", (m.group(1), ty, p)))
                k += 1
                continue
        if re.match(r"^\s*(extern\b|static\b|#|//|/\*)", l) or (re.match(r"^\s*" + BASE + r"[\s*]+\w+\s*\([^;]*\)\s*;\s*$", l)):
            order.append(("raw", l)); k += 1; continue
        break
    pre = body[:i] + head + "\n"
    rest = "\n".join(lines[k:])
    return pre, order, rest


def render(pre, order, rest):
    out = []
    for kind, x in order:
        if kind == "raw":
            out.append(x)
        else:
            ind, ty, d = x
            out.append("%s%s %s;" % (ind, ty, d))
    return pre + "\n".join(out) + ("\n" if out else "") + rest


FULL = "--full" in sys.argv


def moves(order):
    idx = [i for i, (k, _) in enumerate(order) if k == "decl"]
    n = len(idx)
    decls = [order[i] for i in idx]
    seen = set()
    def place(new):
        o = list(order)
        for i, e in zip(idx, new):
            o[i] = e
        return o
    for a in range(n):
        for tgt in (range(n) if FULL else (0, n - 1)):
            if tgt == a: continue
            new = decls[:a] + decls[a + 1:]
            new.insert(tgt, decls[a])
            key = tuple(d[1][2] for d in new)
            if key not in seen:
                seen.add(key); yield "%s->%d" % (decls[a][1][2], tgt), place(new)
        for c in (range(a + 1, n) if FULL else ([a + 1] if a + 1 < n else [])):
            new = list(decls); new[a], new[c] = new[c], new[a]
            key = tuple(d[1][2] for d in new)
            if key not in seen:
                seen.add(key); yield "swap %s,%s" % (decls[a][1][2], decls[c][1][2]), place(new)


def better(lines, fn):
    mine = [x for x in lines if x.startswith(fn + " ")]
    if not mine:
        return False
    m0 = re.findall(r"\('(\w+)', (\d+),", mine[0])
    if len(m0) != 2:
        return False
    return m0[1][0] == "exact" or (m0[0][0] == m0[1][0] and int(m0[1][1]) < int(m0[0][1]))


def climb(t, fn, src, td, maxd):
    """Greedy declaration reordering of fn in text t -> (score of t, best score, steps, new text) or None."""
    d = eqperm.find_def(t, fn)
    if not d:
        return None
    a, b = d
    try:
        pre, order, rest = parse(t[a:b])
    except Exception:
        return None
    nd = sum(1 for k, _ in order if k == "decl")
    # later functions cannot change fn's code: compile only up to its end
    # drafts: the fuzzy score of a truncated unit differs from the report's (round 12), compile it whole
    tail = t[b:] if DRAFTS else "\n"
    s_orig = eqperm.score_fns(eqperm.compile_text(src, t[:b] + tail, td), fn)
    if nd < 2 or nd > maxd:
        return s_orig, s_orig, [], t
    sc = lambda o: eqperm.score_fns(eqperm.compile_text(src, t[:a] + render(pre, o, rest) + tail, td), fn)
    s0 = sc(order)
    if s0 > s_orig:
        # splitting the declarations made it worse: no reordering from this start
        return s_orig, s_orig, ["split form worse"], t
    cur, cs, steps = order, s0, []
    for it in range(12):
        best = None
        for desc, o in moves(cur):
            s = sc(o)
            if s < cs and (best is None or s < best[0]):
                best = (s, desc, o)
                if s == 0:
                    break
        if not best:
            break
        cs, cur = best[0], best[2]
        steps.append(best[1])
        if cs == 0:
            break
    if cs >= s_orig:
        return s_orig, s_orig, steps, t
    return s_orig, cs, steps, t[:a] + render(pre, cur, rest) + t[b:]


SIMPLE = re.compile(r"^\s*[^\s{}#/][^{};]*;\s*$")
CTRL = re.compile(r"\b(if|else|for|while|do|switch|case|default|return|goto|break|continue)\b")


def swaps(t, fn):
    """Texts with two adjacent simple statement lines of fn swapped (after the declarations)."""
    d = eqperm.find_def(t, fn)
    if not d:
        return
    a, b = d
    body = t[a:b]
    try:
        pre, order, rest = parse(body)
    except Exception:
        return
    head = render(pre, order, "")
    if not body.startswith(head):
        return
    off = a + len(head)
    lines = t[off:b].split("\n")
    ok = [bool(SIMPLE.match(l)) and not CTRL.search(l) and not LINE.match(l) for l in lines]
    for i in range(len(lines) - 1):
        if ok[i] and ok[i + 1] and lines[i].strip() != lines[i + 1].strip():
            nl = list(lines)
            nl[i], nl[i + 1] = nl[i + 1], nl[i]
            yield "SWAP %d %s|%s" % (i, lines[i].strip()[:30], lines[i + 1].strip()[:30]), t[:off] + "\n".join(nl) + t[b:]


def work(job):
    fn, cls, w, src, maxd, folds = job[:6]
    swp = job[6] if len(job) > 6 else False
    try:
        t = open(src).read()
    except Exception:
        return []
    starts = [("", t)]
    if folds:
        import fold_sweep
        fold_sweep.FAR = True
        vs = list(fold_sweep.variants(t, fn))
        starts += [(desc, v) for desc, v in vs]
        if len(vs) > 1:
            n, ct = fold_sweep.chain(t, fn)
            if n > 1:
                starts.append(("all %d folds" % n, ct))
    if swp:
        starts += list(swaps(t, fn))
    os.makedirs("build/tmp", exist_ok=True)
    out = []
    best = None
    with tempfile.TemporaryDirectory(dir="build/tmp") as td:
        s_t = None
        for desc, st in starts:
            r = climb(st, fn, src, td, maxd)
            if r is None:
                continue
            s_start, cs, steps, new = r
            if s_t is None:
                s_t = s_start
            if (desc.startswith("FAR") or desc.startswith("SWAP")) and cs != 0:
                continue
            if best is None or cs < best[0]:
                best = (cs, desc, steps, new)
            if cs == 0:
                break
        if best is None or s_t is None:
            return out
        cs, desc, steps, new = best
        res = "%s %s %s: score %s -> %s (%s%s)" % (fn, cls, w, s_t, cs, ("fold " + desc + "; ") if desc else "", ", ".join(steps))
        if cs < s_t:
            dd = os.path.join(ROOT, ("build/match/draft_decl" if DRAFTS else "build/match/decl_sweep"), fn)
            os.makedirs(dd, exist_ok=True)
            p = os.path.join(dd, os.path.basename(src))
            open(p, "w").write(new)
            try:
                ok, lines = classdiff.compare(src, p, fn)
            except Exception:
                ok, lines = False, ["compile failed"]
            ok = bool(ok) and (fnrows.better if DRAFTS else better)(lines, fn)
            if (desc.startswith("FAR") or desc.startswith("SWAP")) and not any(x.startswith(fn + " ") and "'exact'" in x.split("->")[1] for x in lines):
                ok = False
            res += " " + ("OK" if ok else "BAD") + " " + " ; ".join(lines) + " FILE " + p
        out.append(res)
    return out


if __name__ == "__main__":
    args = sys.argv[1:]
    jn, maxd = 8, 14
    if "-j" in args:
        k = args.index("-j"); jn = int(args[k + 1]); del args[k:k + 2]
    if "--max-decls" in args:
        k = args.index("--max-decls"); maxd = int(args[k + 1]); del args[k:k + 2]
    only = set(x for x in args if not x.startswith("--") and not x.isdigit())
    jobs = []
    for fn, cls, w, sz, src in fnrows.rows():
        if cls == "unplaced" or "/wip/" in src:
            continue
        if only and fn not in only:
            continue
        if "--max-words" in args and w.isdigit() and int(w) > int(args[args.index("--max-words") + 1]):
            continue
        jobs.append((fn, cls, w, src, maxd, "--from-folds" in args, "--from-swaps" in args))
    with concurrent.futures.ProcessPoolExecutor(jn) as ex:
        for out in ex.map(work, jobs):
            for r in out:
                print(r, flush=True)
