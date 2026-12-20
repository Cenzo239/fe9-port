#!/usr/bin/env python3
"""Texture replacement keys for every TPL image on the Path of Radiance disc (GFEE01).

Ported from the FE10 port (RD decomp, fe10-port/tools/mods/texkeys.py). The port replaces
textures through Aurora's texture replacement (Aurora lib/gfx/texture_replacement.cpp). Aurora looks a texture up by a key built from the
GX texture object when the game binds it:

    tex1_{w}x{h}_{texhash:016x}_{fmt}.png               (direct formats)
    tex1_{w}x{h}_{texhash:016x}_{tluthash:016x}_{fmt}.png  (CI4/CI8/CI14X2)

texhash  = XXH64(seed 0) over the base level's GX-encoded bytes (block-padded size)
tluthash = XXH64(seed 0) over the palette entries the base level actually uses
           (entries min..max index, 2 bytes each, big-endian as on disc)

This is the same naming scheme Dolphin uses for its texture packs.

Because the game hands GX the texture bytes exactly as they sit in the TPL file, the
key can be computed offline. This script writes a table

    source<TAB>index<TAB>w<TAB>h<TAB>fmt<TAB>key

source = path below files/ (packs as "path:entry"); the same naming as upscale/
(path with "/" and ":" -> "_", extension dropped, "_<index>.png") is in column 7.
Files that differ only in their extension (e.g. window/butai.cmp and window/butai.tpl) would get
the same png name and overwrite each other's upscale; for those the extension is kept
("window_butai.cmp_4.png"). PoR names collisions this way from the start.

PoR specifics:
- TPLs are found by content (magic 00 20 AF 30), raw or LZ10, loose or inside "pack"
  archives (.cmp/.pak). files/s/ holds TPLs without extension.
- Fonts are GameCube "gcf" files (Fonts/*.gcf raw, Fonts/system.cms LZ10, and copies inside
  system.cmp): header u16 sheet bytes at 0x16, u32 sheet count at 0x18, u32 width at 0x1C,
  u16 height at 0x20, u32 sheet offset at 0x24, sheets GX I4 (the FE10 layout). Packed
  copies are listed as "system.cmp:Fonts/talk.gcf".

Usage: texkeys.py [--files DIR] OUT.tsv [prefix ...]
XXH64: a tiny C helper (prebuilt in a package, else built from Aurora's vendored xxhash.h),
or the pure-Python xxh64_py when neither is available.
"""
import ctypes
import os
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "tools", "formats"))
from tpl import TPL, FORMATS, image_size, _iter_tpls  # noqa: E402
from lz10 import load  # noqa: E402

CI = {0x8: "CI4", 0x9: "CI8", 0xA: "CI14X2"}


_M64 = (1 << 64) - 1
_P1, _P2, _P3, _P4, _P5 = (0x9E3779B185EBCA87, 0xC2B2AE3D27D4EB4F, 0x165667B19E3779F9,
                           0x85EBCA77C2B2AE63, 0x27D4EB2F165667C5)


def _rotl(x, r):
    return ((x << r) | (x >> (64 - r))) & _M64


def _round(acc, v):
    return (_rotl((acc + v * _P2) & _M64, 31) * _P1) & _M64


def xxh64_py(b, seed=0):
    """XXH64 in Python (no compiler or library needed; slower than the C helper)"""
    b = bytes(b)
    n, i = len(b), 0
    if n >= 32:
        v1, v2, v3, v4 = (seed + _P1 + _P2) & _M64, (seed + _P2) & _M64, seed, (seed - _P1) & _M64
        lim = n - 32
        while i <= lim:
            a, c, d, e = struct.unpack_from("<4Q", b, i)
            v1, v2, v3, v4 = _round(v1, a), _round(v2, c), _round(v3, d), _round(v4, e)
            i += 32
        h = (_rotl(v1, 1) + _rotl(v2, 7) + _rotl(v3, 12) + _rotl(v4, 18)) & _M64
        for v in (v1, v2, v3, v4):
            h = ((h ^ _round(0, v)) * _P1 + _P4) & _M64
    else:
        h = (seed + _P5) & _M64
    h = (h + n) & _M64
    while i + 8 <= n:
        k = _round(0, struct.unpack_from("<Q", b, i)[0])
        h = (_rotl(h ^ k, 27) * _P1 + _P4) & _M64
        i += 8
    if i + 4 <= n:
        h = (_rotl(h ^ (struct.unpack_from("<I", b, i)[0] * _P1 & _M64), 23) * _P2 + _P3) & _M64
        i += 4
    while i < n:
        h = (_rotl(h ^ (b[i] * _P5 & _M64), 11) * _P1) & _M64
        i += 1
    h ^= h >> 33
    h = h * _P2 & _M64
    h ^= h >> 29
    h = h * _P3 & _M64
    return h ^ (h >> 32)


