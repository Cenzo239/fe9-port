"""Extract source PNGs for every row of a PoR texkeys.tsv (decomp-mods tools/mods/texkeys.py),
named like the table's png column (what build_pack.py looks for), into OUT_DIR/<top folder>/.
Each distinct key is extracted once (first row wins; build_pack.py maps every key through
whichever row's png exists). Face/ is extracted completely (the portrait pipeline needs every
part of a figure). Fonts are skipped (sharp-font mod, not upscaled).
Resumable: existing PNGs are skipped.
usage: python3 extract_keys.py FORMATS_DIR KEYS.tsv GAME_FILES OUT_DIR [PREFIX ...]"""
import os, sys
fmt_dir, keys, files, out = sys.argv[1:5]; prefixes = tuple(sys.argv[5:])
sys.path.insert(0, fmt_dir)
from tpl import TPL, write_png, _load_any  # noqa: E402
from pack import Pack  # noqa: E402

def top_of(src):
    path, _, entry = src.partition(":")
    if entry:  # pack entry: name the folder after the pack's top folder, or the pack file itself
        t = path.split("/")[0]
        return t if "/" in path else t.replace(".cmp", "_cmp")
    return path.split("/")[0]

cache = {}; seen = set(); n = 0
for line in open(keys):
    src, idx, w, h, fmt, key, png = line.rstrip("\n").split("\t")
    if src == "source" or "Fonts/" in src or (prefixes and not src.startswith(prefixes)):
        continue
    face = src.startswith("Face/")
    if key in seen and not face:
        continue
    seen.add(key)
    dst = os.path.join(out, top_of(src), png)
    if os.path.exists(dst):
        continue
    path, _, entry = src.partition(":")
    if path not in cache:
        cache.clear(); cache[path] = _load_any(os.path.join(files, path))
    raw = cache[path]
    if entry:
        raw = dict(Pack(raw).items())[entry]
    W, H, rgba = TPL(raw).images[int(idx)].decode()
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    write_png(dst, W, H, rgba); n += 1
print(n, "written to", out)
