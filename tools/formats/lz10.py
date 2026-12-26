"""Nintendo LZ10 ("LZ77 type 0x10") decompressor used by FE9 *.cms / *.cmp files
(copied from the FE10 port; a C fast path, lz10_fast.c, is built into build/mods on first use).

Header: u8 0x10, u24 little-endian decompressed size. Then groups of one flag
byte (MSB first) followed by 8 tokens: bit 0 -> literal byte, bit 1 -> 2-byte
back-reference: length = (b0 >> 4) + 3, distance = ((b0 & 0xF) << 8 | b1) + 1.
If the u24 size is 0, a u32 LE size follows (not seen in FE10, supported anyway).
"""
import ctypes
import os
import subprocess
import sys

_fast = None


def _fast_lib():
    global _fast
    if _fast is None:
        here = os.path.dirname(os.path.abspath(__file__))
        name = "lz10.dll" if sys.platform == "win32" else "liblz10.dylib" if sys.platform == "darwin" else "liblz10.so"
        # a package (the app's mod builder) ships the library prebuilt next to this file and
        # never compiles: on a Mac without the developer tools `cc` opens an install dialog
        packaged = os.path.join(here, name)
        out = packaged if os.path.exists(packaged) else os.path.join(here, "..", "..", "build", "mods", name)
        try:
            src = os.path.join(here, "lz10_fast.c")
            if out != packaged and (not os.path.exists(out) or os.path.getmtime(out) < max(
                    os.path.getmtime(os.path.join(here, n)) for n in ("lz10_fast.c", "mathfast.c"))):
                if sys.platform == "darwin" and subprocess.run(["/usr/bin/xcode-select", "-p"], capture_output=True).returncode:
                    raise OSError("no developer tools")
                os.makedirs(os.path.dirname(out), exist_ok=True)
                subprocess.check_call([os.environ.get("CC", "clang" if sys.platform == "win32" else "cc"), "-O2", "-shared", "-o", out,
                                       os.path.join(here, "lz10_fast.c")])
            lib = ctypes.CDLL(out)
            lib.lz10.restype = ctypes.c_long
            lib.lz10.argtypes = [ctypes.c_char_p, ctypes.c_size_t, ctypes.c_char_p, ctypes.c_size_t]
            lib.lz10c.restype = ctypes.c_long
            lib.lz10c.argtypes = [ctypes.c_char_p, ctypes.c_size_t, ctypes.c_char_p]
            if hasattr(lib, "fe9_blur"):   # font_trace.py
                lib.fe9_blur.restype = None
                lib.fe9_blur.argtypes = [ctypes.c_void_p, ctypes.c_long, ctypes.c_long, ctypes.c_void_p,
                                         ctypes.c_long] + [ctypes.c_void_p] * 3
            if hasattr(lib, "fe9_solve"):
                ptr, num, flt = ctypes.c_void_p, ctypes.c_long, ctypes.c_float
                lib.fe9_level.restype = flt
                lib.fe9_level.argtypes = [ptr, num, flt, flt]
                lib.fe9_solve.restype = None
                lib.fe9_solve.argtypes = [ptr] * 3 + [num] * 4 + [flt] * 3 + [ptr, num, ptr, num, ptr]
            _fast = lib
        except Exception:  # noqa: BLE001
            _fast = False
    return _fast


def decompress(data: bytes) -> bytes:
    lib = _fast_lib()
    if lib and data and data[0] == 0x10 and len(data) >= 4:
        size = data[1] | data[2] << 8 | data[3] << 16
        if size == 0 and len(data) >= 8:
            size = int.from_bytes(data[4:8], "little")
        buf = ctypes.create_string_buffer(size)
        n = lib.lz10(bytes(data), len(data), buf, size)
        if n == size:
            return buf.raw
        raise ValueError("bad LZ10 data")
    return _decompress_py(data)


def compress(data: bytes) -> bytes:
    """LZ10 stream (greedy matches, C helper; < 16 MiB). The game's loaders allocate by the
    packed size, so replacement files must be packed about as tightly as the originals."""
    lib = _fast_lib()
    if not lib:
        raise RuntimeError("LZ10 compression needs the C helper (cc)")
    data = bytes(data)
    assert len(data) < 1 << 24
    buf = ctypes.create_string_buffer(len(data) + len(data) // 8 + 16)
    n = lib.lz10c(data, len(data), buf)
    out = buf.raw[:n]
    assert decompress(out) == data
    return out


def _decompress_py(data: bytes) -> bytes:
    if not data or data[0] != 0x10:
        raise ValueError("not LZ10 data (first byte %r)" % (data[:1],))
    size = data[1] | data[2] << 8 | data[3] << 16
    pos = 4
    if size == 0:
        size = int.from_bytes(data[4:8], "little")
        pos = 8
    out = bytearray()
    while len(out) < size:
        flags = data[pos]
        pos += 1
        for bit in range(8):
            if len(out) >= size:
                break
            if flags & (0x80 >> bit):
                b0, b1 = data[pos], data[pos + 1]
                pos += 2
                length = (b0 >> 4) + 3
                dist = ((b0 & 0xF) << 8 | b1) + 1
                start = len(out) - dist
                if start < 0:
                    raise ValueError("back-reference before start of output")
                for i in range(length):
                    out.append(out[start + i])
            else:
                out.append(data[pos])
                pos += 1
    return bytes(out[:size])


def is_lz10(data: bytes) -> bool:
    return len(data) >= 4 and data[0] == 0x10


def load(path: str) -> bytes:
    """Read a file, transparently decompressing LZ10 (.cms/.cmp)."""
    with open(path, "rb") as f:
        data = f.read()
    if path.endswith((".cms", ".cmp")) and is_lz10(data):
        return decompress(data)
    return data


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("usage: lz10.py IN.cms OUT")
    with open(sys.argv[1], "rb") as f:
        out = decompress(f.read())
    with open(sys.argv[2], "wb") as f:
        f.write(out)
    print("%d bytes" % len(out))
