#!/usr/bin/env python3
"""Remove the pragma hacks around equivalent functions where they change nothing (or help).

  tools/pragma_strip.py [--apply] [-j N] FN:FILE ...
  tools/pragma_strip.py [--apply] [-j N] --tsv        every function in docs/EQUIVALENT.tsv

Two shapes are tried for each function:
  push  `#pragma push` + settings right before the definition and `#pragma pop` right after;
  pairs `#pragma X v` right before and `#pragma X reset` right after (all pairs together,
        then each pair alone; cplusplus/push/pop lines are kept).
A variant is kept when tools/classdiff.py finds no function of the unit worse and the
function's own differing-word count does not rise (it may fall or change class within the
equivalent ones). With --apply the variant is written, then the same removal is tried in
every merged copy (other non-wip files defining the function). Exact code must stay
byte-identical: check obj_baseline.py after the build.
"""
import concurrent.futures
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import classdiff  # noqa: E402

TMP = os.path.join(ROOT, "build/match/pragma_strip")
SKIP = ("cplusplus", "push", "pop")


def push_variant(text, fn):
    d = eqperm.find_def(text, fn)
    if not d:
        return None
    s, e = d
    lines = text[:s].split("\n")[:-1]
    i, push = len(lines) - 1, None
    while i >= 0 and i >= len(lines) - 12:
        l = lines[i].strip()
        if l.startswith("#pragma push"):
            push = i
            break
        if l.startswith("#pragma") or l == "" or l.startswith("extern") or l.startswith("//"):
            i -= 1
            continue
        break
    if push is None:
        return None
    m = re.match(r"(\s*)#pragma pop\n", text[e:])
    if not m:
        return None
    keep = [l for l in lines[push + 1:] if not (l.strip().startswith("#pragma") and "cplusplus" not in l)]
    return "\n".join(lines[:push] + keep) + "\n" + text[len("\n".join(lines)) + 1:e] + "\n" + text[e + m.end():]


def pairs(text, fn):
    d = eqperm.find_def(text, fn)
    if not d:
        return None
    s, e = d
    before = text[:s].split("\n")[:-1]
    bidx, i = [], len(before) - 1
    while i >= 0 and i >= len(before) - 15:
        l = before[i].strip()
        if l.startswith("#pragma"):
            w = l.split()
            if len(w) >= 3 and w[1] not in SKIP and w[2] != "reset":
                bidx.append((i, w[1]))
            i -= 1
            continue
        if l == "" or l.startswith("extern") or l.startswith("//"):
            i -= 1
            continue
        break
    after = text[e:].split("\n")
    aidx, j = [], 1
    while j < len(after) and j < 15:
        l = after[j].strip()
        if l.startswith("#pragma"):
            w = l.split()
            if len(w) >= 3 and w[2] == "reset":
                aidx.append((j, w[1]))
            j += 1
            continue
        if l == "":
            j += 1
            continue
        break
    out, used = [], set()
    for bi, nm in bidx:
        for aj, an in aidx:
            if an == nm and aj not in used:
                used.add(aj)
                out.append((bi, aj, nm))
                break
    return before, text[len("\n".join(before)) + 1:e], after, out


def pairs_variant(text, fn, sel):
    before, body, after, _ = pairs(text, fn)
    rb, ra = {p[0] for p in sel}, {p[1] for p in sel}
    return "\n".join(l for k, l in enumerate(before) if k not in rb) + "\n" + body + \
        "\n".join(l for k, l in enumerate(after) if k not in ra)


def variants(text, fn):
    v = push_variant(text, fn)
    if v:
        yield "push", v
    r = pairs(text, fn)
    if r and r[3]:
        prs = r[3]
        for sel in [prs] + ([[p] for p in prs] if len(prs) > 1 else []):
            yield "+".join(x[2] for x in sel), pairs_variant(text, fn, sel)


def check(src, fn, text):
    d = os.path.join(TMP, fn)
    os.makedirs(d, exist_ok=True)
    p = os.path.join(d, os.path.basename(src))
    open(p, "w").write(text)
    ok, lines = classdiff.compare(src, p, fn)
    if ok:
        for l in lines:
            if l.startswith(fn + " "):
                a = eval(l.split(" -> ")[0][len(fn) + 1:])
                b = eval(l.split(" -> ")[1].replace(" WORSE", ""))
                if b[1] > a[1] and classdiff.rank(b) >= classdiff.rank(a):
                    ok = False
    return ok, lines


def try_fn(job, apply=False):
    fn, src = job
    t = open(src).read()
    for name, v in variants(t, fn):
        ok, lines = check(src, fn, v)
        if ok:
            if apply:
                open(src, "w").write(v)
            return fn, src, name, lines
    return fn, src, None, []


def copies(fn, src):
    r = subprocess.run("grep -rlE '^[^;]*\\b%s *\\([^;]*$' src | grep -E '\\.(c|cpp)$' | grep -v /wip/" % fn,
                       shell=True, capture_output=True, text=True, cwd=ROOT)
    return [x for x in r.stdout.split() if x != src and eqperm.find_def(open(x).read(), fn)]


def main():
    args = sys.argv[1:]
    apply = "--apply" in args
    j = int(args[args.index("-j") + 1]) if "-j" in args else 4
    jobs = []
    if "--tsv" in args:
        for l in open("docs/EQUIVALENT.tsv"):
            if not l.startswith("#"):
                p = l.rstrip("\n").split("\t")
                jobs.append((p[0], p[4]))
    jobs += [tuple(a.split(":", 1)) for a in args if a.startswith("fn_")]
    with concurrent.futures.ProcessPoolExecutor(j) as ex:
        found = [r for r in ex.map(try_fn, jobs) if r[2]]
    for fn, src, name, lines in found:
        print(fn, src, name, " ; ".join(lines), flush=True)
        if apply:
            r = try_fn((fn, src), True)
            print("  APPLIED" if r[2] else "  not applied (file changed)", flush=True)
            for c in copies(fn, src):
                r = try_fn((fn, c), True)
                print("  copy", c, "APPLIED " + r[2] if r[2] else "-", flush=True)


if __name__ == "__main__":
    main()
