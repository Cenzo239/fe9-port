"""The mod builder's matrix and animation functions in C (mathfast.c, in lz10_fast.c's library).

F: {name: function}, or {} when the library is missing, this is another kind of Python, or a
function does not give exactly what Python gives; then gmodel.py, battle_retarget.py and
retarget_map.py use their own versions of them. FE9_MATHFAST=0 does the same by hand.
"""
import ctypes
import math
import os
import random
import struct
import sys
import sysconfig

from lz10 import _fast_lib

API = ("PyFloat_FromDouble PyFloat_AsDouble PyList_New Py_IncRef Py_DecRef PyErr_Occurred PyErr_SetString "
       "PyDict_New PyDict_GetItem PyDict_SetItem PyDict_Next PyLong_AsLong PyLong_FromLong PyTuple_New "
       "PyTuple_SetItem PyBytes_FromStringAndSize PyBytes_AsString PyBytes_Size PyCFunction_NewEx "
       "PyObject_CallObject").split()
KONST = (float, list, tuple, int, None, TypeError, "flags", "values", "channel", "keys", "const", "node", "curves", "still")


def _load():
    lib = _fast_lib()
    if (os.environ.get("FE9_MATHFAST") == "0" or not lib or not hasattr(lib, "fe9_math")
            or sys.implementation.name != "cpython" or not (3, 8) <= sys.version_info[:2] <= (3, 14)
            or struct.calcsize("P") != 8 or sysconfig.get_config_var("Py_GIL_DISABLED")
            or hasattr(sys, "gettotalrefcount")):
        return {}
    crt = ctypes.CDLL("ucrtbase" if sys.platform == "win32" else None)
    m = ctypes.CDLL("libm.so.6") if sys.platform.startswith("linux") else crt
    adr = [ctypes.cast(getattr(ctypes.pythonapi, n), ctypes.c_void_p).value for n in API]
    adr += [ctypes.cast(getattr(m, n), ctypes.c_void_p).value for n in ("sin", "cos", "asin", "atan2", "pow")]
    make = ctypes.PyDLL(None, handle=lib._handle).fe9_math
    make.restype = ctypes.py_object
    make.argtypes = [ctypes.c_void_p * len(adr), ctypes.py_object * len(KONST), ctypes.c_int]
    comp = sum([1.0, 1e100, 1.0, -1e100]) == 2.0   # Python 3.12 and later
    return {k.decode(): f for k, f in make((ctypes.c_void_p * len(adr))(*adr), (ctypes.py_object * len(KONST))(*KONST),
                                           comp).items()}


def _same(f):
    """do the functions with a sine, a root or a sum() in them give the bits Python gives here?"""
    r = random.Random(1)
    for _ in range(300):
        x, y, z, a = (r.uniform(-3.2, 3.2) for _ in range(4))
        c, s, t = math.cos(a), math.sin(a), 1 - math.cos(a)
        if f["axis_angle"]((x, y, z), a)[1] != [t * x * y + s * z, t * y * y + c, t * y * z - s * x]:
            return False
        sy = max(-1.0, min(1.0, -x / 3))
        if f["euler_xyz"]([[y, 0.0, 0.0], [z, 0.0, 0.0], [x / 3, a, s]]) != [
                math.degrees(math.atan2(a, s)), math.degrees(math.asin(sy)), math.degrees(math.atan2(z, y))] and abs(sy) < 0.99999:
            return False
        n = math.sqrt(sum((x * x, y * y, z * z)))
        if [w[0] for w in f["rot"]([[x, 1.0, 0.0], [y, 0.0, 1.0], [z, 0.0, 0.0]])] != [x / n, y / n, z / n]:
            return False
        if f["pivot"]([[x, y, z, a]] * 3, [s] * 12 + [c, s, t])[0][3] != sum((x * c, y * s, z * t)) + a:
            return False
        if f["mul"]([[x, y, z]] * 3, [[a, s, c], [c, a, s], [t, c, a]])[2] != [
                0.0 + x * a + y * c + z * t, 0.0 + x * s + y * a + z * c, 0.0 + x * c + y * s + z * a]:
            return False
        b = math.radians(a)
        if f["mat_euler"](a, 0.0, 0.0)[1] != [0.0, math.cos(b), -math.sin(b), 0.0]:
            return False
    return True


try:
    F = _load()
    if F and not _same(F):
        F = {}
except Exception:  # noqa: BLE001
    F = {}
