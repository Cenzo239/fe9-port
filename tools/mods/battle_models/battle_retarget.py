#!/usr/bin/env python3
"""(Copy of the FE10 port's tools/mods/battle_retarget.py, Cenzo239/fe10dc-port, as of
2026-12-19 with its cloth chains of 8+ fields: the PoR battle models mod imports it from here,
so it builds without the RD checkout. Text below as in the FE10 port.)

Retarget map-unit motions (ymu/<map>/*.ga) onto a battle skeleton (zu/<battle>/skeleton.g).

Mod "battle models on the map" (docs/port/BATTLE_MODELS.md): the port draws a map unit with
its battle model; with these files it plays the map model's own motions (wait, move, select,
map-battle attacks, ...) instead of battle motions.

Method, per frame: sample the map motion, take the model-space rotation of each mapped map
joint relative to its rest rotation and apply that change to the matching battle joint, after
turning the battle rest bone onto the map rest bone direction (the map skeleton rests with the
arms down, the battle skeleton in a T-pose). Battle joints without a partner (spine between,
roll joints, fingers, hair, cloth) keep their rest local transform. The hip position follows
the map body joint, scaled by the ratio of the hip heights. Output: s16-key .ga files with one
key per frame, the map motion's header values and its event blocks (type 5) copied.

  battle_retarget.py OUTDIR [--files DISC] [--units mikaya1=micL:mg,...] [--sheet PNG]

Writes OUTDIR/<map model>/<motion>.ga for every .ga of the map model (loose and in pack.cmp).
The port reads them from <user dir>/mods/battle-models/motions/ (battlemodels.cpp).
Game data: never commit the output.
"""
import ctypes
import argparse
import math
import os
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "formats"))
import fe10data  # noqa: E402
import gmodel  # noqa: E402
import isbin  # noqa: E402
import pack  # noqa: E402

FOOT_SIZE, MOUNT_SIZE, BEAST_SIZE, WYVERN_SIZE, RIDER_SCALE = 1.8, 1.15, 1.15, 0.8, 1.3
DEFAULT_UNITS = "mikaya1=micL:mg,sworder1_e=swoLe:sw,archer1_le=arcLl:bw"

# map joint -> (battle joint, map child for the bone direction, battle child) ; None child =
# no direction alignment (torso/head: both skeletons upright) or reuse of the parent's.
JOINTS = [
    ("body", "Hips", None, None),
    ("chest", "Spine", None, None),
    ("head", "Neck", None, None),
    ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"),
    ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
    ("hand_l", "LeftHand", "@arm_l", None),
    ("shoulder_r", "RightArm", "arm_r", "RightForeArm"),
    ("arm_r", "RightForeArm", "hand_r", "RightHand"),
    ("hand_r", "RightHand", "@arm_r", None),
    ("thigh_l", "LeftUpLeg", "knee_l", "LeftLeg"),
    ("knee_l", "LeftLeg", "foot_l", "LeftFoot"),
    ("foot_l", "LeftFoot", "@knee_l", None),
    ("thigh_r", "RightUpLeg", "knee_r", "RightLeg"),
    ("knee_r", "RightLeg", "foot_r", "RightFoot"),
    ("foot_r", "RightFoot", "@knee_r", None),
]


# ---------------------------------------------------------------- 3x3 rotation helpers
RIGHT_WEAPON_ALIGN = os.environ.get("BM_RIGHT_WEAPON", "1") != "0"


def rot(m):
    """rotation part of a 3x4 matrix, orthonormalised (removes scale)"""
    # written out (speed); sum() stays: Python 3.12+ rounds it differently from a + b + c
    r0, r1, r2 = m[0], m[1], m[2]
    a, b, c = r0[0], r1[0], r2[0]
    d, e, f = r0[1], r1[1], r2[1]
    g, h, i = r0[2], r1[2], r2[2]
    n0 = math.sqrt(sum((a * a, b * b, c * c))) or 1.0
    n1 = math.sqrt(sum((d * d, e * e, f * f))) or 1.0
    n2 = math.sqrt(sum((g * g, h * h, i * i))) or 1.0
    return [[a / n0, d / n1, g / n2], [b / n0, e / n1, h / n2], [c / n0, f / n1, i / n2]]


def mul(a, b):
    # written out (speed); 0.0 + keeps the sign of zeros as sum() had it
    b0, b1, b2 = b[0], b[1], b[2]
    d, e, f, g, h, i, j, k, m = b0[0], b0[1], b0[2], b1[0], b1[1], b1[2], b2[0], b2[1], b2[2]
    r = a[0]
    x, y, z = r[0], r[1], r[2]
    r = a[1]
    u, v, w = r[0], r[1], r[2]
    r = a[2]
    p, q, r = r[0], r[1], r[2]
    return [[0.0 + x * d + y * g + z * j, 0.0 + x * e + y * h + z * k, 0.0 + x * f + y * i + z * m],
            [0.0 + u * d + v * g + w * j, 0.0 + u * e + v * h + w * k, 0.0 + u * f + v * i + w * m],
            [0.0 + p * d + q * g + r * j, 0.0 + p * e + q * h + r * k, 0.0 + p * f + q * i + r * m]]


def tr(a):
    x, y, z = a[0], a[1], a[2]
    return [[x[0], y[0], z[0]], [x[1], y[1], z[1]], [x[2], y[2], z[2]]]


def norm(v):
    n = math.sqrt(sum(c * c for c in v)) or 1.0
    return [c / n for c in v]


def align(a, b):
    """rotation taking unit direction a onto b (shortest arc)"""
    a, b = norm(a), norm(b)
    v = [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
    c = sum(x * y for x, y in zip(a, b))
    if c < -0.9999:
        return [[-1, 0, 0], [0, -1, 0], [0, 0, 1]]
    k = 1.0 / (1.0 + c)
    vx = [[0, -v[2], v[1]], [v[2], 0, -v[0]], [-v[1], v[0], 0]]
    vx2 = mul(vx, vx)
    return [[(1 if i == j else 0) + vx[i][j] + k * vx2[i][j] for j in range(3)] for i in range(3)]


def euler_xyz(m):
    """degrees (rx, ry, rz) with m = Rz * Ry * Rx (rotation order 1)"""
    sy = -m[2][0]
    sy = max(-1.0, min(1.0, sy))
    ry = math.asin(sy)
    if abs(sy) < 0.99999:
        rx = math.atan2(m[2][1], m[2][2])
        rz = math.atan2(m[1][0], m[0][0])
    else:
        rx = math.atan2(-m[1][2], m[1][1])
        rz = 0.0
    return [math.degrees(rx), math.degrees(ry), math.degrees(rz)]


def pos(m):
    return [m[0][3], m[1][3], m[2][3]]


# the same functions in C, where there are any (tools/formats/mathfast.py)
rot, mul, tr, euler_xyz, pos = (gmodel._FAST.get(f.__name__, f) for f in (rot, mul, tr, euler_xyz, pos))
_pivot = gmodel._FAST.get("pivot")
_curve = gmodel._FAST.get("curve")
_locals, _locals2 = gmodel._FAST.get("locals"), gmodel._FAST.get("locals2")


# ---------------------------------------------------------------- shields
def align2(a1, a2, b1, b2):
    """rotation taking direction a1 onto b1 and, around it, a2 onto b2 (a2/b2 made
    perpendicular to a1/b1)"""
    def frame(u, w):
        u = norm(u)
        d = sum(x * y for x, y in zip(u, w))
        v = norm([w[k] - d * u[k] for k in range(3)])
        t = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]
        return [[u[k], v[k], t[k]] for k in range(3)]   # columns u, v, t
    A, B = frame(a1, a2), frame(b1, b2)
    return mul(B, tr(A))


def _m3(pts, c, a):
    return sum(sum((p[k] - c[k]) * a[k] for k in range(3)) ** 3 for p in pts)


def _plane_normal(pts, top=None):
    """normal of the best plane through pts (smallest principal axis), and the centroid.
    top: points of the same shield held upright (map rest pose, battle bind pose): the long
    axis then points to the shield's top end (world +y there) instead of the pointed end"""
    n = len(pts)
    c = [sum(p[k] for p in pts) / n for k in range(3)]
    C = [[sum((p[i] - c[i]) * (p[j] - c[j]) for p in pts) / n for j in range(3)] for i in range(3)]
    s = C[0][0] + C[1][1] + C[2][2] + 1e-9
    M = [[(s if i == j else 0) - C[i][j] for j in range(3)] for i in range(3)]   # largest = smallest of C
    v = [0.3, 0.5, 0.8]
    for _ in range(200):
        v = norm([sum(M[i][j] * v[j] for j in range(3)) for i in range(3)])
    # long axis (tower shields): largest principal axis, if clearly longer than the width
    a = [0.8, 0.3, 0.5]
    for _ in range(200):
        a = [sum(C[i][j] * a[j] for j in range(3)) for i in range(3)]
        d = sum(x * y for x, y in zip(a, v))
        a = norm([a[k] - d * v[k] for k in range(3)])
    w = norm([v[1] * a[2] - v[2] * a[1], v[2] * a[0] - v[0] * a[2], v[0] * a[1] - v[1] * a[0]])
    var = lambda u: sum(sum((p[k] - c[k]) * u[k] for k in range(3)) ** 2 for p in pts) / n
    long_ = a if var(a) > 1.5 * var(w) else None
    if long_:
        # sign by the shape (third moment along the axis: the pointed end), the same for the
        # map and the battle shield
        if _m3(pts, c, a) < 0:
            long_ = [-x for x in a]
        if TOP_BY_UP and top is not None:
            # Enzo 2026-11-28 (1-6 general): the pointed end is the top of a map tower shield
            # but the bottom of the battle one (spikes at the foot) -> upside down. Upright,
            # the top is world +y; the third moment towards it carries the top over to pts
            n = len(top)
            tc = [sum(p[k] for p in top) / n for k in range(3)]
            ty = [p[1] - tc[1] for p in top]
            vy = sum(x * x for x in ty) / n
            vt = sum(sum((p[k] - tc[k]) ** 2 for k in range(3)) for p in top) / n
            if vy > 0.5 * vt:   # clearly upright
                k = 1 if sum(x ** 3 for x in ty) >= 0 else -1
                if (1 if _m3(pts, c, long_) >= 0 else -1) != k:
                    long_ = [-x for x in long_]
    return v, c, long_


TOP_BY_UP = os.environ.get("BM_SHIELD_TOP", "1") != "0"