def _xxh_lib():
    """the C helper: prebuilt next to this file in a package (the app's mod builder), else built
    from Aurora's vendored xxhash.h; None: use xxh64_py"""
    name = "xxh64.dll" if sys.platform == "win32" else "libxxh64.dylib" if sys.platform == "darwin" else "libxxh64.so"
    out = os.path.join(HERE, name)
    if not os.path.exists(out):
        out = os.path.join(ROOT, "build", "mods", name)
    if not os.path.exists(out):
        cands = [os.environ.get("XXHASH_DIR", ""),
                 os.path.join(ROOT, "build", "port-aurora", "_deps", "xxhash-src"),
                 os.path.join(ROOT, "..", "decomp-port", "build", "port-aurora", "_deps", "xxhash-src"),
                 os.path.join(ROOT, "..", "..", "RD decomp", "fe10-port", "build", "port-gfx", "_deps",
                              "xxhash-src")]
        inc = next((c for c in cands if os.path.exists(os.path.join(c, "xxhash.h"))), None)
        if inc is None:
            return None
        if sys.platform == "darwin" and subprocess.run(["/usr/bin/xcode-select", "-p"], capture_output=True).returncode:
            return None     # no developer tools: `cc` would open an install dialog
        os.makedirs(os.path.dirname(out), exist_ok=True)
        src = os.path.join(os.path.dirname(out), "xxh64.c")
        with open(src, "w") as f:
            f.write('#define XXH_INLINE_ALL\n#include "xxhash.h"\n'
                    "unsigned long long fe9_xxh64(const void* p, size_t n) { return XXH64(p, n, 0); }\n")
        try:
            subprocess.check_call(["cc", "-O2", "-shared", "-I", inc, "-o", out, src])
        except (OSError, subprocess.CalledProcessError):
            return None
    lib = ctypes.CDLL(out)
    lib.fe9_xxh64.restype = ctypes.c_ulonglong
    lib.fe9_xxh64.argtypes = [ctypes.c_char_p, ctypes.c_size_t]
    return lib


_lib = None


def xxh64(b):
    global _lib
    if _lib is None:
        _lib = _xxh_lib() or False
    if not _lib:
        return xxh64_py(b)
    return _lib.fe9_xxh64(bytes(b), len(b))


def tlut_range(fmt, data):
    if fmt == 0x8:
        idx = set()
        for b in set(data):
            idx.add(b & 15)
            idx.add(b >> 4)
    elif fmt == 0x9:
        idx = set(data)
    else:
        idx = {struct.unpack_from(">H", data, i)[0] & 0x3FFF for i in range(0, len(data) - 1, 2)}
    return min(idx), max(idx)


def image_key(raw, img, poff_count):
    fmt, w, h = img.format, img.width, img.height
    size = image_size(fmt, w, h)
    data = raw[img.data_off:img.data_off + size]
    th = xxh64(data)
    if fmt in CI:
        cnt, pdata = poff_count
        lo, hi = tlut_range(fmt, data)
        if hi >= cnt:
            hi = cnt - 1
        lh = xxh64(raw[pdata + 2 * lo:pdata + 2 * (hi + 1)])
        return "tex1_%dx%d_%016x_%016x_%d" % (w, h, th, lh, fmt)
    return "tex1_%dx%d_%016x_%d" % (w, h, th, fmt)


def keys_for(raw):
    t = TPL(raw)
    count, table = struct.unpack_from(">II", raw, 4)
    for i, img in enumerate(t.images):
        _, poff = struct.unpack_from(">II", raw, table + 8 * i)
        pc = None
        if poff:
            cnt, _u, _p, _f, pdata = struct.unpack_from(">HBBII", raw, poff)
            pc = (cnt, pdata)
        yield i, img, image_key(raw, img, pc)


