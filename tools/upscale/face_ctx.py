"""(PoR copy of RD decomp/upscale/scripts/face_ctx.py; PoR part layout added in groups_of.)
Seam-free upscaling of Face/ portraits with eye/mouth parts.
The base image has transparent holes; each part frame has exactly a hole's size. Upscaling parts on their own gives
visible rectangle edges, so instead:
  base  : fill holes with the first frame of each part group, upscale whole, re-punch the holes (alpha 0) at 4x
  parts : paste the frame into the base, upscale a context crop (hole + M px), cut the hole rect back out
usage (from upscale/): venv/bin/python scripts/face_ctx.py MODEL SRC_DIR OUT_DIR
SRC_DIR holds <CHAR>_<idx>.png for all images of a character (base = any image with interior holes).
OUT_DIR gets the upscaled images under the same names (non-face images are upscaled normally)."""
import sys, os, json, subprocess, shutil, numpy as np, cv2
from PIL import Image
model, src, out = sys.argv[1:4]; M, S = 12, 4
tmp = out + "_tmp"  # prep is redone each start (cheap, deterministic); tmp/*_up survives so an interrupted run resumes
for d in ("base", "ctx", "plain"): shutil.rmtree(os.path.join(tmp, d), ignore_errors=True); os.makedirs(os.path.join(tmp, d))
os.makedirs(out, exist_ok=True)

def holes_of(im):
    a = np.asarray(im)[..., 3]; H, W = a.shape
    n, _, st, _ = cv2.connectedComponentsWithStats((a == 0).astype(np.uint8), connectivity=4)
    return [tuple(int(v) for v in s[:4]) for s in st[1:] if s[4] >= 20 and s[0] > 0 and s[1] > 0 and s[0] + s[2] < W and s[1] + s[3] < H]

def groups_of(ims, bf):
    """part groups = runs of consecutive indices with the same size (e.g. 2-7 mouth, 8-10 and 11-13 eyes)"""
    idx = lambda f: int(f.rsplit("_", 1)[1][:-4])
    fs = sorted((f for f in ims if f != bf), key=idx); out = []
    have = {idx(f): f for f in fs}
    # standard layout (sizes may coincide). PoR (FE9): base 0, 1-6 mouth, 7-9 and 10-12 eyes, 13 = 64x64 mini
    # portrait (not a part). FE10: bases 0/1, 2-7 mouth, 8-10 and 11-13 eyes.
    if idx(bf) == 0 and all(i in have for i in range(1, 13)) and ims[have[1]].size[0] < 60:
        out = [[have[i] for i in range(a, z + 1)] for a, z in ((1, 6), (7, 9), (10, 12))]
        fs = [f for f in fs if not 1 <= idx(f) <= 12]
    elif all(i in have for i in range(2, 14)):
        out = [[have[i] for i in range(a, z + 1)] for a, z in ((2, 7), (8, 10), (11, 13))]
        fs = [f for f in fs if not 2 <= idx(f) <= 13]
    for f in fs:
        if out and ims[out[-1][-1]].size == ims[f].size and idx(f) == idx(out[-1][-1]) + 1: out[-1].append(f)
        else: out.append([f])
    return out

def edge_cost(base, h, part):
    """how badly the part's border pixels continue the base pixels just outside the hole"""
    b = np.asarray(base).astype(float); p = np.asarray(part).astype(float); x, y, w, hh = h; c = []
    for bb, pp in ((b[y - 1, x:x + w], p[0]), (b[y + hh, x:x + w], p[-1]), (b[y:y + hh, x - 1], p[:, 0]), (b[y:y + hh, x + w], p[:, -1])):
        m = (bb[:, 3] > 0) & (pp[:, 3] > 0)
        if m.any(): c.append(np.abs(bb[m, :3] - pp[m, :3]).mean())
    return np.mean(c) if c else 999

OVERLAY = set()   # (id(base image), hole) of parts drawn over the opaque face, not into a hole