SHIELD_NAMES = ("tate", "shield", "sheld", "Shield", "pCylinder1")


def _shield_nodes(scene, hand):
    """the shield nodes (tate, shield, ...) with their subtrees, else the nodes under the
    left-hand marker (not weapon markers _xx_)"""
    out, stack = set(), [n.index for n in scene.nodes if n.name in SHIELD_NAMES]
    for n in ([] if stack else scene.nodes):
        if n.name == hand:
            c = n.child
            while c >= 0:
                if not scene.nodes[c].name.startswith("_"):
                    stack.append(c)
                c = scene.nodes[c].next
            break
    while stack:
        i = stack.pop()
        out.add(i)
        c = scene.nodes[i].child
        while c >= 0:
            stack.append(c)
            c = scene.nodes[c].next
    return out


def map_shield(mscene, model, world):
    """(normal, centroid) of the map model's shield in the rest pose, or None. Map models are
    rigid parts: palette meshes, one node per vertex (PNMTXIDX / 3)."""
    nodes = _shield_nodes(mscene, "_l_hand_")
    if not nodes:
        return None
    pts = []
    for mesh in model.meshes:
        for tri in mesh.triangles():
            for v in tri:
                nd = mesh.palette[v.get("pnmtx", 0) // 3] if mesh.palette else mesh.node
                if nd in nodes and not mesh.uses_envelope:
                    pts.append(gmodel.mat_apply(world[nd], model.positions[v["pos"]]))
    return _plane_normal(pts, top=pts) if len(pts) >= 12 else None


WEAPON_NODES = ("_sw_", "_kn_", "_ja_", "_sp_", "_ax_")


def map_weapon(mscene, model, world):
    """tip direction (world, rest pose) of the map model's right-hand weapon, or None: the
    longest subtree under _r_hand_ (lance/sword/axe meshes _ja_, _sw_, _ax_; not pouches);
    long axis = largest extent, tip = the end farther from the hand (xwp: lance 8.1 vs 6.9).
    Knives are short (Enzo 2026-12-08, Sothe held his reverse-grip knife like a sword: his
    _sw_ is 3.9 long, tip -z): named weapon nodes count from 2.0, other subtrees from 6.0"""
    rh = next((n for n in mscene.nodes if n.name == "_r_hand_"), None)
    if rh is None:
        return None
    hp = pos(world[rh.index])
    best = None
    c = rh.child
    while c >= 0:
        sub, st = set(), [c]
        while st:
            i = st.pop()
            sub.add(i)
            k = mscene.nodes[i].child
            while k >= 0:
                st.append(k)
                k = mscene.nodes[k].next
        pts = []
        for mesh in model.meshes:
            for tri in mesh.triangles():
                for v in tri:
                    nd = mesh.palette[v.get("pnmtx", 0) // 3] if mesh.palette else mesh.node
                    if nd in sub and not mesh.uses_envelope:
                        pts.append(gmodel.mat_apply(world[nd], model.positions[v["pos"]]))
        if pts:
            mn = [min(p[k] for p in pts) for k in range(3)]
            mx = [max(p[k] for p in pts) for k in range(3)]
            ax = max(range(3), key=lambda k: mx[k] - mn[k])
            ext = mx[ax] - mn[ax]
            name = mscene.nodes[c].name
            ok = ext > (2.0 if name in WEAPON_NODES else 6.0)
            if ok and (best is None or ext > best[0]):
                d = [0.0, 0.0, 0.0]
                d[ax] = 1.0 if mx[ax] - hp[ax] >= hp[ax] - mn[ax] else -1.0
                best = (ext, d)
        c = mscene.nodes[c].next
    return best[1] if best else None


def battle_shield(bscene, model, base=None):
    """(normal, centroid) of the battle model's shield in the skeleton's rest pose (envelope
    vertices whose strongest bone is a shield node), or None. base: the battle idle; the
    retargeted motions hold the shield joints (not mapped, not on a mapped chain) at its first
    frame, which turns the shield against the hand compared to the bind pose: those joints and
    the ones between the hand and the shield take that frame here too"""
    nodes = _shield_nodes(bscene, "_l_hand_")
    if not nodes or not model.envelope:
        return None
    pose = {}
    if base is not None:
        b0 = base.sample(base.start_frame)
        chain = set(nodes)
        for i in list(nodes):
            p = bscene.nodes[i].parent
            while p >= 0 and bscene.nodes[p].name != "LeftHand":
                chain.add(p)
                p = bscene.nodes[p].parent
        pose = {i: b0[i] for i in chain if i in b0}
    sel = [s for s, v in model.envelope.vertices.items() if max(v["influences"], key=lambda t: t[1])[0] in nodes]
    posed = model.envelope.skinned(bscene, pose)
    pts = [posed[s][0] for s in sel]
    bind = model.envelope.skinned(bscene, {}) if pose else posed
    return _plane_normal(pts, top=[bind[s][0] for s in sel]) if len(pts) >= 12 else None


# ---------------------------------------------------------------- joint positions
def map_world(scene, pose=None):
    """world matrices of a map skeleton with the translation column = the joint position.
    Rigid-part skeletons (generals, soldiers: node flags 0x180, rotate/scale pivots) keep every
    translation 0 and place each joint at its rotate pivot (channels 12..14, Maya style), so
    the joint sits at W * pivot, not at W's origin (all at the origin = no bone directions:
    the retargeted arms stayed in the battle T-pose, Enzo). Rotations are unchanged."""
    last = scene.__dict__.get("_map_world")
    if last and pose is not None and last[0] is pose:   # asked for several times a frame
        return last[1]
    out = MapWorld(scene, pose)
    scene._map_world = (pose, out)
    return out


class MapWorld:
    """map_world's matrices, each worked out when it is asked for (gmodel.World)"""
    __slots__ = "W", "nodes", "out"

    def __init__(self, scene, pose):
        self.W, self.nodes, self.out = scene.world(pose), scene.nodes, [None] * len(scene.nodes)

    def __getitem__(self, i):
        m = self.out[i]
        if m is None:
            m, n = self.W[i], self.nodes[i]
            if n.flags & 0x80 and _pivot:
                m = _pivot(m, n.values)
            elif n.flags & 0x80:
                a, b, c = n.values[12:15]
                m = [[r[0], r[1], r[2], sum((r[0] * a, r[1] * b, r[2] * c)) + r[3]] for r in m]
            self.out[i] = m
        return m

    def __len__(self):
        return len(self.out)

    def __iter__(self):
        return (self[i] for i in range(len(self.out)))



def structural_names(scene, W, have):
    """joints the names don't give (soldiers: arml4 > arml2 > arml3 for both arms, legl1..4;
    marshals: hidari_ude3/5 > hidari_ude4 > hidarite2), found from the hand and sole markers:
    _l_hand_ / _r_hand_ hang on hand < arm < shoulder < chest, _s1_ / _s2_ on the foot, the
    legs meet at the body (hips). Returns the keys missing in `have`, and body/chest when
    `have` has no chest (generals: hip > body > shoulders, their "body" is the chest)."""
    first = {}
    for n in scene.nodes:
        first.setdefault(n.name, n.index)
    par = lambda i: scene.nodes[i].parent
    out = {}
    arms = {}
    for side in ("l", "r"):
        h = first.get("_%s_hand_" % side)
        chain = []
        i = par(h) if h is not None else -1
        while i >= 0 and len(chain) < 4:
            chain.append(i)
            i = par(i)
        if len(chain) == 4:
            arms[side] = chain
    legs = {}
    for k, mk in (("1", "_s1_"), ("2", "_s2_")):
        s_ = first.get(mk)
        chain, i = [], par(s_) if s_ is not None else -1
        while i >= 0:
            chain.append(i)
            i = par(i)
        if chain:
            legs[k] = chain
    if len(legs) == 2:
        a, b = legs["1"], legs["2"]
        common = next((i for i in a if i in b), None)
        if common is not None:
            out["body"] = common
            for ch in legs.values():
                ch = ch[:ch.index(common)]
                # zero-length helper joints (hidariashi4 at the ankle) drop out
                kept = []
                for i in ch:
                    if kept and math.dist(pos(W[i]), pos(W[kept[-1]])) < 0.05:
                        kept[-1] = i
                    else:
                        kept.append(i)
                if len(kept) < 3:
                    continue
                side = "l" if pos(W[kept[0]])[0] > 0 else "r"
                out.update({"foot_" + side: kept[0], "knee_" + side: kept[len(kept) // 2],
                            "thigh_" + side: kept[-1]})
    for side, (hand, arm, sh, chest) in arms.items():
        out.update({"hand_" + side: hand, "arm_" + side: arm, "shoulder_" + side: sh, "chest": chest})
    if "chest" in out and "head" not in have:
        shs = {c[2] for c in arms.values()}
        c, best = scene.nodes[out["chest"]].child, None
        while c >= 0:
            if c not in shs and not scene.nodes[c].name.startswith("_") and (
                    best is None or pos(W[c])[1] > pos(W[best])[1]):
                best = c
            c = scene.nodes[c].next
        if best is not None:
            out["head"] = best
    if out.get("body") is not None and out.get("body") == out.get("chest"):
        out.pop("body")
        out.pop("chest")
    elif "chest" in have:
        out.pop("chest", None)
        if "body" in have:
            out.pop("body", None)
    return {k: v for k, v in out.items() if k not in have or k in ("body", "chest")}


# ---------------------------------------------------------------- retarget
def canonical_names(scene):
    """map joint name -> index, with the data's naming slips repaired (Giffca: shoulder_l2 /
    shoulder_l1, the right arm called arm_l, thigh_l1): side joints (<name>_l/_r[digits]) are
    keyed <name>_<side> by the side they are on (left = +x); a joint whose name already matches
    its side wins over a renamed one. Other names stay as they are."""
    import re
    W = map_world(scene)
    out = {}
    side_keys = {}
    for n in scene.nodes:
        m = re.match(r"^(.*)_([lr])\d*$", n.name) if n.file_flags & 2 else None
        if not m:
            out.setdefault(n.name, n.index)
            continue
        x = W[n.index][0][3]
        side = m.group(2) if abs(x) < 0.3 else ("l" if x > 0 else "r")
        key = "%s_%s" % (m.group(1), side)
        exact = n.name == key
        if key not in side_keys or (exact and not side_keys[key][1]):
            side_keys[key] = (n.index, exact)
    for k, (i, _) in side_keys.items():
        out[k] = i
    if any(k not in out for k in ("shoulder_l", "shoulder_r", "thigh_l", "thigh_r", "chest")):
        out.update(structural_names(scene, W, out))
    return out


def wing_chain_by_shape(scene, side):
    """unnamed map wing (Tibarn: joint3..joint6 under chest): the longest straight chain under
    chest that reaches out to |x| > 8 on the given side ("L" = +x)"""
    W = scene.world_matrices()
    ch = canonical_names(scene).get("chest")
    if ch is None:
        return []
    best = []
    c = scene.nodes[ch].child
    while c >= 0:
        chain, i = [], c
        while i >= 0 and scene.nodes[i].file_flags & 2:
            chain.append(i)
            i = scene.nodes[i].child
            if i >= 0 and scene.nodes[i].next >= 0:
                break
        xs = [W[k][0][3] for k in [c] + chain]
        named = [scene.nodes[k].name for k in chain]
        # only chains without arm/leg names (those are mapped already)
        if chain and not any(t in nm for nm in named for t in ("shoulder", "arm", "hand", "thigh", "knee", "foot")) \
                and (max(xs) > 8 if side == "L" else min(xs) < -8) and len(chain) > len(best):
            best = named
        c = scene.nodes[c].next
    return best


def wing_joints(mscene, bscene):
    """winged laguz in human form: map wing chains (Wing_L_J1.. / wing1_l..) onto the battle
    wing chains (LeftWing_1.. / LeftWing1.. / Left_Wing_0..), bone by bone"""
    import re
    mn = {n.name for n in mscene.nodes}
    bn = {n.name for n in bscene.nodes}
    out = []
    for side, bside in (("L", "Left"), ("R", "Right")):
        mchain = []
        for pat in ("Wing_%s_J%%d" % side, "wing%%d_%s" % side.lower()):
            c = [pat % i for i in range(1, 8) if pat % i in mn]
            if len(c) > len(mchain):
                mchain = c
        bchain = []
        for pat in (bside + "Wing_%d", bside + "Wing%d", bside + "_Wing_%d"):
            c = [pat % i for i in range(0, 10) if pat % i in bn]
            if len(c) > len(bchain):
                bchain = c
        lw = side.lower() + "_wing"   # Tibarn: l_wing, l_wing2..6
        c = ([lw] if lw in bn else []) + [lw + str(i) for i in range(2, 10) if lw + str(i) in bn]
        if len(c) > len(bchain):
            bchain = c
        if not mchain:
            mchain = wing_chain_by_shape(mscene, side)
        if len(mchain) >= 3 and len(bchain) >= len(mchain) + 2:
            # battle wing much longer than the map wing (Tibarn: 3 map segments, 5 battle
            # segments): battle bone j follows map segment min(j, last) so the extra battle bones
            # continue the last (long) map segment straight instead of staying folded
            k = len(mchain) - 1
            for j in range(len(bchain) - 1):   # the tip bone keeps its rest pose on its parent
                sg = min(j, k - 1)
                out.append((mchain[sg], bchain[j], mchain[sg + 1], bchain[j + 1]))
            continue
        n = min(len(mchain), len(bchain))
        for i in range(n):
            if i + 1 < n:
                out.append((mchain[i], bchain[i], mchain[i + 1], bchain[i + 1]))
            else:
                out.append((mchain[i], bchain[i], "@" + mchain[i - 1] if i else None, None))
    return out


class Retarget:
    def __init__(self, mscene, bscene, base=None, joints=None, root=("body", "Hips"), shields=None, weapon=None):
        """base: battle idle motion (pois): joints that have no map partner and are not on a
        mapped chain (hair, scarf, fingers, skirt) hold its first frame instead of the bind
        pose, which has the cloth sticking out"""
        self.m, self.b = mscene, bscene
        self.mi = canonical_names(mscene)
        self.bi = {n.name: n.index for n in bscene.nodes}
        self.mrest = map_world(mscene)
        self.brest = bscene.world_matrices()
        self.pairs = []   # (map idx, battle idx, C)
        cs = {}
        wj = [] if joints else wing_joints(mscene, bscene)
        for mj, bj, mc, bc in (joints or (JOINTS + wj)):
            if mj not in self.mi or bj not in self.bi:
                continue
            c = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
            if mc and mc.startswith("@"):
                c = cs.get(mc[1:], c)
            elif mc and mc in self.mi and bc in self.bi:
                dm = [a - b for a, b in zip(pos(self.mrest[self.mi[mc]]), pos(self.mrest[self.mi[mj]]))]
                db = [a - b for a, b in zip(pos(self.brest[self.bi[bc]]), pos(self.brest[self.bi[bj]]))]
                c = align(db, dm)
            cs[mj] = c
            self.pairs.append((self.mi[mj], self.bi[bj], c))
        # shields (Enzo: the lance soldiers held theirs back to front): the bone direction does
        # not fix the roll of the hand, so the left hand also turns the battle shield's face
        # onto the map shield's face (plane normals of the shield meshes, pointing away from the
        # hand) - shields = (map (normal, centroid), battle (normal, centroid))
        if shields and shields[0] and shields[1] and joints is None and all(
                k in self.mi for k in ("arm_l", "hand_l")) and all(k in self.bi for k in ("LeftForeArm", "LeftHand")):
            mh, bh_ = self.mi["hand_l"], self.bi["LeftHand"]

            def facing(sh, hp):
                n, c = sh[0], sh[1]
                return n if sum(n[k] * (c[k] - hp[k]) for k in range(3)) >= 0 else [-x for x in n]
            mhp, bhp = pos(self.mrest[mh]), pos(self.brest[bh_])
            dm = [a - b for a, b in zip(mhp, pos(self.mrest[self.mi["arm_l"]]))]
            db = [a - b for a, b in zip(bhp, pos(self.brest[self.bi["LeftForeArm"]]))]
            nb, nm = facing(shields[1], bhp), facing(shields[0], mhp)
            # the battle shield often faces along the T-pose forearm (normal || bone): then the
            # bone direction says nothing about it, so the shield face is matched exactly and
            # the roll about it follows the world up axis (forearm if the face points up/down)
            up = [0.0, 1.0, 0.0]
            lb, lm = shields[1][2], shields[0][2]
            if lb and lm:
                # long shields: long axis onto long axis (generals' tower shields lay crosswise
                # otherwise), signed by the shield's shape
                c = align2(nb, lb, nm, lm)
            elif abs(nb[1]) < 0.9 and abs(nm[1]) < 0.9:
                c = align2(nb, up, nm, up)
            else:
                c = align2(nb, db, nm, dm)
            # the map shield hangs on the hand marker _l_hand_, which the map motions turn on
            # its own (generals: _l_hand_ rotateX 68 in wait_1): the battle hand follows that
            # marker, not hand_l
            msh = next((n.index for n in mscene.nodes if n.name == "_l_hand_"), mh)
            self.pairs = [((msh, b_, c) if b_ == bh_ else (m_, b_, c_)) for m_, b_, c_ in self.pairs]
        # weapons (Enzo 2026-11-26: Aran's lance hung slanted, the map model holds it upright):
        # the bone direction does not fix the roll of the right hand. The weapon hangs on the
        # hand marker _r_hand_ in both skeletons (map: animated on its own, like _l_hand_). The
        # battle RightHand follows the map marker, turned so that the battle weapon's long axis
        # (xwp models: tip along the marker's local +z) lands on the map weapon's (weapon =
        # tip direction of the map model's weapon meshes in the rest pose, world)
        if joints is None and weapon and RIGHT_WEAPON_ALIGN and "_r_hand_" in self.mi \
                and "_r_hand_" in self.bi and "RightHand" in self.bi:
            mrh, brh, bhand = self.mi["_r_hand_"], self.bi["_r_hand_"], self.bi["RightHand"]
            c0 = next((c_ for m_, b_, c_ in self.pairs if b_ == bhand), None)
            if c0 is not None:
                tb = mul(c0, rot(self.brest[brh]))
                tip = [tb[0][2], tb[1][2], tb[2][2]]
                c = mul(align(tip, weapon), c0)
                # the hand follows the marker, not the weapon node: soldier motions turn
                # _sp_/_ja_ on their own (wait_1/poise_1: rotateY 180), following the node
                # tilted the lances in the 1-6 dialogs away from the map pose (2026-12-08)
                self.pairs = [((mrh, b_, c) if b_ == bhand else (m_, b_, c_)) for m_, b_, c_ in self.pairs]
                # javelin clips (Enzo 2026-12-08: Aran held his javelin tip down): soldier1
                # shows the javelin _ja_ alone (spear _sp_ scaled to 0) in its *_3 clips, and
                # those keys turn _ja_ round against the marker (generals' _ja_ clips do not):
                # there the hand is turned so the tip lands on -weapon (javelin_turned, per clip)
                if "_ja_" in self.mi and "_sp_" in self.mi:
                    self.weapon = weapon
                    self.ja_pair = (mrh, bhand, mul(align(tip, [-x for x in weapon]), c0))
        # wings that follow map wing bones (Rafiel, Reyson, bird tribe): the rest of the wing
        # stays folded; without map wing bones (Tibarn) the battle idle's spread wings are kept,
        # like the map model
        self.fold_wings = bool(wj)
        self.scaled = {}
        mb, bh = self.mi.get(root[0]), self.bi.get(root[1])
        mh = pos(self.mrest[mb])[1] if mb is not None else 0.0
        self.hscale = pos(self.brest[bh])[1] / mh if bh is not None and abs(mh) > 1e-3 else 0.0
        if not 0.3 <= self.hscale <= 1.3:
            # body joint near the ground (armour skeletons): ratio of the skeleton heights
            top = lambda sc, w: max([pos(w[n.index])[1] for n in sc.nodes if n.file_flags & 2 or n.flags & 0x80] or [0.0])
            tm, tb = top(mscene, self.mrest), top(bscene, self.brest)
            self.hscale = tb / tm if tm > 1e-3 else 0.55
        # moving roots: (map node, battle node, base translation); the battle root follows the
        # map root's movement, scaled by hscale
        self.roots = [(mb, bh, list(self.b.nodes[bh].values[6:9]))] if mb is not None and bh is not None else []
        # people: feet on the map footprints in walk clips (_foot_ik)
        self.size = FOOT_SIZE
        self.legs = []
        if joints is None:
            for side, bs in (("l", "Left"), ("r", "Right")):
                ks = ("foot_" + side, bs + "UpLeg", bs + "Leg", bs + "Foot")
                if ks[0] in self.mi and all(k in self.bi for k in ks[1:]):
                    self.legs.append((self.mi[ks[0]],) + tuple(self.bi[k] for k in ks[1:]))
        self._finish(base)

    def _finish(self, base):
        mapped = {bi for _, bi, _ in self.pairs}
        chain = set()
        for bi in mapped:
            p = self.b.nodes[bi].parent
            while p >= 0:
                chain.add(p)
                p = self.b.nodes[p].parent
        self.held = {}
        # winged laguz in human form (Rafiel, Reyson, Tibarn, ...): the battle idle spreads the
        # wings, the map models keep them folded on the back = the battle bind pose, so wing
        # bones (and their feathers) are not held from the idle
        def winged(i):
            while i >= 0:
                if "wing" in self.b.nodes[i].name.lower():
                    return True
                i = self.b.nodes[i].parent
            return False
        fold = getattr(self, "fold_wings", False)
        if base is not None:
            for node, tr_ in base.sample(base.start_frame).items():
                if node not in mapped and node not in chain and not (fold and winged(node)):
                    self.held[node] = tr_
        # battle nodes in hierarchy order (parents first)
        self.order = []

        def rec(i):
            while i >= 0:
                self.order.append(i)
                rec(self.b.nodes[i].child)
                i = self.b.nodes[i].next
        for n in self.b.nodes:
            if n.parent < 0:
                rec(n.index)
        # rest translation of every battle node in its parent's frame (for _foot_ik)
        self.tloc = {}
        for n in self.b.nodes:
            p = n.parent
            if p < 0:
                self.tloc[n.index] = pos(self.brest[n.index])
            else:
                d = [a - b for a, b in zip(pos(self.brest[n.index]), pos(self.brest[p]))]
                Rp = rot(self.brest[p])
                self.tloc[n.index] = [sum(Rp[j][k] * d[j] for j in range(3)) for k in range(3)]
        # archers: map bow limbs / arrow -> battle bow joints / AR (see frame())
        self.bow = None
        mi = getattr(self, "mi", {})
        if all(k in mi for k in ("_bwu_", "_bwd_")) and all(k in self.bi for k in ("BW002", "BW003", "BW005", "BW006")):
            limbs = []
            for nm in ("BW002", "BW003", "BW005", "BW006"):
                bi = self.bi[nm]
                v = list(self.b.nodes[bi].values[3:6])
                for ch_, x in self.held.get(bi, {}).get("values", {}).items():
                    if 3 <= ch_ <= 5:
                        v[ch_ - 3] = x
                self.held.pop(bi, None)
                limbs.append((bi, v))
            self.bow = {"u": mi["_bwu_"], "d": mi["_bwd_"], "limbs": limbs,
                        "ar": self.bi.get("_cam_") if "_ar_" in mi else None, "ar_m": mi.get("_ar_")}
            if self.bow["ar"] is not None:
                self.held.pop(self.bow["ar"], None)

    def javelin_turned(self, anim):
        """the clip shows the javelin _ja_ alone (spear _sp_ scale 0 at its start) and turns it
        round against the hand marker: the weapon axis carried by _ja_ points against the one
        carried by _r_hand_ (both from their rest pose)"""
        if getattr(self, "ja_pair", None) is None:
            return False
        W = self.m.world_matrices(anim.sample(anim.start_frame))
        size = lambda i: sum(abs(x) for row in rot(W[i]) for x in row)
        ja, sp, mrh = self.mi["_ja_"], self.mi["_sp_"], self.ja_pair[0]
        if size(ja) < 0.1 or size(sp) > 0.1:
            return False
        carry = lambda i: [sum(r[k] * self.weapon[k] for k in range(3))
                           for r in mul(rot(W[i]), tr(rot(self.mrest[i])))]
        return sum(x * y for x, y in zip(carry(ja), carry(mrh))) < 0

    def frame(self, pose, ik=False):
        """map pose -> {battle node: (rx, ry, rz)} local Euler, hips translation"""
        mw = map_world(self.m, pose)
        want = {}
        pairs = self.pairs
        kept = self.__dict__.setdefault("_kept", {})   # the rest poses' rotations
        jp = getattr(self, "ja_pair", None)
        if jp is not None and getattr(self, "javelin_clip", False):
            pairs = [jp if b_ == jp[1] else (m_, b_, c_) for m_, b_, c_ in pairs]
        if _locals and not (ik and getattr(self, "legs", None)):
            out = self._locals(mw, pose, pairs, kept)
            pairs = ()
        for mi, bi, c in pairs:
            k = kept.get((mi, bi))
            if k is None:
                k = kept[mi, bi] = tr(rot(self.mrest[mi])), rot(self.brest[bi])
            want[bi] = mul(mul(mul(rot(mw[mi]), k[0]), c), k[1])
        # battle world rotations along the hierarchy
        bw = {}
        local = {}
        rest = getattr(self, "_rest", None)
        if rest is None:
            rest = self._rest = [rot(n.local_matrix()) for n in self.b.nodes]
        order = self.order if pairs else ()
        if not ik and pairs:   # only the joints that carry a mapped one
            key = frozenset(want)
            order = kept.get(key)
            if order is None:
                up = set()
                for i in want:
                    while i >= 0:
                        up.add(i)
                        i = self.b.nodes[i].parent
                order = kept[key] = [i for i in self.order if i in up]
        for i in order:
            n = self.b.nodes[i]
            pr = bw[n.parent] if n.parent >= 0 else [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
            if i in want:
                lr = mul(tr(pr), want[i])
                local[i] = lr
                bw[i] = want[i]
            else:
                bw[i] = mul(pr, rest[i])
        trans = {}
        for mi, bi, base_t in self.roots:
            dp = [a - b for a, b in zip(pos(mw[mi]), pos(self.mrest[mi]))]
            trans[bi] = [base_t[k] + self.hscale * dp[k] for k in range(3)]
        if ik and getattr(self, "legs", None):
            self._foot_ik(mw, bw, local, trans)
        if pairs:
            out = {i: euler_xyz(local[i]) for i in local}
        self.frame_scale = {}
        bow = getattr(self, "bow", None)
        if bow:
            # bow limbs bend like the map bow (_bwu_/_bwd_ rx while drawing); the battle bow's
            # limb joints BW002/3 and BW005/6 all bend about their local x (att1_bw: -9.8 each
            # at full draw, map: -28 upper / +48 lower): the weapon actor copies these joints
            # (port: rE fn_800F7890.cpp BMW_Bow); the battle model's own bow mesh "AR" hangs
            # on the same joints. Arrow in the right hand while the map shows its _ar_ (scale
            # 1): carried as the scale of the battle camera dummy _cam_ (unused on the map;
            # the port draws xwp/arrow then, BMW_Arrow).
            def ch(i, k, d):
                p = pose.get(i)
                return p["values"].get(k, d) if p else d
            u = ch(bow["u"], 3, self.m.nodes[bow["u"]].values[3])
            d = ch(bow["d"], 3, self.m.nodes[bow["d"]].values[3])
            bend = (d - u) / 2.0
            for bi, rest in bow["limbs"]:
                out[bi] = [rest[0] - 0.26 * bend, rest[1], rest[2]]
            if bow.get("ar") is not None:
                s = ch(bow["ar_m"], 0, 0.0)
                self.frame_scale[bow["ar"]] = 1.0 if s > 0.5 else 0.0
        return out, trans

    def _locals(self, mw, pose, pairs, kept):
        """frame's local rotations as euler angles, in C (mathfast.c): the same steps"""
        key = tuple(map(id, pairs))
        k = kept.get(key)
        if k is None:
            nodes, up = self.b.nodes, set()
            for _, i, _ in pairs:
                while i >= 0:
                    up.add(i)
                    i = nodes[i].parent
            # pairs is kept too: its tuples' ids stay theirs
            k = kept[key] = ([(bi, tr(rot(self.mrest[mi])), c, rot(self.brest[bi])) for mi, bi, c in pairs],
                             [mi for mi, _, _ in pairs], [(i, nodes[i].parent) for i in self.order if i in up],
                             [rot(n.local_matrix()) for n in nodes], list(pairs))
        if pose is not None and hasattr(mw.W, "args"):
            return _locals2(k[0], k[1], k[2], k[3], mw.W.args[0], pose, len(mw))
        return _locals(k[0], [mw[i] for i in k[1]], k[2], k[3])

    def _foot_ik(self, mw, bw, local, trans):
        """feet on the map model's footprints: the battle legs are longer or shorter than the
        map legs times the drawing size, so copied leg rotations make longer or shorter steps
        than the map unit moves (feet slide, Enzo). Each battle ankle goes to the map ankle's
        ground position / size (x, z; height of the battle FK pose), two-bone IK on thigh and
        knee with the knee kept in its plane, foot rotation unchanged."""
        n = self.b.nodes
        # battle node positions along the hierarchy from the new rotations
        P = {}
        for i in self.order:
            p = n[i].parent
            t = trans.get(i, self.tloc[i])
            if p < 0:
                P[i] = list(t)
            else:
                R = bw[p]
                P[i] = [P[p][k] + sum(R[k][j] * t[j] for j in range(3)) for k in range(3)]
        for mfoot, a, b, c in self.legs:
            A, B, C = P[a], P[b], P[c]
            mf = pos(mw[mfoot])
            T = [mf[0] / self.size, C[1], mf[2] / self.size]
            la = math.dist(A, B)
            lb = math.dist(B, C)
            dv = [T[k] - A[k] for k in range(3)]
            d = math.sqrt(sum(x * x for x in dv)) or 1e-6
            d = max(abs(la - lb) + 1e-3, min(la + lb - 1e-3, d))
            uu = [x / (math.sqrt(sum(y * y for y in dv)) or 1e-6) for x in dv]
            ab = [B[k] - A[k] for k in range(3)]
            dot = sum(ab[k] * uu[k] for k in range(3))
            vv = [ab[k] - dot * uu[k] for k in range(3)]
            nv = math.sqrt(sum(x * x for x in vv))
            if nv < 1e-6:
                continue
            vv = [x / nv for x in vv]
            ca = max(-1.0, min(1.0, (la * la + d * d - lb * lb) / (2 * la * d)))
            sa = math.sqrt(1 - ca * ca)
            B2 = [A[k] + la * (ca * uu[k] + sa * vv[k]) for k in range(3)]
            T2 = [A[k] + d * uu[k] for k in range(3)]
            r1 = align(ab, [B2[k] - A[k] for k in range(3)])
            wa = mul(r1, bw[a])
            bc = [sum(r1[k][j] * (C[j] - B[j]) for j in range(3)) for k in range(3)]
            r2 = align(bc, [T2[k] - B2[k] for k in range(3)])
            wb = mul(r2, mul(r1, bw[b]))
            pa = n[a].parent
            local[a] = mul(tr(bw[pa]) if pa >= 0 else [[1, 0, 0], [0, 1, 0], [0, 0, 1]], wa)
            local[b] = mul(tr(wa), wb)
            local[c] = mul(tr(wb), bw[c])
            bw[a], bw[b] = wa, wb


# ---------------------------------------------------------------- mounted units
# Map skeletons of riders hang the rider on the mount (horse/pegasus: hip_j > body_j > hip,
# wyvern: body_d > chest_d > body); battle skeletons keep two separate trees, horse_all or
# dragon_all and human_all, with the same joint names in both. Map names are compared in
# lower case (knights: rider arms shoulder_L.., horse legs shoulder_l..; "food_r" typo).
MOUNT_JOINTS = {
    "horse": [
        ("hip_j", "Hips", None, None), ("body_j", "Spine1", None, None), ("neck_j", "Neck", None, None),
        ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
        ("hand_l", "LeftHand", "@arm_l", None),
        ("shoulder_r", "RightArm", "arm_r", "RightForeArm"), ("arm_r", "RightForeArm", "hand_r", "RightHand"),
        ("hand_r", "RightHand", "@arm_r", None),
        ("thigh_l", "LeftUpLeg", "knee_l", "LeftLeg"), ("knee_l", "LeftLeg", "foot_l", "LeftFoot"),
        ("foot_l", "LeftFoot", "@knee_l", None),
        ("thigh_r", "RightUpLeg", "knee_r", "RightLeg"), ("knee_r", "RightLeg", "foot_r", "RightFoot"),
        ("foot_r", "RightFoot", "@knee_r", None),
        ("tail1", "Tale1", "tail2", "Tale3"), ("tail2", "Tale3", "tail3", "Tale5"), ("tail3", "Tale5", "@tail2", None),
        ("wing_l_1", "LeftWing1", "wing_l_2", "LeftWing2"), ("wing_l_2", "LeftWing2", "wing_l_3", "LeftWing4"),
        ("wing_l_3", "LeftWing4", "@wing_l_2", None),
        ("wing_r_1", "RightWing1", "wing_r_2", "RightWing2"), ("wing_r_2", "RightWing2", "wing_r_3", "RightWing4"),
        ("wing_r_3", "RightWing4", "@wing_r_2", None),
    ],
    "dragon": [
        ("body_d", "Hips", None, None), ("chest_d", "Spine2", None, None),
        ("neck1", "Neck", "neck2", "Neck1"), ("neck2", "Neck1", "neck3", "Neck2"), ("neck3", "Neck2", "@neck2", None),
        ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
        ("hand_l", "LeftHand", "@arm_l", None),
        ("shoulder_r", "RightArm", "arm_r", "RightForeArm"), ("arm_r", "RightForeArm", "hand_r", "RightHand"),
        ("hand_r", "RightHand", "@arm_r", None),
        ("wing_l1", "LeftWing_1", "wing_l2", "LeftWing_2"), ("wing_l2", "LeftWing_2", "wing_l3", "LeftWing_3"),
        ("wing_l3", "LeftWing_3", "@wing_l2", None),
        ("wing_r1", "RightWing_1", "wing_r2", "RightWing_2"), ("wing_r2", "RightWing_2", "wing_r3", "RightWing_3"),
        ("wing_r3", "RightWing_3", "@wing_r2", None),
        ("thigh_l", "LeftUpLeg", "knee_l", "LeftLeg"), ("knee_l", "LeftLeg", "foot_l", "LeftFoot"),
        ("foot_l", "LeftFoot", "@knee_l", None),
        ("thigh_r", "RightUpLeg", "knee_r", "RightLeg"), ("knee_r", "RightLeg", "foot_r", "RightFoot"),
        ("foot_r", "RightFoot", "@knee_r", None),
        ("tail1", "Tale1", "tail2", "Tale3"), ("tail2", "Tale3", "tail3", "Tale5"), ("tail3", "Tale5", "@tail2", None),
    ],
}
RIDER_JOINTS = [
    ("hip", "Hips", None, None), ("body", "Hips", None, None), ("waist", "Spine", None, None),
    ("chest", "Spine1", None, None), ("head", "Neck", None, None),
    ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
    ("hand_l", "LeftHand", "@arm_l", None),
    ("shoulder_r", "RightArm", "arm_r", "RightForeArm"), ("arm_r", "RightForeArm", "hand_r", "RightHand"),
    ("hand_r", "RightHand", "@arm_r", None),
    ("thigh_l", "LeftUpLeg", "knee_l", "LeftLeg"), ("knee_l", "LeftLeg", "foot_l", "LeftFoot"),
    ("foot_l", "LeftFoot", "@knee_l", None),
    ("thigh_r", "RightUpLeg", "knee_r", "RightLeg"), ("knee_r", "RightLeg", "foot_r", "RightFoot"),
    ("foot_r", "RightFoot", "@knee_r", None),
]


def _subtree(scene, root):
    out, stack = set(), [root]
    while stack:
        i = stack.pop()
        out.add(i)
        c = scene.nodes[i].child
        while c >= 0:
            stack.append(c)
            c = scene.nodes[c].next
    return out


def mount_kind(mscene, bscene):
    names = {n.name for n in mscene.nodes}
    bnames = {n.name for n in bscene.nodes}
    if "human_all" not in bnames:
        return None
    if "hip_j" in names and "horse_all" in bnames:
        return "horse"
    if "body_d" in names and "dragon_all" in bnames:
        return "dragon"
    return None


class MountRetarget(Retarget):
    def __init__(self, mscene, bscene, base, kind):
        self.m, self.b = mscene, bscene
        self.mrest = map_world(mscene)
        self.brest = bscene.world_matrices()
        mroot = {n.name: n.index for n in mscene.nodes}
        rider_root = mroot.get("hip") if kind == "horse" else mroot.get("body")
        rider_m = _subtree(mscene, rider_root) if rider_root is not None else set()
        mount_m = set(range(len(mscene.nodes))) - rider_m
        broot = {n.name: n.index for n in bscene.nodes}
        rider_b = _subtree(bscene, broot["human_all"])
        mount_b = _subtree(bscene, broot["horse_all" if kind == "horse" else "dragon_all"])

        def names(scene, sub, norm):
            d = {}
            for i in sorted(sub):
                k = scene.nodes[i].name
                if norm:
                    k = k.lower().replace("food", "foot")
                d[k] = i   # duplicates (pegasus rider "chest" > "chest"): the deeper one wins
            return d
        self.pairs = []
        self.mi, self.bi = {}, {}
        for joints, ms, bs in ((MOUNT_JOINTS[kind], mount_m, mount_b), (RIDER_JOINTS, rider_m, rider_b)):
            mi, bi = names(mscene, ms, True), names(bscene, bs, False)
            cs = {}
            for mj, bj, mc, bc in joints:
                if mj not in mi or bj not in bi or any(p[1] == bi[bj] for p in self.pairs):
                    continue
                c = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
                if mc and mc.startswith("@"):
                    c = cs.get(mc[1:], c)
                elif mc and mc in mi and bc in bi:
                    dm = [a - b for a, b in zip(pos(self.mrest[mi[mc]]), pos(self.mrest[mi[mj]]))]
                    db = [a - b for a, b in zip(pos(self.brest[bi[bc]]), pos(self.brest[bi[bj]]))]
                    c = align(db, dm)
                cs[mj] = c
                self.pairs.append((mi[mj], bi[bj], c))
        mount_root_m = mroot.get("hip_j" if kind == "horse" else "body_d")
        mount_hips = min((i for i in mount_b if bscene.nodes[i].name == "Hips"), default=None)
        rider_hips = min((i for i in rider_b if bscene.nodes[i].name == "Hips"), default=None)
        mh = pos(self.mrest[mount_root_m])[1] if mount_root_m is not None else 0.0
        self.hscale = pos(self.brest[mount_hips])[1] / mh if mount_hips is not None and abs(mh) > 1e-3 else 1.0
        # base translations: the battle idle's riding pose (rider sits on the mount), not the bind
        # pose (rider standing at the origin)
        b0 = base.sample(base.start_frame) if base is not None else {}

        def base_t(bi):
            v = list(bscene.nodes[bi].values[6:9])
            for ch, x in b0.get(bi, {}).get("values", {}).items():
                if 6 <= ch <= 8:
                    v[ch - 6] = x
            return v
        self.roots = []
        if mount_root_m is not None and mount_hips is not None:
            self.roots.append((mount_root_m, mount_hips, base_t(mount_hips)))
        if rider_root is not None and rider_hips is not None:
            self.roots.append((rider_root, rider_hips, base_t(rider_hips)))
        # the rider is tiny next to the battle mount on the map (Enzo): scale the rider tree at
        # its hips (constant scale channels on that track; skinning follows the bone matrices)
        self.fold_wings = False
        # wyverns are drawn at WYVERN_SIZE: their riders get scaled up to infantry height (Enzo)
        rs = FOOT_SIZE / WYVERN_SIZE if kind == "dragon" else RIDER_SCALE
        self.scaled = {rider_hips: rs} if rider_hips is not None else {}
        self._finish(base)


# ---------------------------------------------------------------- laguz beast / dragon forms
# Transformed laguz have their own map folders (bea_ti, bird_ha, dragon_w, ...) and battle
# models without hands (tiger, hawk, ddraW). Joint lists per body type; right side mirrored.
def _mirror(js):
    out = list(js)
    for mj, bj, mc, bc in js:
        r = lambda x: x if x is None else (x.replace("_l", "_r").replace("L_", "R_").replace("Left", "Right"))
        if any(k in (mj or "") for k in ("_l", "L_")):
            out.append((r(mj), r(bj), r(mc) if mc and not mc.startswith("@") else ("@" + r(mc[1:]) if mc else None), r(bc)))
    return out


BEAST_JOINTS = {
    "beast": _mirror([
        ("hip", "Hips", None, None), ("Bodyup_J0", "Spine1", None, None), ("Bodyup_J1", "Neck", None, None),
        ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
        ("hand_l", "LeftHand", "@arm_l", None),
        ("thigh_l", "LeftUpLeg", "knee_l", "LeftLeg"), ("knee_l", "LeftLeg", "foot_l", "LeftFoot"),
        ("foot_l", "LeftFoot", "toe_l", "LeftToeBase"), ("toe_l", "LeftToeBase", "@foot_l", None),
        ("tail1", "Tale1", "tail2", "Tale3"), ("tail2", "Tale3", "tail3", "Tale5"), ("tail3", "Tale5", "@tail2", None),
    ]),
    "bird": _mirror([
        ("Body_J", "Hips", None, None),
        ("L_wing1", "LeftWing1", "L_wing2", "LeftWing6"), ("L_wing2", "LeftWing6", "L_wing3", "LeftWing2"),
        ("L_wing3", "LeftWing2", "L_wing4", "LeftWing3"), ("L_wing4", "LeftWing3", "L_wing5", "LeftWing4"),
        ("L_wing5", "LeftWing4", "@L_wing4", None),
        ("Feather_tail_J1", "tale_0", "Feather_tail_J2", "tale_1"),
    ]),
    "dragon": _mirror([
        ("hip", "Hips", None, None), ("bleast", "Spine2", None, None),
        ("neck1", "Neck", "neck2", "Neck1"), ("neck2", "Neck1", "@neck1", None),
        ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
        ("hand_l", "LeftHand", "@arm_l", None),
        ("wing1_l", "LeftWing_1", "wing2_l", "LeftWing_2"), ("wing2_l", "LeftWing_2", "wing3_l", "LeftWing_3"),
        ("wing3_l", "LeftWing_3", "@wing2_l", None),
        ("tight_l", "LeftUpLeg", "knee_l", "LeftLeg"), ("knee_l", "LeftLeg", "heel_l", "LeftFoot"),
        ("heel_l", "LeftFoot", "toe_l", "LeftToeBase"), ("toe_l", "LeftToeBase", "@heel_l", None),
    ]),
}
_LEGS = [
    ("shoulder_l", "LeftArm", "arm_l", "LeftForeArm"), ("arm_l", "LeftForeArm", "hand_l", "LeftHand"),
    ("hand_l", "LeftHand", "@arm_l", None),
    ("thigh_l", "LeftUpLeg", "knee_l", "LeftLeg"), ("knee_l", "LeftLeg", "foot_l", "LeftFoot"),
    ("foot_l", "LeftFoot", "toe_l", "LeftToeBase"), ("toe_l", "LeftToeBase", "@foot_l", None),
    ("tail1", "Tale1", "tail2", "Tale3"), ("tail2", "Tale3", "tail3", "Tale5"), ("tail3", "Tale5", "@tail2", None),
]
# cats (hip > body > chest > head) and the lion king (body > chest > Face_J0)
BEAST_JOINTS["cat"] = _mirror([("hip", "Hips", None, None), ("body", "Spine", None, None),
                               ("chest", "Spine2", None, None), ("head", "Neck", None, None)] + _LEGS)
BEAST_JOINTS["lion"] = _mirror([("body", "Hips", None, None), ("chest", "Spine2", None, None),
                                ("Face_J0", "Neck", None, None)] + _LEGS)
# herons: no LeftWing6 in the battle wing chain, long neck
BEAST_JOINTS["heron"] = _mirror([
    ("Body_J", "Hips", None, None),
    ("Neck_J", "Neck", "Neck_J2", "Neck1"), ("Neck_J2", "Neck1", "Neck_J4", "Neck2"), ("Neck_J4", "Neck2", "@Neck_J2", None),
    ("L_wing1", "LeftWing1", "L_wing2", "LeftWing2"), ("L_wing2", "LeftWing2", "L_wing3", "LeftWing3"),
    ("L_wing3", "LeftWing3", "L_wing4", "LeftWing4"), ("L_wing4", "LeftWing4", "L_wing5", "LeftWing5"),
    ("L_wing5", "LeftWing5", "@L_wing4", None),
    ("Feather_tail_J1", "tale_0", "Feather_tail_J2", "tale_1"),
])
BEAST_ROOT = {"beast": "hip", "bird": "Body_J", "dragon": "hip", "cat": "hip", "lion": "body", "heron": "Body_J"}


def extent_ratio(mscene, bscene):
    """largest skinning-joint extent of the map skeleton / of the battle skeleton"""
    def ext(sc):
        W = sc.world_matrices()
        P = [pos(W[n.index]) for n in sc.nodes if n.file_flags & 2]
        return max(max(p[k] for p in P) - min(p[k] for p in P) for k in range(3)) if P else 1.0
    b = ext(bscene)
    return ext(mscene) / b if b > 1e-3 else 1.0


def beast_kind(mscene, bscene):
    names = {n.name for n in mscene.nodes}
    if any(n.name in ("_r_hand_", "_l_hand_") for n in bscene.nodes):
        return None
    if "Bodyup_J0" in names:
        return "beast"
    if "Body_J" in names and "L_wing1" in names:
        return "bird" if any(n.name == "LeftWing6" for n in bscene.nodes) else "heron"
    if "thigh_l" in names and "tail1" in names and "Face_J0" in names:
        return "lion"
    if "thigh_l" in names and "tail1" in names and "hip" in names:
        return "cat"
    if "bleast" in names:
        return "dragon"
    return None


def unwrap(seq):
    out, prev = [], None
    for v in seq:
        if prev is not None:
            while v - prev > 180:
                v -= 360
            while v - prev < -180:
                v += 360
        out.append(v)
        prev = v
    return out


unwrap = gmodel._FAST.get("unwrap", unwrap)


# ---------------------------------------------------------------- .ga writer (s16 keys)
def write_ga(src, tracks, start, end, frames=None):
    """src: original GAnim (header values, event blocks); tracks: [(node, flags, {ch: [v per frame]})]"""
    # the game blends two motions joint by joint and expects both in the skeleton's order: out of
    # order the pose went astray during the blend and jumped at its end (Enzo 2026-12-26)
    tracks = sorted(tracks, key=lambda t: t[0])
    frames = frames or list(range(start, end + 1))
    tbuf, cbuf, kbuf = bytearray(), bytearray(), bytearray()
    ncurve = nkey = 0
    buf = bytearray(4 * len(frames) + 4)
    at = ctypes.addressof(ctypes.c_char.from_buffer(buf))
    for node, flags, chans in tracks:
        tbuf += struct.pack(">IIII", node, flags, ncurve, len(chans))
        for ch in sorted(chans):
            vals = chans[ch]
            fast = _curve(vals, frames, at) if _curve and type(vals) is list and vals else None
            if fast:
                shift, last, n, raw = fast
                cbuf += struct.pack(">HBBHHI", ch, shift, 0, last, n, nkey)
                kbuf += raw
                nkey += n
                ncurve += 1
                continue
            mx = max(abs(v) for v in vals) or 1.0
            shift = 0
            while shift < 15 and mx * (1 << (shift + 1)) < 32000:
                shift += 1
            keys = []
            for f, v in zip(frames, vals):
                raw = int(round(v * (1 << shift)))
                if keys and len(keys) >= 2 and keys[-1][1] == raw and keys[-2][1] == raw:
                    keys[-1] = (f, raw)   # flat run: move the last key
                else:
                    keys.append((f, raw))
            cbuf += struct.pack(">HBBHHI", ch, shift, 0, keys[-1][0], len(keys), nkey)
            for f, raw in keys:
                kbuf += struct.pack(">hh", f, raw)
            nkey += len(keys)
            ncurve += 1
    curves_off = 0x30 + len(tbuf)
    keys_off = curves_off + len(cbuf)
    body = bytearray(0x30) + tbuf + cbuf + kbuf
    while len(body) % 32:
        body.append(0)
    raw = src.raw
    ev_off = 0
    kept = []
    if src.has_events and src.event_off:
        # copy the event region (list nodes + blocks, after the keys in every map motion)
        lo = src.event_off
        for t, p in src.events:
            lo = min(lo, p)
        delta = len(body) - lo
        tail = bytearray(raw[lo:])
        # keep only the event blocks (type 5: sounds, hit timing). Type 0 (node visibility, scale
        # 0 by node index, fn_8000DB10), 6 and 9 (material alpha / UV by material index) name
        # nodes and materials of the MAP model: on the battle model they hid wings and hands.
        kept = []
        o = src.event_off
        while o:
            typ, ptr, nxt = struct.unpack_from(">III", raw, o)
            if typ == 5:
                kept.append((o, typ, ptr))
            o = nxt
        for k, (o, typ, ptr) in enumerate(kept):
            nxt = kept[k + 1][0] + delta if k + 1 < len(kept) else 0
            struct.pack_into(">III", tail, o - lo, typ, ptr + delta, nxt)
        if kept:
            ev_off = kept[0][0] + delta
            body += tail
    struct.pack_into(">IIB3xIIiiIIIII", body, 0, ev_off, 0, len(kept) if ev_off else 0, src.flags,
                     src.unk10, start, end, len(tracks), 0x30, curves_off, 0, keys_off)
    return bytes(body)


def retarget_anim(rt, anim, ik=False, step=1):
    """step: a key every step frames (the last frame always), the game goes straight between them"""
    start, end = anim.start_frame, anim.end_frame
    per, trans, scl = {}, {}, {}
    rt._cloth_kept = {}   # what stays the same during a motion (retarget_map._cloth)
    frames = rt.frames = [f for f in range(start, end) if (f - start) % step == 0] + [end]
    for f in frames:
        out, tr_ = rt.frame(anim.sample(f, True), ik)
        for i, v in getattr(rt, "frame_scale", {}).items():
            scl.setdefault(i, []).append(v)
        for i, e in out.items():
            if i in per:
                per[i].append(e)
            else:
                per[i] = [e]
        for i, t in tr_.items():
            if i in trans:
                trans[i].append(t)
            else:
                trans[i] = [t]
    rt._cloth_kept = None
    for d in (per, trans):   # per joint the three channels' values
        for i, v in d.items():
            d[i] = [[e[k] for e in v] for k in range(3)]
    tracks = []
    beat = rt.beat(trans, per) if getattr(rt, "beat", None) else {}   # joints with a motion of their own
    for i, (fl, ch) in sorted(beat.items()):
        tracks.append((i, fl, ch))
    for i in sorted((set(per) | set(trans) | set(scl)) - set(beat)):
        chans = {}
        if i in per:
            chans.update({3 + k: unwrap(per[i][k]) for k in range(3)})
        if i in trans:
            chans.update({6 + k: trans[i][k] for k in range(3)})
        flags = (0x10 if i in per else 0) | (0x20 if i in trans else 0)
        if i in getattr(rt, "scaled", {}):
            chans.update({k: [rt.scaled[i]] * len(frames) for k in range(3)})
            flags |= 0x8
        elif i in scl:
            chans.update({k: scl[i] for k in range(3)})
            flags |= 0x8
        tracks.append((i, flags, chans))
    n = len(frames)
    for i, t in sorted(rt.held.items()):
        if i in beat:
            continue
        tracks.append((i, t["flags"], {ch: [v] * n for ch, v in t["values"].items()}))
    return write_ga(anim, tracks, start, end, frames)


def motions(files, mid):
    d = os.path.join(files, "ymu", mid)
    out = {}
    for n, b in pack.open_file(os.path.join(d, "pack.cmp")).items():
        if n.endswith(".ga"):
            out[n] = b
    for n in sorted(os.listdir(d)):
        if n.endswith(".ga"):
            out[n] = open(os.path.join(d, n), "rb").read()
    return out


# ---------------------------------------------------------------- map model -> battle model
def _str(b, off):
    try:
        return b.str_at_ptr(off) if off in b.pointer_set else None
    except Exception:
        return None


# Enzo (2026-12-10): Izuka's map model looks better than his battle model -> keeps it
KEEP_MAP = {"summoner"}
# event folder -> plan key of the same unit's regular folder
EVENT_FOLDERS = {"thief2_s_no": "thief2_s", "armor_2_ta_ev": "armor_2_ta~"}


def build_mapping(files):
    """Like the game picks a battle unit, for every map model folder ymu/<dir>/:
    FE10Anim.cms FE10AnimData: AID -> map texture name (ymu/<dir>/<tex>.tpl);
    FE10Battle.cms FE10BAnimData: (AID, PID, JID) -> battle unit name (AID match, else the
    generic record of a class whose FE10Data animation set is that AID);
    FE10BUnit: battle unit -> zu/<model>/, FE10BTex: its textures (first = own army).
    Returns {dir: {"zu", "tex": {map tpl: battle tpl}, "aid", "unit"}}."""
    an = isbin.ISBin(__import__("lz10").load(os.path.join(files, "FE10Anim.cms")))
    bt = isbin.ISBin(__import__("lz10").load(os.path.join(files, "FE10Battle.cms")))
    jobs = fe10data.parse_jobs(fe10data.load(os.path.join(files, "FE10Data.cms")))
    aid_tex = {}
    for p in sorted(an.pointer_set):
        a = _str(an, p)
        if a and a.startswith("AID_") and p + 0x10 <= len(an.data):
            t = _str(an, p + 0xC)
            if t:
                aid_tex[a] = t
    end = min(o for n, o in bt.labels.items() if o > 0)
    banim = []
    for o in range(4, end - 0x13, 0x14):
        rec = [_str(bt, o + k) for k in (0, 4, 8, 0xC)]
        if rec[3]:
            banim.append(rec)
    by_aid, by_jid = {}, {}
    for aid, pid, jid, unit in banim:
        if aid and aid not in by_aid:
            by_aid[aid] = unit
        if jid and not aid and not pid and jid not in by_jid:
            by_jid[jid] = unit
    # a class record whose AID names no animation set of FE10Anim (Izuka: AID_SHAMAN2 +
    # JID_SUMMONER -> izka, while his map set is AID_SUMMONER): the record of that class
    for aid, pid, jid, unit in banim:
        if jid and aid and not pid and aid not in aid_tex and jid not in by_jid:
            by_jid[jid] = unit
    jid_of_aid = {}
    for j in jobs:
        if j.get("anim"):
            jid_of_aid.setdefault(j["anim"], []).append(j["jid"])
    ob, ot = bt.labels["FE10BUnit"], bt.labels["FE10BTex"]
    units, t, i = {}, ot + 4, 0
    while True:
        e = ob + 4 + 0x154 * i
        name, model = _str(bt, e), _str(bt, e + 4)
        if name is None:
            break
        n = bt.data[e + 0x14D]
        tex = [(_str(bt, t + 8 * k), _str(bt, t + 8 * k + 4)) for k in range(n)]
        t += 8 * n
        units[name] = (model, tex)
        i += 1

    # FE10BTex rows keyed by a PID (PID_JELD -> zu/solU/jeld.tpl): the unit's own colours in
    # the generic battle model (Jarod's purple Halberdier, Rommitana, Rao, Laberthon); the
    # PID comes from the person whose animation sets name the AID
    pids_of_aid, job_of_pid = {}, {}
    for pr in fe10data.parse_persons(fe10data.load(os.path.join(files, "FE10Data.cms"))):
        job_of_pid[pr["pid"]] = pr.get("job")
        for a2 in pr.get("anims") or []:
            if a2:
                pids_of_aid.setdefault(a2, []).append(pr["pid"])

    def btex(u, aid, zu, tx=None):
        rows = units[u][1]
        have = [v for k, v in rows if v and os.path.exists(os.path.join(files, "zu", zu, v + ".tpl"))]
        pids = pids_of_aid.get(aid, [])
        own = next((v for k, v in rows if k in pids and v in have), None)
        if own:
            return own
        # army colour by the map texture's suffix (knight_sp_d -> knilL_d), if the unit lists it
        suf = "_" + tx.rsplit("_", 1)[1] if tx and "_" in tx else None
        if suf and zu + suf in have:
            return zu + suf
        return have[0] if have else None

    def unit_of(aid):
        if aid in by_aid:
            return by_aid[aid]
        for jid in jid_of_aid.get(aid, []):
            if jid in by_jid:
                return by_jid[jid]
        return None

    def unit_by_pid(aid):
        # a named unit's set without a battle record of its own (AID_SOLDIER_2_J, Jarod): the
        # game takes the generic record of the person's class (only adds textures to a folder
        # another set already maps; the person's class here is the one FE10Data starts with)
        for pid in pids_of_aid.get(aid, []):
            if job_of_pid.get(pid) in by_jid:
                return by_jid[job_of_pid[pid]]
        return None
    ymu = os.path.join(files, "ymu")
    out = {}
    for d in sorted(os.listdir(ymu)):
        if not os.path.exists(os.path.join(ymu, d, "pack.cmp")):
            continue
        tpls = {f[:-4] for f in os.listdir(os.path.join(ymu, d)) if f.endswith(".tpl")}
        for n, _ in pack.open_file(os.path.join(ymu, d, "pack.cmp")).items():
            if n.endswith(".tpl"):
                tpls.add(n[:-4])
        cands = []
        for aid, tx in aid_tex.items():
            if tx in tpls:
                u = unit_of(aid)
                if u in units and units[u][0] and os.path.exists(os.path.join(files, "zu", units[u][0], "pack.cmp")):
                    # prefer the animation set named like the folder (armor_2_ta: AID_ARMOR2_TA,
                    # Tauroneo, not the generic AID_ARMOR2 that shares the folder)
                    named = aid[4:].replace("_", "").lower() == d.replace("_", "").lower()
                    cands.append((not named, tx != d, aid, tx, u))
        if not cands:
            continue
        cands.sort()
        _, _, aid, tx, u = cands[0]
        zu = units[u][0]
        texmap = {}
        for _, _, a2, tx2, u2 in cands:
            if units[u2][0] == zu and tx2 not in texmap:
                bt_tex = btex(u2, a2, zu, tx2)
                if bt_tex:
                    texmap[tx2] = bt_tex
        for a2, tx2 in sorted(aid_tex.items()):
            if tx2 in tpls and tx2 not in texmap and unit_of(a2) is None:
                u2 = unit_by_pid(a2)
                if u2 in units and units[u2][0] == zu:
                    bt_tex = btex(u2, a2, zu, tx2)
                    if bt_tex:
                        texmap[tx2] = bt_tex
        # colour variants without an animation set of their own (archer1_b, ...): the battle
        # texture with the same suffix (arcL_b) if there is one, else the main one
        main_tex = texmap.get(tx) or next(iter(texmap.values()), None)
        for t2 in sorted(tpls):
            if not main_tex:
                break
            suf = t2[len(d):] if t2.startswith(d) else ""
            # "_re" = Crimean rebels on the map, "_h" in the battle data (PID_REBELLION*)
            alt = zu + ("_h" if suf == "_re" else suf)
            if suf and os.path.exists(os.path.join(files, "zu", zu, alt + ".tpl")):
                texmap[t2] = alt
            elif t2 not in texmap:
                texmap[t2] = main_tex
        # a folder shared by a named unit and generic ones (armor_2_ta: Tauroneo + generic
        # generals): picked by the folder name, only the named unit's own textures get the
        # battle model; every other unit of the folder keeps its map model ("only")
        named_pick = not cands[0][0] and "一般" not in u   # "一般" = generic in the unit names
        own = {tx2 for _, _, a2, tx2, u2 in cands if units[u2][0] == zu}
        only = named_pick and any(units[u2][0] != zu for _, _, a2, tx2, u2 in cands)
        if only:
            # the generic units of the folder (generic generals in Tauroneo's folder) get the
            # battle model of their own class (Enzo: every enemy with a battle model); the named
            # unit's set goes to the virtual folder ymu/<dir>~/ (units.txt key "<dir>~")
            # (only generic classes: Fiona's and Geoffrey's folders share textures of two named
            # units and keep the named-only plan)
            gen = [c for c in cands if units[c[4]][0] != zu and "一般" in c[4]]
            if not gen:
                out[d + "~"] = {"zu": zu, "tex": {k: v for k, v in texmap.items() if k in own}, "aid": aid,
                                "unit": u, "only": True, "dir": d}
                continue
            gen.sort()
            gzu = units[gen[0][4]][0]
            gtex = {}
            for _, _, a2, tx2, u2 in gen:
                if units[u2][0] == gzu and tx2 not in gtex:
                    bt_tex = btex(u2, a2, gzu, tx2)
                    if bt_tex:
                        gtex[tx2] = bt_tex
            gmain = next(iter(gtex.values()), None)
            for t2 in sorted(tpls):
                if t2 not in own and t2 not in gtex and gmain:
                    gtex[t2] = gmain
            out[d] = {"zu": gzu, "tex": gtex, "aid": gen[0][2], "unit": gen[0][4], "only": False}
            out[d + "~"] = {"zu": zu, "tex": {k: v for k, v in texmap.items() if k in own}, "aid": aid,
                            "unit": u, "only": True, "dir": d}
            continue
        out[d] = {"zu": zu, "tex": texmap, "aid": aid, "unit": u, "only": only}
        # named units with their own battle model in a folder the generic ones lead (Aran,
        # PID_BRAD, AID_SOLDIER_BL in soldier1: zu/solLb; with the generic solL he wore red
        # Begnion armour): only their textures get it, from the virtual folder ymu/<dir>~/
        named = [c for c in cands if units[c[4]][0] != zu and "一般" not in c[4]]
        if named and not only:
            nzu = units[named[0][4]][0]
            ntex = {}
            for _, _, a2, tx2, u2 in named:
                if units[u2][0] == nzu and tx2 not in ntex:
                    bt_tex = btex(u2, a2, nzu, tx2)
                    if bt_tex:
                        ntex[tx2] = bt_tex
            if ntex:
                out[d + "~"] = {"zu": nzu, "tex": ntex, "aid": named[0][2], "unit": named[0][4],
                                "only": True, "dir": d}
    # event-only folders of a named unit (cutscene models: Sothe without weapons, Tauroneo in the
    # 1-8 tent talk): the battle model of the unit's regular folder, every texture of the event
    # folder onto its main battle texture
    for d, src in EVENT_FOLDERS.items():
        if d in out or src not in out or not os.path.exists(os.path.join(ymu, d, "pack.cmp")):
            continue
        p = out[src]
        main = next(iter(p["tex"].values()), p["zu"])
        tex = {f[:-4]: main for f in os.listdir(os.path.join(ymu, d)) if f.endswith(".tpl")}
        out[d] = {"zu": p["zu"], "tex": tex, "aid": p["aid"], "unit": p["unit"], "only": False}
    for d in KEEP_MAP:
        out.pop(d, None)
    return out


def battle_paks(files, zu):
    d = os.path.join(files, "zu", zu)
    return sorted((f[:-4] for f in os.listdir(d) if f.endswith(".pak")), key=lambda w: (w in ("ms", "no"), w))


# ---------------------------------------------------------------- check image (stick figures)
def sheet(path, items):
    """items: [(scene, pose, scale)] drawn as stick figures, front view, one cell each"""
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "port", "playtest"))
    import img
    cw, ch = 200, 260
    W, H = cw * len(items), ch
    px = bytearray(b"\xff" * (W * H * 3))

    def put(x, y, col):
        if 0 <= x < W and 0 <= y < H:
            o = (y * W + x) * 3
            px[o:o + 3] = col

    def line(a, b, col):
        n = int(max(abs(b[0] - a[0]), abs(b[1] - a[1]))) + 1
        for t in range(n + 1):
            put(int(a[0] + (b[0] - a[0]) * t / n), int(a[1] + (b[1] - a[1]) * t / n), col)
    for k, (scene, pose, s, side) in enumerate(items):
        w = map_world(scene, pose)
        for n in scene.nodes:
            if n.parent < 0 or not (n.file_flags & 0x2):
                continue
            pa, pb = pos(w[n.parent]), pos(w[n.index])
            if scene.nodes[n.parent].parent < 0:
                continue
            ax = 2 if side else 0
            a = (k * cw + cw / 2 + pa[ax] * s, ch - 10 - pa[1] * s)
            b = (k * cw + cw / 2 + pb[ax] * s, ch - 10 - pb[1] * s)
            line(a, b, b"\x20\x40\xc0" if not side else b"\xc0\x40\x20")
    img.write_png(img.Img(W, H, bytes(px)), path)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("out")
    ap.add_argument("--files", default=os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                                     "..", "..", "orig", "RFEE01", "files"))
    ap.add_argument("--units", help="only these: <map model>=<battle model>[:<weapon pak>],... "
                                    "(default: every map model the battle data maps)")
    ap.add_argument("--only", help="comma list of map models (with the automatic mapping)")
    ap.add_argument("--min-joints", type=int, default=12,
                    help="skip models with fewer mapped joints (beasts, dragons, mounts)")
    ap.add_argument("--sheet", help="PNG with stick figures (map motion vs retargeted) for a check")
    ap.add_argument("--sheet-motion", default="wait_1.ga")
    a = ap.parse_args()
    figs = []
    if a.units:
        todo = {}
        for item in a.units.split(","):
            mid, bid = item.split("=")
            todo[mid] = {"zu": bid.partition(":")[0], "tex": {}, "pak": bid.partition(":")[2]}
    else:
        todo = build_mapping(a.files)
        if a.only:
            todo = {k: v for k, v in todo.items() if k.rstrip("~") in a.only.split(",")}
    os.makedirs(a.out, exist_ok=True)
    lines = []
    for mid, m in sorted(todo.items()):
        bid = m["zu"]
        mdir = m.get("dir", mid)   # "<dir>~": named unit of a shared folder (virtual folder in the port)
        try:
            ms = gmodel.GScene(pack.open_file(os.path.join(a.files, "ymu", mdir, "pack.cmp")).get("skeleton.g"))
            bs = gmodel.GScene(pack.open_file(os.path.join(a.files, "zu", bid, "pack.cmp")).get("skeleton.g"))
        except Exception as e:  # noqa: BLE001
            print("%s <- %s: skipped (%s)" % (mid, bid, e))
            continue
        paks = ([m["pak"]] if m.get("pak") else []) + [p for p in battle_paks(a.files, bid) if p != "no"] + ["no"]
        if any(n.name == "_bwu_" for n in ms.nodes) and "bw" in paks:
            # map archers hold a bow: the bow motions (Shinon's battle model also has "bg")
            paks.insert(0, "bw")
        base, weapon = None, ""
        for w in paks:
            pk = os.path.join(a.files, "zu", bid, w + ".pak")
            if os.path.exists(pk):
                try:
                    base = gmodel.GAnim(pack.Pack(open(pk, "rb").read()).get("pois_%s.ga" % w))
                    weapon = w
                    break
                except KeyError:
                    pass
        bkind = beast_kind(ms, bs)
        if not bkind and not any(n.name in ("_r_hand_", "_l_hand_") for n in bs.nodes):
            print("%s <- %s: skipped (no hand nodes and no known beast skeleton: keeps the map model)" % (mid, bid))
            continue
        try:
            kind = mount_kind(ms, bs)
            if bkind:
                rt = Retarget(ms, bs, base, BEAST_JOINTS[bkind], (BEAST_ROOT[bkind], "Hips"))
            elif kind:
                rt = MountRetarget(ms, bs, base, kind)
            else:
                sh = None
                wp = None
                try:
                    mp = pack.open_file(os.path.join(a.files, "ymu", mdir, "pack.cmp"))
                    bp = pack.open_file(os.path.join(a.files, "zu", bid, "pack.cmp"))
                    mmodel = gmodel.GModel(mp.get("body.gs"))
                    sh = (map_shield(ms, mmodel, ms.world_matrices()),
                          battle_shield(bs, gmodel.GModel(bp.get("body.gs")), base))
                    wp = map_weapon(ms, mmodel, ms.world_matrices())
                except Exception as e:  # noqa: BLE001
                    print("  %s: no shield check (%s)" % (mid, e))
                rt = Retarget(ms, bs, base, shields=sh, weapon=wp)
        except Exception as e:  # noqa: BLE001
            print("%s <- %s: skipped (%s)" % (mid, bid, e))
            continue
        if len(rt.pairs) < a.min_joints:
            print("%s <- %s: skipped (%d joints mapped)" % (mid, bid, len(rt.pairs)))
            continue
        od = os.path.join(a.out, mid)
        os.makedirs(od, exist_ok=True)
        n = 0
        for name, raw in motions(a.files, mdir).items():
            try:
                anim = gmodel.GAnim(raw)
                # walk clips: feet on the map footprints (frame(ik=True), _foot_ik)
                rt.javelin_clip = isinstance(rt, Retarget) and rt.javelin_turned(anim)
                data = retarget_anim(rt, anim, name.startswith(("move", "walk")))
                gmodel.GAnim(data)   # parses
            except Exception as e:  # noqa: BLE001
                print("  %s/%s: %s" % (mid, name, e))
                continue
            open(os.path.join(od, name), "wb").write(data)
            n += 1
            if a.sheet and name == a.sheet_motion and len(figs) < 18:
                mid_f = (anim.start_frame + anim.end_frame) // 2
                ra = gmodel.GAnim(data)
                for f in (anim.start_frame, mid_f):
                    figs.append((ms, anim.sample(f), 9, False))
                    figs.append((bs, ra.sample(f), 9 / rt.hscale, False))
        tex = ",".join("%s=%s" % kv for kv in sorted(m["tex"].items()))
        # size on the map: the battle model is drawn rt.hscale times smaller than the map model
        # (hip/mount heights), so it gets 1/hscale (1.8 for people, ~1.2 for riders)
        # one factor per kind keeps the battle models' own size differences (a general is bigger
        # than a myrmidon in battle and should stay so on the map): people 1.8 (map models are
        # ~1.8x the battle height on average), riders 1.15 (mounts are big in battle)
        size = MOUNT_SIZE if isinstance(rt, MountRetarget) else FOOT_SIZE
        if isinstance(rt, MountRetarget) and kind == "dragon":
            size = WYVERN_SIZE   # wyverns are long in battle: two tiles at the rider size
        if bkind:   # laguz beast forms: battle beasts are about as big as the map ones
            size = BEAST_SIZE
            if bkind in ("beast", "cat", "lion"):
                # quadrupeds: as big as the map beast relative to its skeleton extent (wolves
                # are longer on the map, their tail reaches into the next tile)
                size = max(BEAST_SIZE, BEAST_SIZE * extent_ratio(ms, bs))
                if bkind == "beast":   # wolves/tigers: the map beast's tail reaches into the
                    size *= 1.15       # next tile (Enzo, Volug)
        lines.append("%s=%s:%s*%.2f%s%s" % (mid, bid, weapon, size, "!" if m.get("only") else "",
                                            (";" + tex) if tex else ""))
        print("%s <- %s (%s): %d motions, %d joints mapped, %d held, hip scale %.3f" % (
            mid, bid, m.get("unit", ""), n, len(rt.pairs), len(rt.held), rt.hscale), flush=True)
    # units.txt: the map models this folder covers, for the port (battlemodels.cpp):
    # <map model>=<battle model>:<weapon pak>[*<scale>][!][;<map tpl>=<battle tpl>,...]
# "!": only units wearing one of the listed map textures get the battle model
    with open(os.path.join(a.out, "units.txt"), "w") as f:
        f.write("# generated by tools/mods/battle_retarget.py\n")
        f.write("\n".join(lines) + "\n")
    if a.sheet and figs:
        sheet(a.sheet, figs)


if __name__ == "__main__":
    main()
