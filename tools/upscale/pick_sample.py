"""Pick a sample of source PNGs from every folder of work/src (largest-first + random), link them into OUT.
usage: pick_sample.py SRC_ROOT OUT_DIR N_PER_FOLDER..."""
import os, sys, random
from PIL import Image
src, out = sys.argv[1:3]; per = {"illust": 3, "s": 3, "zbg": 2, "zmap": 3, "zu": 2, "yme": 2, "ending": 2, "window": 4,
                                 "gmap": 1, "ymu": 1, "xwp": 1, "etc": 1, "system_cmp": 1, "title_cmp": 1, "zdbx_cmp": 1}
random.seed(9); os.makedirs(out, exist_ok=True); n = 0
for d, k in per.items():
    p = os.path.join(src, d)
    if not os.path.isdir(p): continue
    fs = [f for f in sorted(os.listdir(p)) if f.endswith(".png")]
    big = [f for f in fs if (lambda im: im.width * im.height >= 64 * 64)(Image.open(os.path.join(p, f)))]
    for f in random.sample(big, min(k, len(big))):
        dst = os.path.join(out, f)
        if not os.path.lexists(dst): os.symlink(os.path.abspath(os.path.join(p, f)), dst); n += 1
print(n, "linked")
