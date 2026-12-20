"""Smooth the stepped silhouette edge of Face/ part frames (and the base rim around them). Alpha only + RGB bleed.
2026-11-23 (Enzo: Largo / Grandpa chin): fix_face_parts.py sets every part frame's alpha to the ORIGINAL alpha at 4x
NEAREST, and open_face_holes.py masks the base's opaque hole rim with the same nearest alpha of the default frame. Where a
mouth part contains background (chin against the dialogue background) that gives a hard 4-px staircase.
Fix, for every real part frame (face_ctx assign, non-overlay) whose original alpha has transparent pixels:
- only in a band of BAND px (4x) around the original alpha edge, alpha = the model-upscaled alpha of that frame from the
  face_ctx output (work/pt/face_fix3, face_fix2, then Face_bak_fix = full-run output before fix_face_parts), if it
  agrees with the original shape; else fallback smoothstep(GaussianBlur(nearest alpha, 1.5)) around 0.5.
  Outside the band: 0 where the original is transparent, 255 inside (unchanged).
- RGB under pixels that were transparent before is filled from visible neighbours first (no colour-key fringe).
- base: inside each part hole the rim alpha (open_face_holes) is multiplied by the new default-frame alpha instead of
  the nearest mask, so base rim and part share one smooth edge.
Always computed from BACKUP_DIR (first run copies there) -> idempotent. Run after fix_hole_rims.py.
usage (from upscale/): venv/bin/python scripts/smooth_part_silhouette.py SRC_DIR OUT_DIR [BACKUP_DIR]"""
import sys, os, shutil, numpy as np, cv2
from PIL import Image
src, out = sys.argv[1:3]; bak = sys.argv[3] if len(sys.argv) > 3 else "work/pt/Face_bak_silh"
S, BAND, MAXDIFF = 4, 4.0, 70.0
SOURCES = os.environ.get("FACE_RAW", "work/pt/Face_raw").split(",")   # PoR: untouched face_ctx output (model alpha)
code = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "face_ctx.py")).read()
g = {"np": np, "cv2": cv2, "Image": Image}
exec(code[code.index("def holes_of"):code.index("\nfiles = sorted(")], g)
holes_of, assign, OVERLAY = g["holes_of"], g["assign"], g["OVERLAY"]
os.makedirs(bak, exist_ok=True)

def bleed(rgb, known):   # as up_pt.bleed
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
def from_bak(f):
    p = os.path.join(bak, f)
    if not os.path.exists(p): shutil.copy2(os.path.join(out, f), p)
    return np.array(Image.open(p).convert("RGBA")).astype(np.float32)
def smooth_alpha(f, a1):
    """a1: original alpha (h, w) uint8 -> (new 4x alpha float 0..255, source tag)"""
    near = np.repeat(np.repeat(a1, S, 0), S, 1).astype(np.float32)
    m = (near > 0).astype(np.uint8)
    # distance to the original alpha edge (both sides), band where the new alpha may differ
    d = np.minimum(cv2.distanceTransform(m, cv2.DIST_L2, 3), cv2.distanceTransform(1 - m, cv2.DIST_L2, 3))
    band = d <= BAND
    srcA, tag = None, "blur"
    for sd in SOURCES:
        p = os.path.join(sd, f)
        if not os.path.exists(p): continue
        sa = np.asarray(Image.open(p).convert("RGBA"))[..., 3].astype(np.float32)
        if sa.shape != near.shape: continue
        # sanity: the model alpha must follow the original shape in the band and be soft (not a copy of nearest)
        if np.abs(sa - near)[band].mean() < MAXDIFF and ((sa > 8) & (sa < 247))[band].any():
            srcA, tag = sa, os.path.basename(sd); break
    if srcA is None:
        b = cv2.GaussianBlur(near / 255, (0, 0), 1.5); t = np.clip((b - 0.25) / 0.5, 0, 1)
        srcA = t * t * (3 - 2 * t) * 255
    return np.where(band, srcA, near), tag

files = sorted(f for f in os.listdir(src) if f.endswith(".png"))
by_char = {}
for f in files: by_char.setdefault(f.rsplit("_", 1)[0], []).append(f)
done = {}; n_part = n_base = 0; tags = {}
for char, fs in by_char.items():
    ims = {f: Image.open(os.path.join(src, f)).convert("RGBA") for f in fs}
    for bf, im in ims.items():
        if im.width < 60 and im.height < 60: continue
        if not os.path.exists(os.path.join(out, bf)): continue
        holes = [(h, grp) for h, grp in assign(im, holes_of(im), ims, bf).items() if grp and (id(im), h) not in OVERLAY]
        base = None
        for (x, y, w, h), grp in holes:
            for k, pf in enumerate(grp):
                a1 = np.asarray(ims[pf])[..., 3]
                if a1.shape != (h, w) or (a1 == 255).all() or not os.path.exists(os.path.join(out, pf)): continue
                if pf not in done:
                    p = from_bak(pf)
                    if p.shape[:2] != (h * S, w * S): continue
                    na, tag = smooth_alpha(pf, a1)
                    rgb = bleed(p[..., :3], p[..., 3] > 0)
                    Image.fromarray(np.clip(np.dstack([rgb, na]) + 0.5, 0, 255).astype(np.uint8), "RGBA").save(os.path.join(out, pf))
                    done[pf] = na; n_part += 1; tags[tag] = tags.get(tag, 0) + 1
                if k == 0 and pf in done:   # default frame: base rim inside the hole follows the same smooth edge
                    if base is None: base = from_bak(bf)
                    if base.shape[:2] != (im.height * S, im.width * S): base = False; continue
                    sl = (slice(y * S, (y + h) * S), slice(x * S, (x + w) * S))
                    near = np.repeat(np.repeat(a1, S, 0), S, 1) > 0
                    ra = base[sl + (3,)]
                    # open_face_holes wrote rim where near>0, 0 elsewhere -> rim value * smooth alpha / 255
                    rim = np.where(near, ra, 0)
                    # where near==0 the rim value is unknown (0): take it from the nearest masked neighbour
                    rim = cv2.dilate(rim, np.ones((2 * int(BAND) + 1,) * 2, np.uint8)) * (~near) + rim * near
                    base[sl + (3,)] = rim * done[pf] / 255
        if base is not None and base is not False:
            Image.fromarray(np.clip(base + 0.5, 0, 255).astype(np.uint8), "RGBA").save(os.path.join(out, bf)); n_base += 1
print("parts changed", n_part, "bases changed", n_base, "alpha source", tags, "backup", bak)
