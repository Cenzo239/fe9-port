"""PyTorch/spandrel upscaler on MPS: bleed RGB under transparency, upscale RGB and alpha (as grey) with the model.
Intensity images (R = G = B = A, GX I4 / I8) are upscaled once and written with R = G = B = A (no bleed).
usage: up_pt.py MODEL IN_DIR_OR_PNG OUT_DIR [tile]"""
import sys, os, time
import numpy as np, torch
from PIL import Image
from spandrel import ModelLoader
DUTY = float(os.environ.get("GPU_DUTY", "1"))  # e.g. GPU_DUTY=0.5 -> ~50 % GPU load
DUTY_FILE = os.environ.get("GPU_DUTY_FILE") or os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "work", "gpu_duty.txt")
_duty_t = [0.0, DUTY]
def duty():
    """live throttle: work/gpu_duty.txt holds a number (1 = full, 0.5 = half, 0.25 ...; 0 = pause), re-read every 5 s"""
    if time.time() - _duty_t[0] > 5:
        _duty_t[0] = time.time()
        try: _duty_t[1] = float(open(DUTY_FILE).read().strip())
        except (OSError, ValueError): _duty_t[1] = DUTY
    return _duty_t[1]
model_path, src, dst = sys.argv[1:4]; tile = int(sys.argv[4]) if len(sys.argv) > 4 else 256
torch.set_num_threads(int(os.environ.get("UP_THREADS", "2")))
dev = torch.device(os.environ.get("UP_DEVICE", "mps"))  # UP_DEVICE=cpu: no GPU (slow)
m = ModelLoader().load_from_file(model_path).eval().to(dev); S = m.scale

def bleed(rgb, a):
    known = a > 0
    if known.all() or not known.any(): return rgb
    rgb = rgb.astype(np.float32).copy()
    for _ in range(64):
        if known.all(): break
        acc = np.zeros_like(rgb); n = np.zeros(known.shape, np.float32)
        for dy, dx in ((0,1),(0,-1),(1,0),(-1,0)):
            k = np.roll(known, (dy, dx), (0, 1)); v = np.roll(rgb, (dy, dx), (0, 1))
            acc += v * k[..., None]; n += k
        new = (~known) & (n > 0)
        rgb[new] = acc[new] / n[new][:, None]; known = known | new
    return rgb

@torch.inference_mode()
def run(img):  # HxWx3 float 0..1
    h, w, _ = img.shape; out = np.zeros((h*S, w*S, 3), np.float32); pad = 16
    for y in range(0, h, tile):
        for x in range(0, w, tile):
            y0, x0 = max(y-pad, 0), max(x-pad, 0); y1, x1 = min(y+tile+pad, h), min(x+tile+pad, w)
            t = torch.from_numpy(np.ascontiguousarray(img[y0:y1, x0:x1].transpose(2, 0, 1)))[None].to(dev)
            t_start = time.time(); r = m(t)[0].clamp(0, 1).cpu().numpy().transpose(1, 2, 0)  # .cpu() waits for the GPU
            d = duty()
            while d <= 0: time.sleep(5); d = duty()          # paused
            if d < 1: time.sleep((time.time() - t_start) * (1 / d - 1))  # GPU busy only d of the time
            ty, tx = (y-y0)*S, (x-x0)*S; th, tw = (min(y+tile, h)-y)*S, (min(x+tile, w)-x)*S
            out[y*S:y*S+th, x*S:x*S+tw] = r[ty:ty+th, tx:tx+tw]
    return out

files = [src] if src.endswith(".png") else [os.path.join(src, f) for f in sorted(os.listdir(src)) if f.endswith(".png")]
os.makedirs(dst, exist_ok=True); t0 = time.time()
for p in files:
    if os.path.exists(os.path.join(dst, os.path.basename(p))): continue  # resumable
    im = np.asarray(Image.open(p).convert("RGBA")).astype(np.float32)
    rgb, a = im[..., :3], im[..., 3]
    if (rgb == a[..., None]).all():
        # intensity texture (GX I4 / I8: the GPU reads I in R, G, B and A). Terrain blend masks use
        # the colour channel as the blend factor, so it must stay equal to alpha: no bleed, one run.
        oa = run(np.repeat(a[..., None] / 255, 3, 2)).mean(2)
        res = np.dstack([oa, oa, oa, oa]); Image.fromarray((res * 255 + 0.5).astype(np.uint8), "RGBA").save(os.path.join(dst, os.path.basename(p)))
        continue
    rgb = bleed(rgb, a) / 255
    o = run(rgb)
    if (a < 255).any():
        oa = run(np.repeat(a[..., None] / 255, 3, 2)).mean(2)
    else:
        oa = np.ones(o.shape[:2], np.float32)
    res = np.dstack([o, oa]); Image.fromarray((res * 255 + 0.5).astype(np.uint8), "RGBA").save(os.path.join(dst, os.path.basename(p)))
print(len(files), "files", round(time.time() - t0, 1), "s")
