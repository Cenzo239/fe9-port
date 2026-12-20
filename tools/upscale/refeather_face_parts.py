"""Remove the visible box around non-default face part frames (closed / half-closed eyes, other mouth frames).
2026-11-18 (Enzo OK): after open_face_holes.py the base holes are transparent again, but a closed eye still showed a
light box with a sliver of the open eye at its edge: fix_face_parts.py had feathered every frame's outer band into the
DEFAULT frame (open eye / open mouth), and the HD frames carry a tone offset plus ghost outlines from the in-context
upscale. Fix per non-default frame (default = first frame of the group; overlay parts untouched): where the original frame
equals the default frame -> HD default frame (matches the base); elsewhere colour from the original frame (bicubic 4x)
plus the default frame's HD tone offset, and HD detail only along real edges of the original frame.
Alpha is unchanged. Always computed from the backup copy (BACKUP_DIR), so re-running gives the same result.
usage (from upscale/): venv/bin/python scripts/refeather_face_parts.py SRC_DIR OUT_DIR [BACKUP_DIR]"""
import sys, os, shutil, numpy as np, cv2
from PIL import Image
src, out = sys.argv[1:3]; bak = sys.argv[3] if len(sys.argv) > 3 else out + "_bak_parts"
S, THR, GT = 4, 14.0, 30.0             # 4x; original-frame difference threshold; edge strength for HD detail
code = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "face_ctx.py")).read()
g = {"np": np, "cv2": cv2, "Image": Image}
exec(code[code.index("def holes_of"):code.index("\nfiles = sorted(")], g)
holes_of, assign, OVERLAY = g["holes_of"], g["assign"], g["OVERLAY"]
os.makedirs(bak, exist_ok=True)
files = sorted(f for f in os.listdir(src) if f.endswith(".png"))
by_char = {}
for f in files: by_char.setdefault(f.rsplit("_", 1)[0], []).append(f)
todo = {}
for char, fs in by_char.items():
    ims = {f: Image.open(os.path.join(src, f)).convert("RGBA") for f in fs}
    for bf, im in ims.items():
        if im.width < 60 and im.height < 60: continue
        for h, grp in assign(im, holes_of(im), ims, bf).items():
            if grp and (id(im), h) not in OVERLAY:
                for pf in grp[1:]: todo[pf] = grp[0]
B = lambda x, s: cv2.GaussianBlur(x, (0, 0), s)
def bleed(rgb, a):   # same as up_pt.bleed: fill RGB under alpha 0 from opaque neighbours
    known = a > 0
    if known.all() or not known.any(): return rgb
    rgb = rgb.copy()
    for _ in range(64):
        if known.all(): break
        acc = np.zeros_like(rgb); n = np.zeros(known.shape, np.float32)
        for dy, dx in ((0,1),(0,-1),(1,0),(-1,0)):
            k = np.roll(known, (dy, dx), (0, 1)); v = np.roll(rgb, (dy, dx), (0, 1))
            acc += v * k[..., None]; n += k
        new = (~known) & (n > 0)
        rgb[new] = acc[new] / n[new][:, None]; known = known | new
    return rgb
def up(p):
    # 2026-11-23: bleed first, else the colour key (green) under transparent pixels is blurred into the visible
    # edge where a part borders the background (Largo / Grandpa chin)
    a = np.asarray(Image.open(p).convert("RGBA")).astype(np.float32)
    rgb = bleed(a[..., :3], a[..., 3])
    return cv2.resize(rgb, (a.shape[1] * S, a.shape[0] * S), interpolation=cv2.INTER_CUBIC)
n = 0
for pf, df in sorted(todo.items()):
    hdp, bkp = os.path.join(out, pf), os.path.join(bak, pf)
    if not os.path.exists(hdp): continue
    if not os.path.exists(bkp): shutil.copy2(hdp, bkp)
    hK4 = np.asarray(Image.open(bkp).convert("RGBA")).astype(np.float32); hK = hK4[..., :3]
    dsrc = os.path.join(bak, df) if os.path.exists(os.path.join(bak, df)) else os.path.join(out, df)
    hD = np.asarray(Image.open(dsrc).convert("RGBA")).astype(np.float32)[..., :3]
    sK, sD = up(os.path.join(src, pf)), up(os.path.join(src, df))
    if not (hK.shape == hD.shape == sK.shape == sD.shape): continue
    # where the original frames agree with the default frame, take the HD default frame (it matches the base)
    sim = (np.abs(sK - sD).mean(-1) < THR).astype(np.float32); sim = cv2.erode(sim, np.ones((5, 5), np.uint8))
    # elsewhere: colour from the original frame + the HD-vs-original tone offset of the default frame,
    # HD detail only along real edges of the original frame (drops ghost outlines of the open eye)
    lf = B(sK, 2) + B(hD - sD, 8)
    L = B(sK, 1.5).mean(-1); g = np.hypot(cv2.Sobel(L, cv2.CV_32F, 1, 0), cv2.Sobel(L, cv2.CV_32F, 0, 1))
    g = B(cv2.dilate(np.clip(g / GT - 0.5, 0, 1), np.ones((5, 5), np.uint8)), 1.5)[..., None]
    k2 = lf + g * (hK - B(hK, 2))
    m = B(sim, 2)[..., None]
    res = m * hD + (1 - m) * k2
    Image.fromarray(np.dstack([np.clip(res, 0, 255), hK4[..., 3]]).astype(np.uint8), "RGBA").save(hdp); n += 1
print("parts changed", n, "backup", bak)
