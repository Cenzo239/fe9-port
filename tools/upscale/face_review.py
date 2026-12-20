"""Side-by-side review of PoR portraits as the game shows them: part frames under the base (the base's holes
let them show through), on a grey background. Rows: original (4x nearest) and HD; columns: frame sets
(mouth/eye/eye). usage: face_review.py SRC_DIR HD_DIR PLAN.json OUT.png CHAR [CHAR ...]"""
import sys, json, os
from PIL import Image, ImageDraw
src, hd, plan, out = sys.argv[1:5]; chars = sys.argv[5:]
P = json.load(open(plan)); S = 4
SETS = [("open", (1, 7, 10)), ("talk", (3, 7, 10)), ("half eyes", (1, 8, 11)), ("closed", (6, 9, 12))]
def comp(d, char, frames, scale):
    base = Image.open(os.path.join(d, f"{char}_0.png")).convert("RGBA")
    if scale > 1 and d == src: base = base.resize((base.width * S, base.height * S), Image.NEAREST)
    can = Image.new("RGBA", base.size, (128, 128, 128, 255))
    for f in frames:
        pf = f"{char}_{f}.png"
        if pf not in P["parts"]: continue
        # hole position in the base: from the plan (context crop offset) is not absolute; find the hole by matching group
        x, y = HOLE[(char, f)]
        im = Image.open(os.path.join(d, pf)).convert("RGBA")
        if d == src: im = im.resize((im.width * S, im.height * S), Image.NEAREST)
        can.alpha_composite(im, (x * S, y * S))
    can.alpha_composite(base); return can
# hole of each part = the base hole of the same size (plan lists holes per base); group order: mouth, eye, eye
HOLE = {}
for char in chars:
    holes = P["base"][f"{char}_0.png"]
    for grp in ((1, 2, 3, 4, 5, 6), (7, 8, 9), (10, 11, 12)):
        sz = Image.open(os.path.join(src, f"{char}_{grp[0]}.png")).size
        cand = [h for h in holes if (h[2], h[3]) == sz and all(h[:2] != list(v) for v in HOLE.values())]
        for f in grp: HOLE[(char, f)] = tuple(cand[0][:2]) if cand else (0, 0)
tiles = []
for char in chars:
    row = []
    for name, fr in SETS:
        row.append((name, comp(src, char, fr, S), comp(hd, char, fr, S)))
    tiles.append(row)
crop = lambda im: im.crop((im.width // 4, im.height // 6, im.width * 3 // 4, im.height * 5 // 6))
w0, h0 = crop(tiles[0][0][1]).size
o = Image.new("RGBA", (w0 * 4 + 30, (h0 * 2 + 40) * len(chars)), (30, 30, 30, 255)); d = ImageDraw.Draw(o)
for r, row in enumerate(tiles):
    for c, (name, a, b) in enumerate(row):
        x = c * (w0 + 10); y = r * (h0 * 2 + 40)
        d.text((x, y), f"{chars[r]} {name}: original / HD", fill=(255, 255, 0, 255))
        o.alpha_composite(crop(a), (x, y + 14)); o.alpha_composite(crop(b), (x, y + 20 + h0))
o.save(out); print(out, o.size)
