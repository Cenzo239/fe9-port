"""Assemble Face/ portraits like the game does: the base image (idx 1 etc.) has transparent holes for eyes and mouth;
the first frame of each part group (idx 2, 8, 11) has exactly the hole's size and is pasted in.
usage: face_composite.py SRC_BASE_DIR SRC_PART_DIR UP_BASE_DIR UP_PART_DIR OUT_DIR [scale]
Holes are found in the original-resolution base; parts matched by size; written as OUT_DIR/<base>.png (upscaled) and
OUT_DIR/orig/<base>.png (original). Prints holes that found no part."""
import sys, os, numpy as np, cv2
from PIL import Image
sb, sp, ub, up, out = sys.argv[1:6]; S = int(sys.argv[6]) if len(sys.argv) > 6 else 4
os.makedirs(out + "/orig", exist_ok=True)
for fn in sorted(os.listdir(sb)):
    char = fn.rsplit("_", 1)[0]
    a = np.asarray(Image.open(os.path.join(sb, fn)).convert("RGBA"))[..., 3]; H, W = a.shape
    n, _, st, _ = cv2.connectedComponentsWithStats((a == 0).astype(np.uint8), connectivity=4)
    holes = [tuple(int(v) for v in s[:4]) for s in st[1:] if s[4] >= 20 and s[0] > 0 and s[1] > 0 and s[0] + s[2] < W and s[1] + s[3] < H]
    parts = {}
    for i in tuple(int(v) for v in os.environ.get("FACE_PARTS", "1,7,10").split(",")):
        p = os.path.join(sp, "%s_%d.png" % (char, i))
        if os.path.exists(p): parts.setdefault(Image.open(p).size, i)
    for src_b, src_p, scale, dst in ((sb, sp, 1, out + "/orig"), (ub, up, S, out)):
        base = Image.open(os.path.join(src_b, fn)).convert("RGBA")
        for x, y, w, h in holes:
            i = parts.get((w, h))
            if i is None:
                if scale == 1: print("no part for", fn, (x, y, w, h))
                continue
            part = Image.open(os.path.join(src_p, "%s_%d.png" % (char, i))).convert("RGBA")
            layer = Image.new("RGBA", base.size); layer.paste(part, (x * scale, y * scale)); base = Image.alpha_composite(base, layer)
        base.save(os.path.join(dst, fn))