def assign(base, hs, ims, bf):
    """match part groups to holes by size; when several groups share a hole size (mouth and eye both 12x12),
    pick the assignment whose first frames continue the surrounding pixels best"""
    import itertools
    gs = groups_of(ims, bf); res = {h: [] for h in hs}
    for size in set((h[2], h[3]) for h in hs):
        H = [h for h in hs if (h[2], h[3]) == size]; G = [g for g in gs if ims[g[0]].size == size]
        if not G: continue
        best = None
        for perm in itertools.permutations(range(len(G)), min(len(H), len(G))):
            cost = sum(edge_cost(base, H[i], ims[G[j][0]]) for i, j in enumerate(perm))
            if best is None or cost < best[0]: best = (cost, perm)
        for i, j in enumerate(best[1]): res[H[i]] = G[j]
    # groups still without a hole: their hole is connected to other transparency (e.g. a gap in the hair), so the
    # component's bounding box was not the part's size. Find a fully transparent rect of the part's size that the
    # opaque face fits around most snugly (2026-11-16: Micaiah_B left eye, ~190 characters).
    used = {id(v) for v in res.values() if v}
    a = np.asarray(base)[..., 3] == 0; H_, W_ = a.shape
    for gr in gs:
        if id(gr) in used or len(gr) < 2: continue
        w, h = ims[gr[0]].size
        if w >= 60 and h >= 60: continue   # icons / other images, not parts
        if h > H_ - 2 or w > W_ - 2: continue
        K = (np.asarray(ims[gr[0]])[..., 3] > 0).astype(np.float32)          # where the part has pixels
        fit = cv2.matchTemplate(a.astype(np.float32), K, cv2.TM_CCORR)        # transparent base pixels under them
        ys, xs = np.where(fit[1:H_ - h, 1:W_ - w] >= K.sum() - 0.5); ys += 1; xs += 1
        if not len(ys): continue
        best = None
        taken = [r for r, v in res.items() if v]
        for y, x in zip(ys, xs):
            # 2026-11-23: skip only rects that really intersect an assigned hole (the old test rejected anything within
            # the part's size of one, e.g. Face_SCOUNDREL's 33x30 mouth hole 9 px below its eye hole -> mouth unassigned)
            if any(x < hx + hw and hx < x + w and y < hy + hh and hy < y + h for hx, hy, hw, hh in taken): continue
            ring = np.concatenate([a[y - 1, x:x + w], a[y + h, x:x + w], a[y:y + h, x - 1], a[y:y + h, x + w]])
            opaque = 1 - ring.mean()
            if best is None or opaque > best[0]: best = (opaque, int(x), int(y))
        if best and best[0] >= 0.5:
            res[(best[1], best[2], w, h)] = gr
    # groups that still have no hole are overlays drawn over the opaque face (beard mouths, single eyes):
    # place them where their pixels match the face best; marked in OVERLAY so the base is not changed there
    used = {id(v) for v in res.values() if v}
    rgb = np.asarray(base)[..., :3].astype(np.float32)
    for gr in gs:
        if id(gr) in used or len(gr) < 2: continue
        p = np.asarray(ims[gr[0]]).astype(np.float32); h, w = p.shape[:2]
        if (w >= 60 and h >= 60) or h >= rgb.shape[0] or w >= rgb.shape[1]: continue
        m = np.repeat((p[..., 3:] > 0).astype(np.float32), 3, 2)
        r = cv2.matchTemplate(rgb, p[..., :3], cv2.TM_SQDIFF, mask=m); r[~np.isfinite(r)] = 1e18
        mn, _, (x, y), _ = cv2.minMaxLoc(r)
        if np.sqrt(mn / max(m.sum(), 1)) < 40:
            res[(int(x), int(y), w, h)] = gr; OVERLAY.add((id(base), (int(x), int(y), w, h)))
    return res

files = sorted(f for f in os.listdir(src) if f.endswith(".png"))
by_char = {}
for f in files: by_char.setdefault(f.rsplit("_", 1)[0], []).append(f)
plan = {"base": {}, "parts": {}}; used = set()
for char, fs in by_char.items():
    ims = {f: Image.open(os.path.join(src, f)).convert("RGBA") for f in fs}
    for bf, base in ims.items():
        hs = holes_of(base)
        if base.width < 60 and base.height < 60: continue
        frames = assign(base, hs, ims, bf)  # hole -> frame files of the part group that belongs there (first = default)
        if not any(frames.values()): continue
        filled = base.copy()
        for h, fl in frames.items():
            if fl and (id(base), h) not in OVERLAY: filled.paste(ims[fl[0]], (h[0], h[1]))
        hs = list(frames.keys())   # includes holes found by part size (assign)
        filled.save(os.path.join(tmp, "base", bf)); plan["base"][bf] = hs; used.add(bf)
        for h, fl in frames.items():
            for pf in fl:
                if pf in used: continue
                comp = filled.copy()
                if (id(base), h) in OVERLAY: comp.alpha_composite(ims[pf], (h[0], h[1]))
                else: comp.paste(ims[pf], (h[0], h[1]))
                box = (max(h[0] - M, 0), max(h[1] - M, 0), min(h[0] + h[2] + M, base.width), min(h[1] + h[3] + M, base.height))
                comp.crop(box).save(os.path.join(tmp, "ctx", pf)); plan["parts"][pf] = [h[0] - box[0], h[1] - box[1], h[2], h[3]]; used.add(pf)
for f in files:
    if f not in used: shutil.copy2(os.path.join(src, f), os.path.join(tmp, "plain", f))
up = os.path.join(os.path.dirname(__file__), "up_pt.py")
for d in ("base", "ctx", "plain"):
    if os.listdir(os.path.join(tmp, d)):
        subprocess.run([sys.executable, up, model, os.path.join(tmp, d), os.path.join(tmp, d + "_up")], check=True)
for bf, hs in plan["base"].items():
    im = Image.open(os.path.join(tmp, "base_up", bf)); a = np.array(im)
    # holes are NOT punched again: the default frame stays opaque in the base (the game draws the part on top;
    # punched holes gave a filtered see-through rim), gaps without a part keep the model's alpha (2026-11-16)
    Image.fromarray(a).save(os.path.join(out, bf))
for pf, (x, y, w, h) in plan["parts"].items():
    Image.open(os.path.join(tmp, "ctx_up", pf)).crop((x * S, y * S, (x + w) * S, (y + h) * S)).save(os.path.join(out, pf))
for f in os.listdir(os.path.join(tmp, "plain")): shutil.copy2(os.path.join(tmp, "plain_up", f), os.path.join(out, f))
json.dump(plan, open(os.path.join(out, "_face_plan.json"), "w"), indent=1)
shutil.rmtree(tmp); print("bases", len(plan["base"]), "parts", len(plan["parts"]), "plain", len(files) - len(used))
