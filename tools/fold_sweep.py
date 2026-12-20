#!/usr/bin/env python3
"""Fold single-use temporaries into the statement that uses them (wider than tmp_sweep.py).

  tools/fold_sweep.py [--far] [--assign] [-j N] [FN ...]

MWCC evaluates call arguments right to left, and a temporary changes the register
allocation even when the order of the calls stays the same (round 4). tmp_sweep.py only folds
`v = call(...);` into a following expression statement. This sweep also folds
  - declarations with an initialiser (`T v = expr;`, the declaration goes away),
  - expressions without a call (loads, arithmetic),
  - into the head of the next statement: `if (..)`, `while (..)`, `switch (..)`, `return ..;`,
and tries each single fold, then all folds chained. --far also folds into a later single use
anywhere (kept only when the function becomes exact); --assign moves `v = e;` into the next
if/while/switch condition as `(v = e)` when v is used again later. A variant is kept only when classdiff
says the function became exact or kept its class with fewer words (and no other function of
the unit got worse); variants go to build/match/fold_sweep/<fn>/ (apply them by hand).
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

TYPE = r"(?:(?:const|volatile|unsigned|signed|struct|register)\s+)*[A-Za-z_]\w*(?:\s*\*+\s*|\s+)"
ASSIGN = re.compile(r"\n([ \t]*)(" + TYPE + r")?([A-Za-z_]\w*)\s*=(?!=)\s*([^;{}]+?)\s*;[ \t]*(?=\n)")
FAR = "--far" in sys.argv
ASSIGN_IN = "--assign" in sys.argv  # also try assignments moved into the next condition
KW = ("return", "if", "while", "switch", "for", "else", "do", "case", "goto", "sizeof")


def balanced(s, i):
    """s[i] == '(' -> index after the matching ')'."""
    d = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            d += 1
        elif s[j] == ")":
            d -= 1
            if d == 0:
                return j + 1
    return -1


def next_head(rest):
    """(start, end) of the part of the next statement where a use may be folded."""
    m = re.match(r"\s*", rest)
    i = m.end()
    km = re.match(r"(if|while|switch)\s*\(", rest[i:])
    if km:
        p = i + km.end() - 1
        e = balanced(rest, p)
        return (p, e) if e > 0 else None
    km = re.match(r"return\b", rest[i:])
    j = rest.find(";", i)
    if j < 0:
        return None
    if re.search(r"[{}]", rest[i:j]) or re.match(r"(for|do|else|case|default)\b", rest[i:]):
        return None
    return (i, j + 1)


def ok_use(head, um):
    pre = head[:um.start()].rstrip()
    post = head[um.end():].lstrip()
    if re.match(r"(=(?!=)|\+\+|--|[-+*/%&|^]=|<<=|>>=)", post):
        return False  # assigned
    if (pre.endswith("&") and not pre.endswith("&&")) or pre.endswith("++") or pre.endswith("--"):
        return False  # address taken / modified
    return True


def variants(t, fn):
    d = eqperm.find_def(t, fn)
    if not d:
        return
    a, b = d
    s = t[a:b]
    for m in ASSIGN.finditer(s):
        ty, v, expr = m.group(2), m.group(3), m.group(4)
        if v in KW or (ty and ty.strip() in KW) or (ty and ty.strip() in ("return", "else")):
            continue
        if ty and re.match(r"(return|else|case|goto)\b", ty.strip()):
            continue
        if re.search(r"\b%s\b" % re.escape(v), expr):
            continue
        if "," in expr and expr.count("(") == 0:
            continue
        rest = s[m.end():]
        h = next_head(rest)
        if not h:
            continue
        head = rest[h[0]:h[1]]
        uses = list(re.finditer(r"(?<![\w.>])%s\b" % re.escape(v), head))
        tag = ""
        if not uses and FAR:
            # --far: the single later use anywhere (accepted only when the function becomes exact)
            uses = list(re.finditer(r"(?<![\w.>])%s\b" % re.escape(v), rest))
            if len(uses) != 1 or re.search(r"(?<![\w.>])%s\b" % re.escape(v), s[:m.start()].split("{", 1)[1] if False else ""):
                continue
            h = (0, len(rest)); head = rest; tag = "FAR "
        if len(uses) != 1:
            continue
        if re.search(r"\b%s\b" % re.escape(v), rest[h[1]:]):
            # still used later: `v = e; if (..v..)` -> `if (..(v = e)..)` (not for declarations)
            if ASSIGN_IN and not ty and not tag and re.match(r"\s*(if|while|switch)\b", rest) and ok_use(head, uses[0]):
                um = uses[0]
                newhead = head[:um.start()] + "(%s = %s)" % (v, expr) + head[um.end():]
                yield "ASSIGN %s = %s" % (v, " ".join(expr.split())[:60]), t[:a] + s[:m.start()] + rest[:h[0]] + newhead + rest[h[1]:] + t[b:]
            continue
        if not ok_use(head, uses[0]):
            continue
        um = uses[0]
        pre = head[:um.start()].rstrip()[-1:]
        post = head[um.end():].lstrip()[:1]
        sub = expr if (pre in "(,=" and post in "),;") or re.fullmatch(r"[\w.\->\[\]]+", expr) else "(" + expr + ")"
        newhead = head[:um.start()] + sub + head[um.end():]
        # drop the assignment (keep the newline before the next statement)
        ns = s[:m.start()] + rest[:h[0]] + newhead + rest[h[1]:]
        if ty:
            # the declaration disappears; a later re-declaration must not clash
            pass
        else:
            # if v was declared without initialiser and is now unused, drop `T v;`
            body_after = ns
            if len(re.findall(r"\b%s\b" % re.escape(v), body_after)) == 1:
                ns = re.sub(r"\n[ \t]*" + TYPE + re.escape(v) + r"\s*;[ \t]*(?=\n)", "", ns, count=1)
        yield tag + "%s%s = %s" % ((ty or "").strip() + " " if ty else "", v, " ".join(expr.split())[:60]), t[:a] + ns + t[b:]


def chain(t, fn, n=16):
    k = 0
    while k < n:
        nxt = next((x for x in variants(t, fn) if not x[0].startswith(("FAR", "ASSIGN"))), None)
        if not nxt:
            break
        t = nxt[1]
        k += 1
    return k, t


def better(lines, fn):
    mine = [x for x in lines if x.startswith(fn + " ")]
    if not mine:
        return False
    m0 = re.findall(r"\('(\w+)', (\d+),", mine[0])
    if len(m0) != 2:
        return False
    return m0[1][0] == "exact" or (m0[0][0] == m0[1][0] and int(m0[1][1]) < int(m0[0][1]))


def work(job):
    fn, cls, w, src = job
    out = []
    try:
        t = open(src).read()
    except Exception:
        return out
    vs = list(variants(t, fn))
    if not vs:
        return out
    if len(vs) > 1:
        n, ct = chain(t, fn)
        if n > 1:
            vs.append(("all %d folds" % n, ct))
    os.makedirs("build/tmp", exist_ok=True)
    with tempfile.TemporaryDirectory(dir="build/tmp") as td:
        s0 = eqperm.score_fns(eqperm.compile_text(src, t if DRAFTS else t[:eqperm.find_def(t, fn)[1]] + "\n", td), fn)
        for i, (desc, new) in enumerate(vs):
            s1 = eqperm.score_fns(eqperm.compile_text(src, new if DRAFTS else new[:eqperm.find_def(new, fn)[1]] + "\n", td), fn)
            res = "%s %s %s: %s; score %s -> %s" % (fn, cls, w, desc, s0, s1)
            ok = False
            if s1 < s0 or s1 == 0:
                dd = os.path.join(ROOT, ("build/match/draft_fold" if DRAFTS else "build/match/fold_sweep"), fn)
                os.makedirs(dd, exist_ok=True)
                p = os.path.join(dd, "%d_%s" % (i, os.path.basename(src)))
                open(p, "w").write(new)
                try:
                    ok, lines = classdiff.compare(src, p, fn)
                except Exception:
                    ok, lines = False, ["compile failed"]
                ok = bool(ok) and (fnrows.better if DRAFTS else better)(lines, fn)
                if desc.startswith("FAR") and not any(x.startswith(fn + " ") and "'exact'" in x.split("->")[1] for x in lines):
                    ok = False
                res += " " + ("OK" if ok else "BAD") + " " + " ; ".join(lines) + " FILE " + p
            out.append((res, ok, s1))
    return out


if __name__ == "__main__":
    args = sys.argv[1:]
    jobs_n = 8
    if "-j" in args:
        k = args.index("-j")
        jobs_n = int(args[k + 1])
        del args[k:k + 2]
    only = set(x for x in args if not x.startswith("--"))
    FAR = "--far" in args
    jobs = []
    for fn, cls, w, sz, src in fnrows.rows():
        if cls == "unplaced" or "/wip/" in src:
            continue
        if only and fn not in only:
            continue
        jobs.append((fn, cls, w, src))
    with concurrent.futures.ProcessPoolExecutor(jobs_n) as ex:
        for out in ex.map(work, jobs):
            for res, ok, s1 in out:
                print(res, flush=True)