def png_stem(rel):
    """upscale/ name of a source without the image index: "/" and ":" -> "_", extension dropped"""
    return rel.replace("/", "_").replace(":", "_").rsplit(".", 1)[0]


def png_stems(rels):
    """png name stem per source (images are <stem>_<index>.png): the extension is dropped,
    except for sources that would share a stem (window/butai.cms, window/butai.tpl), which
    keep it ("window_butai.cms"). rels: every source on the disc, so that a prefix filter
    does not change the names."""
    by = {}
    for rel in rels:
        by.setdefault(png_stem(rel), []).append(rel)
    return {rel: (png_stem(rel) if len(v) == 1 else rel.replace("/", "_").replace(":", "_"))
            for v in by.values() for rel in v}


def _is_font(raw):
    if len(raw) < 0x30 or raw[:4] != b"\0\0\0 ":
        return False
    sb = struct.unpack_from(">H", raw, 0x16)[0]
    cnt, w = struct.unpack_from(">II", raw, 0x18)
    h = struct.unpack_from(">H", raw, 0x20)[0]
    to = struct.unpack_from(">I", raw, 0x24)[0]
    return 0 < cnt < 64 and sb == w * h // 2 and to + cnt * sb <= len(raw)


def _iter_fonts(files):
    """(rel, raw) for every font: Fonts/* (raw .gcf, LZ10 .cms) and fonts inside packs"""
    from pack import Pack
    from lz10 import decompress, is_lz10
    for dp, dns, fns in os.walk(files):
        dns.sort()
        for fn in sorted(fns):
            p = os.path.join(dp, fn)
            rel = os.path.relpath(p, files).replace(os.sep, "/")
            if not (rel.startswith("Fonts/") or fn.endswith(".cmp")):
                continue
            with open(p, "rb") as fh:
                raw = fh.read()
            if is_lz10(raw):
                try:
                    raw = decompress(raw)
                except Exception:  # noqa: BLE001
                    continue
            if _is_font(raw):
                yield rel, raw
            elif raw[:4] == b"pack":
                pk = Pack(raw)
                for nm, off, size in pk.entries:
                    d = raw[off:off + size]
                    if _is_font(d):
                        yield rel + ":" + nm, d


def main(argv):
    files = os.path.join(ROOT, "..", "extracted", "files")
    if argv[:1] == ["--files"]:
        files, argv = argv[1], argv[2:]
    out, prefixes = argv[0], argv[1:]
    files = os.path.realpath(files)
    n = 0
    tpls = []
    rels = []
    for label, raw in _iter_tpls(files):
        rel = os.path.relpath(label, files).replace(os.sep, "/")
        rels.append(rel)
        if prefixes and not rel.startswith(tuple(prefixes)):
            continue
        tpls.append((rel, raw))
    stems = png_stems(rels)
    with open(out, "w") as f:
        f.write("source\tindex\tw\th\tfmt\tkey\tpng\n")
        for rel, raw in tpls:
            stem = stems[rel]
            try:
                for i, img, key in keys_for(raw):
                    png = stem + "_%d.png" % i
                    f.write("%s\t%d\t%d\t%d\t%s\t%s\t%s\n" % (rel, i, img.width, img.height,
                                                          FORMATS[img.format][0], key, png))
                    n += 1
            except Exception as e:  # noqa: BLE001
                print("skip", rel, e, file=sys.stderr)
        # bitmap font sheets (GX I4): bound straight from the file, so they are replaceable
        # too (sharp fonts). png column: <stem>_sheet<i>.png
        for rel, raw in _iter_fonts(files):
            if prefixes and not rel.startswith(tuple(prefixes)):
                continue
            sb = struct.unpack_from(">H", raw, 0x16)[0]
            cnt, w = struct.unpack_from(">II", raw, 0x18)
            h = struct.unpack_from(">H", raw, 0x20)[0]
            to = struct.unpack_from(">I", raw, 0x24)[0]
            stem = rel.replace("/", "_").replace(":", "_")
            for i in range(cnt):
                key = "tex1_%dx%d_%016x_0" % (w, h, xxh64(raw[to + i * sb:to + (i + 1) * sb]))
                png = "%s_sheet%d.png" % (stem, i)
                f.write("%s\t%d\t%d\t%d\tI4\t%s\t%s\n" % (rel, i, w, h, key, png))
                n += 1
    print("%d images -> %s" % (n, out))


if __name__ == "__main__":
    main(sys.argv[1:])
