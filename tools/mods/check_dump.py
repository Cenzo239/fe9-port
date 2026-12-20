#!/usr/bin/env python3
"""Compare a runtime texture dump with the offline key table (texkeys.py).

The port writes every texture it binds without a replacement to
DIR/texture_dumps/tex1_*.dds when run with FE9_TEX_DUMP=DIR (Aurora). Each dump name is the
replacement key Aurora computed at bind time. This script reports how many dumped keys are in
the table (by format, CI4/CI8 separately), which disc source they belong to, and the keys that
have no source on the disc (render-to-texture, EFB copies, movie frames, or a key mismatch).

usage: check_dump.py KEYS.tsv DUMP_DIR [DUMP_DIR ...]
"""
import collections
import os
import re
import sys

FMT = {0: "I4", 1: "I8", 2: "IA4", 3: "IA8", 4: "RGB565", 5: "RGB5A3", 6: "RGBA8", 8: "CI4", 9: "CI8",
       10: "CI14X2", 14: "CMPR"}


def main(argv):
    keys = {}
    with open(argv[0]) as f:
        next(f)
        for line in f:
            src, idx, w, h, fmt, key, png = line.rstrip("\n").split("\t")
            keys.setdefault(key, "%s #%s" % (src, idx))
    dumped = set()
    for d in argv[1:]:
        for dp, _, fns in os.walk(d):
            for fn in fns:
                m = re.match(r"(tex1_\d+x\d+_(?:m_)?[0-9a-f]{16}(?:_[0-9a-f]{16})?_\d+)", fn)
                if m:
                    dumped.add(m.group(1).replace("_m_", "_"))
    hit = collections.Counter()
    miss = collections.Counter()
    missing = []
    for k in sorted(dumped):
        fmt = FMT.get(int(k.rsplit("_", 1)[1]), k.rsplit("_", 1)[1])
        if k in keys:
            hit[fmt] += 1
        else:
            miss[fmt] += 1
            missing.append(k)
    print("dumped %d distinct textures: %d with a disc source, %d without" % (
        len(dumped), sum(hit.values()), sum(miss.values())))
    for fmt in sorted(set(hit) | set(miss)):
        print("  %-7s %5d matched  %5d unmatched" % (fmt, hit[fmt], miss[fmt]))
    if "-v" in os.environ.get("CHECK_DUMP", "") or len(missing) <= 40:
        for k in missing:
            print("  no source:", k)
    print("matched examples:")
    for k in [k for k in sorted(dumped) if k in keys][:12]:
        print("  %s  <- %s" % (k, keys[k]))


if __name__ == "__main__":
    main(sys.argv[1:])
