#!/usr/bin/env python3
"""Find and verify functions to contribute to a fepor-decomp checkout.

  fepor_contrib.py candidates <fepor-dir> <out.json>
      Functions at 100 % in our build/GFEE01/report.json but below 100 % in
      fepor's report, grouped by our source file (one group per function for
      big shared files). Needs both reports to be current.

  fepor_contrib.py trial <fepor-dir> <groups.json>
      For each group: run export_fepor.py, rebuild fepor's report, keep the
      change (git add) only if every function of the group reaches 100 % and
      no function anywhere got worse; otherwise restore src/ from the index.

  fepor_contrib.py ablate <fepor-dir> <target-report.json>
      Remove pragma lines that the exports added, block by block (then line by
      line), as long as no function falls below target-report.json.

  fepor_contrib.py compare <a-report.json> <b-report.json>
      Functions whose match % differs, plus the matched totals.
"""
import difflib
import json
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def by_addr(path):
    d = {}
    for u in json.load(open(path))["units"]:
        for f in u.get("functions", []):
            a = f.get("metadata", {}).get("virtual_address")
            if a is not None:
                d[int(a)] = (f["name"], u["name"], f.get("fuzzy_match_percent", 0))
    return d


def by_key(path):
    r = json.load(open(path))
    return {
        (u["name"], f["name"]): f.get("fuzzy_match_percent", 0)
        for u in r["units"]
        for f in u.get("functions", [])
    }, r["measures"]["matched_functions"]


def report(fe):
    r = subprocess.run(["ninja", "build/GFEE01/report.json"], cwd=fe, capture_output=True, text=True)
    if r.returncode:
        return None
    return by_key(os.path.join(fe, "build/GFEE01/report.json"))


def candidates(fe, out):
    ours = by_addr(os.path.join(HERE, "build/GFEE01/report.json"))
    theirs = by_addr(os.path.join(fe, "build/GFEE01/report.json"))
    groups = {}
    for a, (n, u, p) in sorted(ours.items()):
        if p != 100 or a not in theirs or theirs[a][2] >= 100:
            continue
        base = u.replace("main/", "src/", 1)
        src = next((base + e for e in (".c",) if os.path.exists(os.path.join(HERE, base + e))), None)
        if not src:
            continue
        key = src
        g = groups.setdefault(key, [src, [], []])
        g[1].append(n)
        g[2].append(a)
    json.dump(list(groups.values()), open(out, "w"), indent=0)
    print(len(groups), "groups,", sum(len(g[1]) for g in groups.values()), "functions")


def trial(fe, groups_path):
    base = report(fe)
    assert base, "fepor does not build"
    base_map, _ = base
    addr_of = {}
    def attempt(src, funcs, addrs):
        nonlocal base_map
        r = subprocess.run(
            [sys.executable, "tools/export_fepor.py", fe, src] + funcs, cwd=HERE, capture_output=True, text=True
        )
        if r.returncode:
            print("EXPORTFAIL", funcs, r.stderr.strip()[-200:], flush=True)
            subprocess.run(["git", "checkout", "-q", "--", "src"], cwd=fe)
            return False
        new = report(fe)
        why = "build failed"
        ok = False
        if new:
            new_map, _ = new
            theirs = by_addr(os.path.join(fe, "build/GFEE01/report.json"))
            got = [a for a in addrs if a in theirs and theirs[a][2] == 100]
            worse = [k for k, v in base_map.items() if new_map.get(k, -1) < v]
            ok = len(got) == len(addrs) and not worse
            why = f"got {len(got)}/{len(addrs)}, worse {worse[:3]}"
        print("KEEP" if ok else "DROP", funcs, "" if ok else why, flush=True)
        if ok:
            base_map = new_map
            subprocess.run(["git", "add", "-A", "src"], cwd=fe)
        else:
            subprocess.run(["git", "checkout", "-q", "--", "src"], cwd=fe)
        return ok

    for src, funcs, addrs in json.load(open(groups_path)):
        # whole file first; if that fails, one function at a time
        if not attempt(src, funcs, addrs) and len(funcs) > 1:
            for f, a in zip(funcs, addrs):
                attempt(src, [f], [a])
    print("DONE", flush=True)


def ablate(fe, target_path):
    target, _ = by_key(target_path)

    def ok():
        r = report(fe)
        return bool(r) and all(r[0].get(k, 0) >= v for k, v in target.items())

    files = subprocess.run(["git", "diff", "--cached", "--name-only"], cwd=fe, capture_output=True, text=True).stdout.split()
    files += subprocess.run(["git", "diff", "--name-only"], cwd=fe, capture_output=True, text=True).stdout.split()
    for p in sorted(set(files)):
        path = os.path.join(fe, p)
        orig = subprocess.run(["git", "show", "HEAD:" + p], cwd=fe, capture_output=True, text=True).stdout.split("\n")
        L = open(path).read().split("\n")
        added = set()
        for tag, _, _, j1, j2 in difflib.SequenceMatcher(None, orig, L, autojunk=False).get_opcodes():
            if tag in ("insert", "replace"):
                added |= set(range(j1, j2))
        blocks = []
        for i, l in enumerate(L):
            if i in added and l == "#pragma push":
                j, b = i + 1, []
                while j < len(L) and j in added and L[j].startswith("#pragma") and L[j] not in ("#pragma push", "#pragma pop"):
                    b.append(j)
                    j += 1
                if b:
                    blocks.append(b)
        removed = set()

        def write(rm):
            open(path, "w").write("\n".join(l for k, l in enumerate(L) if k not in rm))

        for b in blocks:
            write(removed | set(b))
            if ok():
                removed |= set(b)
                continue
            for i in b:
                write(removed | {i})
                if ok():
                    removed.add(i)
        write(removed)
        # drop push/pop pairs that are now empty
        L2 = open(path).read().split("\n")
        drop = set()
        for i, l in enumerate(L2):
            if l == "#pragma push" and i + 1 < len(L2) and not L2[i + 1].startswith("#pragma"):
                d = 0
                for j in range(i, len(L2)):
                    if L2[j] == "#pragma push":
                        d += 1
                    elif L2[j] == "#pragma pop":
                        d -= 1
                        if d == 0:
                            drop |= {i, j}
                            break
        open(path, "w").write("\n".join(l for i, l in enumerate(L2) if i not in drop))
        if not ok():
            open(path, "w").write("\n".join(L2))
        print(p, "pragmas removed:", len(removed), flush=True)
    print("final", ok(), flush=True)


def compare(a, b):
    ma, na = by_key(a)
    mb, nb = by_key(b)
    for k in sorted(set(ma) | set(mb)):
        if ma.get(k) != mb.get(k):
            print(k, ma.get(k), "->", mb.get(k))
    print("matched", na, "->", nb)


if __name__ == "__main__":
    cmd, *args = sys.argv[1:]
    {"candidates": candidates, "trial": trial, "ablate": ablate, "compare": compare}[cmd](*args)
