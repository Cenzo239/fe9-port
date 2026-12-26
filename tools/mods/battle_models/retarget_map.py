#!/usr/bin/env python3
"""Map motions (ymu/<folder>/*.ga) retargeted onto a PoR battle skeleton (zu/<model>/).

Used by build_battle_models.py: units stand and walk on the map like the map models (the
battle idle is a combat stance with the weapon raised). The method is the FE10 port's
(tools/mods/battle_retarget.py there, copied here as battle_retarget.py: per frame the
model-space rotation change of each mapped map joint is applied to the matching battle joint
after turning the battle rest bone onto the map rest bone; unmapped battle joints hold the
battle idle's first frame; hips follow the map body scaled by the hip heights).

PoR map skeletons are rigid parts with names from three families (lord: hip1 / legl1 / arml1,
fighter: Hip / L_leg1 / R_arm1, armour: hidarimomo / hidari_ude), so the joints are found
from the structure: legs from the sole markers _s1_ / _s2_ up to their common ancestor (the
hips), arms from the hand joints (arml3, L_hand / R_hand, hidarite) up two parents, the chest
as the shoulders' parent, the head as the chest's face / head child.

  retarget_map.py FILES MAPFOLDER BATTLEMODEL [--sheet PNG] [--motion wait_SW.ga]

The FE10 port's battle_retarget.py and its formats (gmodel.py, isbin.py, fe10data.py) are
copied into this repository (battle_retarget.py here, the formats in tools/formats).
"""
import math
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "formats"))
sys.path.insert(1, HERE)
from lz10 import load  # noqa: E402
from pack import Pack  # noqa: E402
import gmodel  # noqa: E402  (from the FE10 port)
import battle_retarget as br  # noqa: E402  (from the FE10 port)

HAND = re.compile(r"^(arml3|hidarite\d*|[lr]_hand|hand|[lr]_arm3(_[lr])?)$", re.I)
WEAPON = re.compile(r"^_(sw|ax|ha|sp|ja|bw|kn|ex)1_$")
FACE = re.compile(r"^(face|head)", re.I)
# map motions played from the retarget; the others stay battle motions (fn_8004AFD4 hook)
RETARGET = ("wait", "move", "move2", "event")
# units also fight on the map as their map models do (Enzo 2026-12-25: the battle scene's motions
# are too wild there). "ready", the guard between the blows, is only seen in a fight. These copy the whole map pose: what keeps a standing or walking unit's arms,
# head or weapon in a chosen pose (HOLD_IDLE, ARM_*, WEAPON_UP, ..) would freeze a blow
FIGHT = ("ready", "atk1", "atk2", "crit", "crit2", "rod", "tackle", "escape", "damage", "dead", "magic1", "magic2")


def leaf(name):
    return re.split(r"[|:]", name)[-1]


def por_names(scene):
    """map joint keys of br.JOINTS (body, chest, head, shoulder_l, arm_l, hand_l, thigh_l, ...)
    for a PoR map skeleton"""
    W = br.map_world(scene)
    nodes = scene.nodes
    par = lambda i: nodes[i].parent  # noqa: E731
    first = {}
    for n in nodes:
        first.setdefault(leaf(n.name), n.index)
    out = {}
    legs = []
    for mk in ("_s1_", "_s2_"):
        i = first.get(mk)
        chain = []
        i = par(i) if i is not None else -1
        while i >= 0:
            chain.append(i)
            i = par(i)
        legs.append(chain)
    if not all(legs):
        return out
    for k, side in ((0, "L"), (1, "R")):
        # sole marker hung on the hips (beast_ti): the leg chain ends at <side>_foot
        f = first.get(side + "_foot")
        if f is not None and len(legs[k]) < 3:
            chain, i = [], f
            while i >= 0:
                chain.append(i)
                i = par(i)
            legs[k] = chain
    body = next((i for i in legs[0] if i in legs[1]), None)
    if body is None:
        return out
    out["body"] = body
    for ch in legs:
        ch = ch[:ch.index(body)]
        kept = []
        for i in ch:
            if kept and math.dist(br.pos(W[i]), br.pos(W[kept[-1]])) < 0.05:
                kept[-1] = i
            else:
                kept.append(i)
        if len(kept) < 3:
            continue
        side = "l" if br.pos(W[kept[0]])[0] > 0 else "r"
        knee = len(kept) // 2
        y = lambda j: br.pos(W[kept[j]])[1]  # noqa: E731
        if y(knee) > y(0) + 0.75 * (y(-1) - y(0)):
            # a hip helper above the thigh (sworder joint1 -> legl1 -> legl5, general_bl,
            # bird_crne): the middle joint is the thigh, so the battle knee got the thigh's
            # turn and the legs folded up into the skirt (#14 / #15, Enzo). The knee is the
            # joint nearest half the leg's height, the thigh the one above it
            mid = (y(0) + y(-1)) / 2
            knee = min(range(1, len(kept) - 1), key=lambda j: abs(y(j) - mid))
        out.update({"foot_" + side: kept[0], "knee_" + side: kept[knee], "thigh_" + side: kept[knee + 1]})

    def under(i, top):
        while i >= 0:
            if i == top:
                return True
            i = par(i)
        return False
    def arm(h):
        """hand -> (hand, elbow, shoulder) with zero-length helpers (locators at the joint)
        replaced by the joint above them, or None"""
        kept = [h]
        i = par(h)
        while i >= 0 and i != body and len(kept) < 3 + (len(kept) > 0):
            if math.dist(br.pos(W[i]), br.pos(W[kept[-1]])) < 0.05 and len(kept) > 1:
                if not nodes[kept[-1]].file_flags & 2:   # a skinned joint beats a locator
                    kept[-1] = i
            elif math.dist(br.pos(W[i]), br.pos(W[kept[-1]])) >= 0.05:
                kept.append(i)
            i = par(i)
        return tuple(kept[:3]) if len(kept) >= 3 and par(kept[2]) >= 0 else None
    hands = {}
    for n in nodes:
        if not HAND.match(leaf(n.name)):
            continue
        ch = arm(n.index)
        if not ch:
            continue
        h, e, s_ = ch
        side = "l" if br.pos(W[h])[0] > 0 else "r"
        ln = math.dist(br.pos(W[h]), br.pos(W[e])) + math.dist(br.pos(W[e]), br.pos(W[s_]))
        if side not in hands or ln > hands[side][0]:
            hands[side] = (ln, h, e, s_)
    if len(hands) < 2:
        # rigid skeletons without hand names (barbarian: pCube chains): going up from a weapon
        # marker, the shoulder is the first node with a sibling chain of three on the other side
        for n in nodes:
            if not WEAPON.match(leaf(n.name)):
                continue
            A = []
            i = par(n.index)
            while i >= 0 and i != body:
                A.append(i)
                i = par(i)
            found = False
            for k in range(2, len(A) - 1):
                sh, chest = A[k], A[k + 1]
                side = "l" if br.pos(W[A[k - 2]])[0] > 0 else "r"
                c = nodes[chest].child
                while c >= 0:
                    e2 = nodes[c].child
                    h2 = nodes[e2].child if e2 >= 0 else -1
                    if c != sh and h2 >= 0 and (br.pos(W[h2])[0] > 0) != (side == "l") \
                            and abs(br.pos(W[h2])[0]) > 0.3:
                        hands = {side: (0, A[k - 2], A[k - 1], sh), ("r" if side == "l" else "l"): (0, h2, e2, c)}
                        found = True
                        break
                    c = nodes[c].next
                if found:
                    break
            if found:
                break
    for side, (_, h, e, s) in hands.items():
        out.update({"hand_" + side: h, "arm_" + side: e, "shoulder_" + side: s})
    if len(hands) == 2:
        up = []
        i = par(hands["l"][3])
        while i >= 0:
            up.append(i)
            i = par(i)
        i = par(hands["r"][3])
        while i >= 0 and i not in up:
            i = par(i)
        chest = i
    if len(hands) == 2 and chest >= 0:
        if chest != body:
            out["chest"] = chest
        c, best = nodes[chest].child, None
        while c >= 0:
            if FACE.match(leaf(nodes[c].name)):
                best = c
                break
            c = nodes[c].next
        if best is not None:
            out["head"] = best
    return out


# laguz in beast / bird / dragon form: map joint -> battle joint by name (left side; the
# right side is built by side_r). (map, battle, map child, battle child) as br.JOINTS.
def _limb(m, b, mc=None, bc=None):
    return (m, b, mc, bc)


BEAST_JOINTS = {
    # tigers, lions (beast_ti, beast_li): front legs are the arms
    "beast": [
        _limb("Hip", "Hips"), _limb("Body", "Spine"), _limb("Bodyup_locator", "Spine2"),
        _limb("Face_locator", "Neck"),
        _limb("L_arm1", "LeftArm", "L_arm2", "LeftForeArm"), _limb("L_arm2", "LeftForeArm", "L_hand", "LeftHand"),
        _limb("L_hand", "LeftHand", "@L_arm2"),
        _limb("L_leg1", "LeftUpLeg", "L_leg2", "LeftLeg"), _limb("L_leg2", "LeftLeg", "L_leg3", "LeftFoot"),
        _limb("L_leg3", "LeftFoot", "L_foot", "LeftToeBase"), _limb("L_foot", "LeftToeBase", "@L_leg3"),
        _limb("Tail1", "Tail1", "Tail2", "Tail2"), _limb("Tail2", "Tail2", "Tail3", "Tail3"), _limb("Tail3", "Tail3", "@Tail2"),
    ],
    # hawks, ravens (falcon, crow), herons (heron, egret: L_talon)
    "bird": [
        _limb("Body_locator", "Hips"), _limb("Neck", "Neck", "Head", "Head"), _limb("Head", "Head", "@Neck"),
        _limb("L_leg1", "LeftUpLeg", "L_leg2", "LeftLeg"), _limb("L_leg2", "LeftLeg", "L_taron", "LeftFoot"),
        _limb("L_taron", "LeftFoot", "@L_leg2"),
        _limb("L_wing1", "l_wing_bone_01", "L_wing2", "l_wing_bone_02"),
        _limb("L_wing2", "l_wing_bone_02", "L_wing3", "l_wing_bone_03"),
        _limb("L_wing3", "l_wing_bone_03", "L_wing4", "l_wing_bone_04"),
        _limb("L_wing4", "l_wing_bone_04", "@L_wing3"),
        _limb("Feather_tail_J1", "Tail1", "Feather_tail_J2", "Tail2"),
    ],
    # dragons (dragon_re, dragon_wh)
    "dragon": [
        _limb("Hip_locator", "Hips"), _limb("Body_locator", "Spine1"),
        _limb("Neck_J1", "Neck", "Neck_J2", "Neck1"), _limb("Neck_J2", "Neck1", "Face", "Head"), _limb("Face", "Head", "@Neck_J2"),
        _limb("L_arm1", "LeftArm", "L_arm2", "LeftForeArm"), _limb("L_arm2", "LeftForeArm", "L_hand", "_l_hand_"),
        _limb("L_hand", "_l_hand_", "@L_arm2"),
        _limb("Wing_L_J1", "l_wing_bone_01", "Wing_L_J2", "l_wing_bone_02"),
        _limb("Wing_L_J2", "l_wing_bone_02", "Wing_L_J3", "l_wing_bone_03"), _limb("Wing_L_J3", "l_wing_bone_03", "@Wing_L_J2"),
        _limb("L_leg1", "LeftUpLeg", "L_leg2", "LeftLeg"), _limb("L_leg2", "LeftLeg", "L_foot", "LeftFoot"),
        _limb("L_foot", "LeftFoot", "L_footclaw", "LeftToeBase"), _limb("L_footclaw", "LeftToeBase", "@L_foot"),
        _limb("Tail_J1", "Tail1", "Tail_J2", "Tail2"), _limb("Tail_J2", "Tail2", "Tail_J3", "Tail3"),
        _limb("Tail_J3", "Tail3", "Tail_J4", "Tail4"), _limb("Tail_J4", "Tail4", "@Tail_J3"),
    ],
}
# cats (beast/: rigid pCube parts; x > 0 = left, +z = front). Both sides written out.
_CAT = [_limb("pCube5", "Hips"), _limb("pCylinder1", "Spine"), _limb("pCube1", "Spine2"), _limb("pPlane1", "Neck")]
for _s, _f, _b in (("Left", "pCube6", "pSphere1"), ("Right", "pCube12", "pSphere2")):
    _CAT += [
        _limb(_f, _s + "Arm", _f + "|pCube3", _s + "ForeArm"),
        _limb(_f + "|pCube3", _s + "ForeArm", _f + "|pCube3|pCube4", _s + "Hand"),
        _limb(_f + "|pCube3|pCube4", _s + "Hand", "@" + _f + "|pCube3"),
        _limb(_b, _s + "UpLeg", _b + "|pCube8", _s + "Leg"),
        _limb(_b + "|pCube8", _s + "Leg", _b + "|pCube8|pCube7", _s + "Foot"),
        _limb(_b + "|pCube8|pCube7", _s + "Foot", _b + "|pCube8|pCube7|pCube4", _s + "ToeBase"),
        _limb(_b + "|pCube8|pCube7|pCube4", _s + "ToeBase", "@" + _b + "|pCube8|pCube7"),
    ]
_CAT += [_limb("pCube9", "Tail1", "pCube10", "Tail2"), _limb("pCube10", "Tail2", "pCube11", "Tail3"),
         _limb("pCube11", "Tail3", "@pCube10")]
BEAST_JOINTS["cat"] = _CAT
BEAST_ROOT = {"beast": "Hip", "bird": "Body_locator", "dragon": "Hip_locator", "cat": "pCube5"}


def side_r(name):
    if name is None:
        return None
    at = name.startswith("@")
    n = name[1:] if at else name
    r = (n.replace("L_", "R_").replace("_L_", "_R_").replace("Wing_L", "Wing_R").replace("Left", "Right")
         .replace("_l_", "_r_").replace("l_wing_bone_01", "r_wing_bone_09").replace("l_wing_bone_", "r_wing_bone_"))
    return ("@" if at else "") + r


def beast_joints(kind, mscene, bscene):
    mn = {n.name for n in mscene.nodes}
    bn = {n.name for n in bscene.nodes}
    js = []
    for mj, bj, mc, bc in BEAST_JOINTS[kind]:
        if kind == "bird" and mj == "L_taron" and "L_talon" in mn:
            mj = "L_talon"
        if kind == "bird" and mc == "L_taron" and "L_talon" in mn:
            mc = "L_talon"
        bj = next((a for a in (bj,) + ALIASES.get(bj, ()) if a in bn), bj)
        bc = next((a for a in (bc,) + ALIASES.get(bc, ()) if a in bn), bc) if bc else bc
        js.append((mj, bj, mc, bc))
        if kind != "cat" and any(t in mj for t in ("L_", "_L_")):
            js.append((side_r(mj), side_r(bj), side_r(mc), side_r(bc)))
    return js


def beast_kind(mscene, bscene):
    """laguz form of a map skeleton paired with a battle skeleton without hand nodes"""
    mn = {n.name for n in mscene.nodes}
    if "Bodyup_locator" in mn and "L_leg3" in mn:
        return "beast"
    if "L_wing1" in mn and "Body_locator" in mn and "Neck" in mn:
        return "bird"
    if "Wing_L_J1" in mn and "Hip_locator" in mn and "Tail_J1" in mn:
        return "dragon"
    if "pCube6|pCube3|pCube4" in mn and "pSphere1|pCube8|pCube7" in mn and "pCube11" in mn:
        return "cat"
    return None


def open_pack(path):
    return Pack(load(path))


def battle_scene(files, model):
    """a battle model's skeleton (.g of its first pak)"""
    zdir = os.path.join(files, "zu", model)
    for p in sorted(os.listdir(zdir)):
        if p.endswith(".pak"):
            pk = Pack(open(os.path.join(zdir, p), "rb").read())
            g = next((n for n in pk.names() if n.endswith(".g")), None)
            if g:
                return gmodel.GScene(pk.get(g))
    return None


# a cape held as another model's cape hangs in its battle idle (round 5, Enzo: "Cape wie bei
# hero Ike": normal Ike's idle cape is blown about, the Hero's hangs down the back)
CAPE_FROM = {"reng": "heri"}
# held cape joints turned by this much ({joint: {channel 3 / 4 / 5: degrees}}): the metal pad on
# Ranger Ike's left shoulder (the Hero has none there) stuck out through the borrowed cape. Its left
# edge starts further out, the next joint turns back, so the rest hangs as before (Enzo 2026-12-26)
CAPE_TURN = {"reng": {"mantoL1": {3: 10.0}, "mantoL2": {3: -10.0}}}


# a cape eased back toward its bind pose (0 = the battle idle, 1 = the bind pose): the sages'
# battle idle spreads the cape like a bell (round 5, Enzo: Tormod, Bastian, the generic sage)
CAPE_CALM = {"sam1": 1.0, "sam2": 1.0, "sam3": 1.0,
             # Soren as sage: all his cloth calm (round 7: "fliegt immer noch verrückt herum")
             "sase": (0.8, r"cloth|hire|[Mm]antle|manto"),
             # Mist: the skirt hangs down (round 7: "immer noch hochgeschoben")
             "mist": (1.0, r"skirt")}   # Soren's sleeves (round 5, Enzo: "Ärmel fixen")


# arms kept in the battle idle (not mapped): the thieves' map arm holds the loot sack over the
# shoulder, without the sack the hand lay on the head (round 5, Enzo: Volke, Sothe); Soren's map
# arms hold the robe out (round 5: "Pose fixen")
# (sides, battle motion whose first frame is used; None: the battle idle). The thieves' idle
# raises the free fist, their run lets it hang
ARM_IDLE = {"thm1": (("Left",), "mirror"), "thm2": (("Left",), "mirror"),
            "mgse": (("Left", "Right"), "mirror"), "sase": (("Left", "Right"), "mirror")}   # Soren: arms down at his sides like the map model (round 7)


# the hanging arms swing against the legs in the walk (Enzo 2026-12-25 on Soren: "bewegen sich
# seine arme nicht"): how far, 1 = as far as the opposite foot
ARM_SWING = {"mgse": float(os.environ.get("BM_SWING_MGSE", "0.9"))}
# wings beat as in the battle idle, one beat per cycle of the map motion (Enzo 2026-12-25: the
# pegasi's wings stood still, the wyverns' folded through their body
# in the walk). model: motions whose wings are replaced
WING_BEAT = {**{m: ("wait", "move") for m in ("pek1", "fak1", "fak2", "elin")},
             **{m: ("move",) for m in ("drk1", "drk2", "drm1", "drm2")}}


def wing_beat(rt, bscene, base, anim, trans):
    """{wing joint: (flags, {channel: a value per frame})}: the battle idle's wing motion over
    the length of a map motion. The beat starts where the idle's body height fits the map
    motion's best (the body rises as the wings go down)"""
    joints = [n.index for n in bscene.nodes if re.search(r"(^|_)[lr]_(wing|feather)", n.name)]
    n, m = anim.end_frame - anim.start_frame, base.end_frame - base.start_frame
    root = next((n_.index for n_ in bscene.nodes if n_.name in ("prefix_Hips", "Hips") and n_.index in trans
                 and (n_.name == "prefix_Hips" or not mount_prefix(bscene))), None)
    if not joints or n < 2 or m < 2:
        return {}
    at = lambda u: base.sample(base.start_frame + (u % 1.0) * m)
    N = 24
    phase = 0.0
    if root is not None:
        idle = [at(k / N).get(root, {"values": {}})["values"].get(7, 0.0) for k in range(N)]
        ys = trans[root][1]
        body = [ys[int(round(k / N * (len(ys) - 1)))] for k in range(N)]
        ib, bb = sum(idle) / N, sum(body) / N
        phase = max(range(N), key=lambda p: sum((idle[(k + p) % N] - ib) * (body[k] - bb) for k in range(N))) / N
    beats = max(1, int(round(n / m))) if rt.fight else 1   # a whole number of beats, as fast as the idle's
    poses = [at(phase + beats * (f - anim.start_frame) / n) for f in rt.frames]
    out = {}
    for j in joints:
        if j not in poses[0]:
            continue
        ch = {c: [p[j]["values"][c] for p in poses] for c in poses[0][j]["values"]}
        for c in (3, 4, 5):
            if c in ch:
                ch[c] = br.unwrap(ch[c])
        out[j] = (poses[0][j]["flags"], ch)
    return out


# a part with a joint of its own outside the skeleton that belongs in a hand: Rhys' staff stood
# still beside him in the walk (Enzo 2026-12-25)
HAND_PROP = {"pri1": ("polySurface1", "_r_hand_")}


def hand_prop(rt, bscene, base, model, trans, per):
    """{part: (flags, {channel: a value per frame})}: the part keeps the battle idle's place in the hand"""
    ix = {n.name: n.index for n in bscene.nodes}
    part, hand = (ix[k] for k in HAND_PROP[model])
    node = bscene.nodes[part]
    W0 = bscene.world_matrices(base.sample(base.start_frame))
    rel = gmodel.mat_mul(_inv34(W0[hand]), W0[part])
    ch = {k: [] for k in range(3, 9)}
    for f in range(len(next(iter(per.values()))[0])):
        p = {i: {"flags": 0x10, "values": {3 + k: e[k][f] for k in range(3)}} for i, e in per.items()}
        for i, t in trans.items():
            q = p.setdefault(i, {"flags": 0, "values": {}})
            q["flags"] |= 0x20
            q["values"].update({6 + k: t[k][f] for k in range(3)})
        for i, h in rt.held.items():
            p.setdefault(i, h)
        W = bscene.world_matrices(p)
        M = gmodel.mat_mul(_inv34(W[node.parent]), gmodel.mat_mul(W[hand], rel))
        e = br.euler_xyz(br.rot(M))
        # the translation that brings the part there (its pivots move it as it turns)
        v = list(node.values)
        v[3:9] = [e[0], e[1], e[2], 0.0, 0.0, 0.0]
        L = node.local_matrix(v, 0x30)
        for k in range(3):
            ch[3 + k].append(e[k])
            ch[6 + k].append(M[k][3] - L[k][3])
    for c in (3, 4, 5):
        ch[c] = br.unwrap(ch[c])
    return {part: (0x30, ch)}


# arms of the battle run (Enzo 2026-12-25). In the casters' runs only the left arm swings, the
# right one holds the book still. "mirror": the right arm and sleeve swing like the left ones
# half a cycle later (Soren's right sleeve stood out stiffly). A number: the left arm swings
# only that much around the right arm's (mirrored) pose, because its elbow and hand came
# through the back of the cape (the sages)
RUN_ARMS = {"sase": "mirror",
            **{m: float(os.environ.get("BM_SAGE_ARM", "0.1")) for m in ("sam1", "sam2", "sam3")}}

SAGE_FORE = 0.6


def run_arms(ga, bscene, model):
    """a battle run with the arms changed as RUN_ARMS says"""
    import numpy as np
    how = RUN_ARMS[model]
    anim = gmodel.GAnim(ga)
    if anim.events:
        raise ValueError("a run with events")
    ix = {n.name: n.index for n in bscene.nodes}
    arm = ["%sShoulder", "%sArm", "%sForeArm", "%sHand"]
    pairs = [(ix[k % "Left"], ix[k % "Right"]) for k in arm]
    if how == "mirror":   # the sleeve: l_cloth_01.., r_cloth_01..
        pairs += [(ix[n], ix["r" + n[1:]]) for n in sorted(ix) if re.match(r"l_cloth_\d", n)]
    chest = bscene.nodes[pairs[0][0]].parent
    rot = lambda m: np.array(br.rot(m), float)
    def ortho(m):
        u, _, v = np.linalg.svd(m)
        return u @ v
    S = np.diag([-1.0, 1.0, 1.0])
    bind = [ortho(rot(m)) for m in bscene.world_matrices()]
    n = anim.end_frame - anim.start_frame
    poses = [anim.sample(f) for f in range(anim.start_frame, anim.end_frame + 1)]
    worlds = [bscene.world_matrices(p) for p in poses]
    # a joint's own orientation (the sleeve's have one), which its rotation comes on top of
    orient = {}
    for j in {j for pr in pairs for j in pr}:
        v = list(bscene.nodes[j].values)
        v[3:6] = [0.0, 0.0, 0.0]
        orient[j] = ortho(rot(bscene.nodes[j].local_matrix(v, 0x10)))
    # turn of a joint away from the bind pose, seen from the chest
    def turn(f, j):
        C = ortho(rot(worlds[f][chest])) @ bind[chest].T
        return C.T @ ortho(rot(worlds[f][j])) @ bind[j].T
    def part(A, B, k):   # from A to B
        D = A.T @ B
        c = max(-1.0, min(1.0, (np.trace(D) - 1) / 2))
        w = math.acos(c)
        if w < 1e-6:
            return B
        K = (D - D.T) / (2 * math.sin(w))
        return A @ (np.eye(3) + math.sin(k * w) * K + (1 - math.cos(k * w)) * (K @ K))
    new = []
    for f in range(n + 1):
        C = ortho(rot(worlds[f][chest])) @ bind[chest].T
        out = {}
        for l, r in pairs:
            if how == "mirror":
                out[r] = C @ S @ turn((f + n // 2) % n, l) @ S @ bind[r]
            else:   # back: hardly, forward: more
                k = how + SAGE_FORE * max(0.0, min(1.0, (worlds[f][pairs[3][0]][2][3] - worlds[f][chest][2][3]) * 0.5 + 0.5))
                out[l] = C @ part(S @ turn(f, r) @ S, turn(f, l), k) @ bind[l]
        new.append(out)
    for f, (p, out) in enumerate(zip(poses, new)):
        for j, R in out.items():
            par = bscene.nodes[j].parent
            Rp = out[par] if par in out else ortho(rot(worlds[f][par]))
            e = br.euler_xyz((orient[j].T @ Rp.T @ R).tolist())
            q = p.setdefault(j, {"flags": 0, "values": {}})
            q["flags"] |= 0x10
            q["values"].update({3: e[0], 4: e[1], 5: e[2]})
    tracks = []
    for j in sorted(poses[0]):
        ch = {c: [p[j]["values"][c] for p in poses] for c in poses[0][j]["values"]}
        for c in (3, 4, 5):
            if c in ch:
                ch[c] = br.unwrap(ch[c])
        tracks.append((j, poses[0][j]["flags"], ch))
    return br.write_ga(anim, tracks, anim.start_frame, anim.end_frame)


def mirror_arm(bs, idle, side):
    """the battle idle with the <side> arm turned to hang like the other arm (its upper arm and
    forearm directions mirrored across the hips' lateral axis): the thieves' idle raises the
    free fist"""
    other = "Right" if side == "Left" else "Left"
    ix = {n.name: n.index for n in bs.nodes}
    hip = ix.get("Hips", ix.get("Hip"))
    out = dict(idle)
    nrm = lambda v: [x / (math.sqrt(sum(y * y for y in v)) or 1.0) for x in v]
    for a, b in (("Arm", "ForeArm"), ("ForeArm", "Hand")):
        W = bs.world_matrices(out)
        P = lambda i: br.pos(W[i])
        H = br.rot(W[hip])
        sh = [sum(H[r][k] * (P(ix[side + "Arm"])[r] - P(ix[other + "Arm"])[r]) for r in range(3)) for k in range(3)]
        lat = max(range(3), key=lambda k: abs(sh[k]))
        d = [x - y for x, y in zip(P(ix[other + b]), P(ix[other + a]))]
        loc = [sum(H[r][k] * d[r] for r in range(3)) for k in range(3)]
        loc[lat] = -loc[lat]
        t = nrm([sum(H[r][k] * loc[k] for k in range(3)) for r in range(3)])
        c = nrm([x - y for x, y in zip(P(ix[side + b]), P(ix[side + a]))])
        ax = [c[1] * t[2] - c[2] * t[1], c[2] * t[0] - c[0] * t[2], c[0] * t[1] - c[1] * t[0]]
        sn = math.sqrt(sum(x * x for x in ax))
        if sn < 1e-6:
            continue
        Q = gmodel_axis_angle([x / sn for x in ax], math.atan2(sn, sum(x * y for x, y in zip(c, t))))
        j = ix[side + a]
        Rl = br.mul(br.tr(br.rot(W[bs.nodes[j].parent])), br.mul(Q, br.rot(W[j])))
        e = br.euler_xyz(Rl)
        v = dict(out.get(j, {}).get("values", {}))
        v.update({3: e[0], 4: e[1], 5: e[2]})
        out[j] = dict(out.get(j, {"flags": 0}), values=v)
    return out


def battle_motion(files, model, suffix):
    zdir = os.path.join(files, "zu", model)
    for p in sorted(os.listdir(zdir)):
        if p.endswith(".pak"):
            pk = Pack(open(os.path.join(zdir, p), "rb").read())
            for n in pk.names():
                if n.endswith(suffix):
                    return gmodel.GAnim(pk.get(n))
    return None


# the sages' free (left) arm tucked under the cloak like the right one: (side, back deg, in deg)
# (round 12, Enzo: "kann der nicht wie der rechte unterm umhang bleiben?")
# the sages' mirrored left arm also turned in toward the body (deg) so the hand stays in front
# of the belly, not at the cloak's edge (round 13, Enzo: "klippt immer noch leicht");
# swinging it back only lifted it out sideways
ARM_TUCK = {m: ("LeftArm", 0.0, float(os.environ.get("BM_SAM_IN", "25"))) for m in ("sam1", "sam2", "sam3")}
# the sages' left arm mirrors the right one in every frame: the right stays under the cloak
# (round 12, Enzo: "kann der nicht wie der rechte unterm umhang bleiben?")
ARM_MIRROR = {m: "Left" for m in ("sam1", "sam2", "sam3")} if os.environ.get("BM_SAM_MIRROR", "1") == "1" else {}

# the sword arm held out from the body (degrees): Mia's and Lucia's blade went through the dress
# (round 7, Enzo: "Schwert clippt immer noch")
ARM_OUT = {"smf1": 20.0, "smf2": 20.0}


# a long dress: the walk's legs are eased toward the battle idle's (fraction) so they stay in
# the dress (round 5, Enzo: Mia, Lucia, Mist "Beine gehen durchs Kleid")
STRIDE = {"bsm2": 0.6, "smf1": 0.75, "smf2": 0.75, "mist": 0.4, "misv": 0.0,
          # the sages: the map walk's long steps swung the robe flaps out through the cloak
          # (round 10, Enzo: Tormod, Bastian, the generic sage, Kayache, Koyujo)
          **{m: float(os.environ.get("BM_STRIDE_SAGE", "0.6")) for m in ("sam1", "sam2", "sam3", "nasr")}}
# also standing (the map stance's feet stood out under the sages' cloaks)
STRIDE_STAND = {"sam1", "sam2", "sam3", "nasr"}
# cloth chains a cape is kept outside of, besides the legs (the sages' robe flaps)
CAPE_OBST_THICK = {"nasr": float(os.environ.get("BM_NASR_TH", "1.2"))}   # the coat is wider than its joints
CAPE_OBST = {m: r"^(ft|bk)_cloth_0[2-7]" for m in ("sam1", "sam2", "sam3", "nasr")}   # Nasir: his coat tails (round 10)
# Nasir: also his arms (the left elbow came through the cape walking, round 11 check)
# sages: also their arms (Tormod's left arm came through the cloak standing, round 11)
for _m in ("sam1", "sam2", "sam3"):
    CAPE_OBST[_m] = os.environ.get("BM_SAM_OBST", r"^((ft|bk)_cloth_0[2-7]|(Left|Right)(Arm|ForeArm|Hand))$")
CAPE_OBST_THICK.update({_m: float(os.environ.get("BM_SAM_TH", "0.6")) for _m in ("sam1", "sam2", "sam3")})
# paladins: the rider's back and arms (the cape went through the back walking, round 11)
MOUNT_CAPE_SPREAD = {}   # (tried for pal1: the cape fanned out; the arms go forward instead, ARM_FWD)
# both arms swung forward by deg (the paladins' arms came through their cape walking, round 11)
# the mount's hind legs eased toward the battle idle in the walk (fraction): with the
# shorter caparison they showed kicking up and out (round 12, Enzo: Oscar, Kieran, ...)
HIND_STRIDE = {"pal1": (float(os.environ.get("BM_PAL_HIND", "0.85")), r"^Horse_(Left|Right)(UpLeg|Leg|Foot|ToeBase)$")}
ARM_FWD = {"pal1": float(os.environ.get("BM_PAL_FWD", "55"))}
# a rider's cape that follows the rider's chest, not the mount (the paladins' backs came
# through it walking, round 11): chains matching, anchored on this joint
MOUNT_CAPE_BODY = {"pal1": (r"^manto", os.environ.get("BM_PAL_CAPE_ON", "Spine1"))}
CAPE_OBST["pal1"] = os.environ.get("BM_PAL_OBST", r"^(Hips|Spine|Spine1|(Left|Right)(Shoulder|Arm|ForeArm))$")
CAPE_OBST_THICK["pal1"] = float(os.environ.get("BM_PAL_TH", "0.8"))
CAPE_OBST["nasr"] = os.environ.get("BM_NASR_OBST", r"^((ft|bk)_cloth_0[2-7]|(Left|Right)(Arm|ForeArm|Hand))$")
LEG_NAME = re.compile(r"^(Left|Right)(UpLeg|Leg)$")


def calm_cape(rt, bscene, t):
    t, pat = t if isinstance(t, tuple) else (t, None)
    pat = re.compile(pat) if pat else CAPE_NAME
    for n in bscene.nodes:
        h = rt.held.get(n.index)
        if not h or not pat.search(n.name):
            continue
        v = dict(h.get("values", {}))
        for c in (3, 4, 5):
            if c in v:
                a, b = v[c], n.values[c]
                v[c] = a + t * (b - a)   # degrees, bind pose near 0
        rt.held[n.index] = dict(h, values=v)


# capes made to hang down: each segment's sideways / back lean cut by k (in the battle idle),
# the cloak falls close to the body like the map model's (round 8, Enzo on Tormod: "guck dir
# das richtig an": the sages' cloaks stood out like a bell)
# round 9 (Enzo): hanging straight down the legs went through the cloak (Tormod's left leg,
# walking) -> a little lean kept (0.95 -> 0.9; 0.8 flared out sideways when walking)
CAPE_HANG = {m: ((r"cloak", 0.9), (r"_cape\d", 0.55)) for m in ("sam1", "sam2", "sam3")}
# Soren as sage: his sleeves stood out sideways (round 8); round 9 still: the sleeves are
# l_cloth_01..03 / r_cloth_01..03 below the hands, the Mantle joints the shoulder flaps
CAPE_HANG["sase"] = ((r"Mantle", 0.9), (r"^[lr]_cloth_0", 0.95))
CAPE_HANG["nasr"] = ((r"cloak", float(os.environ.get("BM_NASR_K", "0.6"))),)   # Nasir: his cloak flared out (round 6); round 9 clipped
# the paladin horses' caparison hangs closer to the horse (round 10, Enzo on Geoffrey: "Rock
# fixen": it spread out like a wide skirt; the legs still push it out, see mount_cloth)
CAPE_HANG["pal1"] = ((r"^Horse_(LF|RF|LB|RB)_cape_0[12]$", float(os.environ.get("BM_CAPAR_K", "0.5"))),)
# battle wing roots scaled (round 9, Enzo: Tibarn's wings "bisschen kleiner")
WING_SCALE = {}   # Tibarn had 0.75 on his map wing beat, back to the full wing (Enzo 2026-12-25)
# parts of the battle model held at scale 0 on the map (none now: Soren's staff, which stood
# out like a lance (round 10), is hidden at runtime, battlemodels.cpp hideParts)
HIDE_PARTS = {}   # Soren's staff: hidden at runtime instead (battlemodels.cpp hideParts)
# other joints scaled with their subtree (must be animated: a hung cape / hair joint is)
JOINT_SCALE = {}   # (Geoffrey's caparison is shrunk at runtime: battlemodels.cpp hideParts)


def hang_cape(rt, bscene, base, rules):
    idle = base.sample(base.start_frame)
    pose = {i: dict(h) for i, h in idle.items()}
    pose.update({i: dict(h) for i, h in rt.held.items()})
    nrm = lambda v: [x / (math.sqrt(sum(y * y for y in v)) or 1.0) for x in v]
    kids = {}
    for n in bscene.nodes:
        kids.setdefault(n.parent, []).append(n.index)
    for n in bscene.nodes:
        k = next((k for pat, k in rules if re.search(pat, n.name)), None)
        if k is None or n.index not in rt.held or not kids.get(n.index):
            continue
        c = kids[n.index][0]
        W = bscene.world_matrices(pose)
        P = lambda i: br.pos(W[i])
        d = nrm([x - y for x, y in zip(P(c), P(n.index))])
        t = nrm([d[0] * (1 - k), d[1] if d[1] < 0 else -abs(d[1]) - 0.2, d[2] * (1 - k)])
        ax = [d[1] * t[2] - d[2] * t[1], d[2] * t[0] - d[0] * t[2], d[0] * t[1] - d[1] * t[0]]
        sn = math.sqrt(sum(x * x for x in ax))
        if sn < 1e-6:
            continue
        Q = gmodel_axis_angle([x / sn for x in ax], math.atan2(sn, sum(x * y for x, y in zip(d, t))))
        Rw = br.mul(Q, br.rot(W[n.index]))
        e = br.euler_xyz(br.mul(br.tr(br.rot(W[n.parent])), Rw))
        h = rt.held[n.index]
        v = dict(h.get("values", {}))
        v.update({3: e[0], 4: e[1], 5: e[2]})
        rt.held[n.index] = dict(h, flags=h.get("flags", 0) | 0x10, values=v)
        pose[n.index] = rt.held[n.index]


def borrow_cape(rt, bscene, files, other):
    try:
        os_ = battle_scene(files, other)
        ob = battle_base(files, other)
    except Exception:  # noqa: BLE001
        return
    if os_ is None or ob is None:
        return
    smp = ob.sample(ob.start_frame)
    byname = {n.name: n.index for n in os_.nodes}
    for n in bscene.nodes:
        if CAPE_NAME.search(n.name) and n.name in byname and byname[n.name] in smp and n.index in rt.held:
            rt.held[n.index] = smp[byname[n.name]]


def turn_cape(rt, bscene, turns):
    for n in bscene.nodes:
        h = rt.held.get(n.index)
        if h and n.name in turns:
            v = dict(h["values"])
            for c, deg in turns[n.name].items():
                v[c] = v.get(c, n.values[c]) + deg
            rt.held[n.index] = dict(h, values=v)


# the borrowed cape sways as in the other model's battle idle (Enzo 2026-12-26: Ranger Ike's cape
# was stiff while he stands). That idle is three times as long as the map's stand, so the stand
# is written that many times in a row: {model: (motion, times)}
CAPE_SWAY = {"reng": ("wait_sw.ga", 3)}


class Repeated:
    """a looping .ga played several times in a row (retarget_anim reads it like a GAnim)"""
    def __init__(self, anim, times):
        self.anim, self.start_frame = anim, anim.start_frame
        self.period = anim.end_frame - anim.start_frame
        self.end_frame = self.start_frame + times * self.period

    def __getattr__(self, k):
        return getattr(self.anim, k)

    def sample(self, frame, shared=False):
        k = frame - self.start_frame
        return self.anim.sample(self.start_frame + (k % self.period if k < self.end_frame - self.start_frame else self.period), shared)


def cape_sway(rt, bscene, files, other, anim):
    """{cape joint: (flags, {channel: a value per frame})}: the held pose plus what the other
    model's battle idle adds to its first frame, one round of it over the length of the motion"""
    os_, ob = battle_scene(files, other), battle_base(files, other)
    byname = {n.name: n.index for n in os_.nodes}
    n, m = anim.end_frame - anim.start_frame, ob.end_frame - ob.start_frame
    poses = [ob.sample(ob.start_frame + m * (f - anim.start_frame) / n) for f in rt.frames]
    out = {}
    for b in bscene.nodes:
        h, j = rt.held.get(b.index), byname.get(b.name)
        if not h or not CAPE_NAME.search(b.name) or j not in poses[0]:
            continue
        ch = {c: [v] * len(poses) for c, v in h["values"].items()}
        for c in (3, 4, 5):
            if c in ch and c in poses[0][j]["values"]:
                w = br.unwrap([p[j]["values"][c] for p in poses])
                ch[c] = [h["values"][c] + x - w[0] for x in w]
        out[b.index] = (h["flags"], ch)
    return out


def battle_base(files, model):
    """battle idle (first frame holds the unmapped joints: hair, cloth, fingers)"""
    zdir = os.path.join(files, "zu", model)
    paks = sorted(p for p in os.listdir(zdir) if p.endswith(".pak"))
    paks.sort(key=lambda p: (not p.endswith("_no.pak"), p))
    for p in paks:
        pk = Pack(open(os.path.join(zdir, p), "rb").read())
        for n in pk.names():
            if re.match(r".*_poi_[a-z]+\.ga$", n):
                return gmodel.GAnim(pk.get(n))
    return None


def map_motions(files, folder):
    d = os.path.join(files, "ymu", folder)
    out = {}
    pp = os.path.join(d, "pack.cmp")
    if os.path.exists(pp):
        for n, b in open_pack(pp).items():
            if n.lower().endswith(".ga"):
                out[n.lower()] = b
    for n in sorted(os.listdir(d)):
        if n.lower().endswith(".ga"):
            out[n.lower()] = open(os.path.join(d, n), "rb").read()
    return out


# battle joint names that differ between models (reng: lhand / rhand, fak1: "LefrHand")
ALIASES = {"LeftHand": ("lhand", "LefrHand", "LeftHand1", "Lefthand"), "RightHand": ("rhand", "RigthHand", "RightHand1", "Righthand", "RightfHand", "rhand_arm"),
           "Neck": ("Neck1", "Head"), "Spine": ("Spine1",)}


def joints_for(bscene):
    have = {n.name for n in bscene.nodes}

    def name(b):
        if b is None or b in have:
            return b
        return next((a for a in ALIASES.get(b, ()) if a in have), b)
    return [(mj, name(bj), mc, name(bc)) for mj, bj, mc, bc in br.JOINTS]


class Places:
    """the joints' positions in a gmodel.World, each when it is asked for"""
    __slots__ = "W",

    def __init__(self, W):
        self.W = W

    def __getitem__(self, i):
        return br.pos(self.W[i])


class _JointOrient:
    """Retarget.frame writes the whole local rotation of a battle joint as its rotate channels;
    the game (fn_8000E510, gmodel local_matrix) puts the joint orient (flag 0x40, channels
    9..11) in front of them: PoR's bird and dragon battle skeletons have orients on most
    joints (hawk wings crossed over, Enzo-style check sheet), so it is taken out again"""

    def _strip(self, i, e):
        kept = self.__dict__.setdefault("_strips", {})
        if i not in kept:
            n = self.b.nodes[i]
            jo = n.flags & 0x40 and any(abs(v) > 1e-6 for v in n.values[9:12])
            ra = n.flags & 0x800 and any(abs(v) > 1e-6 for v in n.values[24:27])
            back = lambda k: br.tr(br.rot(gmodel.mat_euler(*n.values[k:k + 3], n.rot_order)))
            # rotate axis (flag 0x800, wyvern hips / neck): local = JO * R * Ra
            kept[i] = (back(9) if jo else None, back(24) if ra else None, n.rot_order) if jo or ra else None
        if kept[i] is None:
            return e
        if _strip_c:
            return _strip_c(kept[i], e)
        jo, ra, order = kept[i]
        loc = br.rot(gmodel.mat_euler(e[0], e[1], e[2], order))
        if jo:
            loc = br.mul(jo, loc)
        if ra:
            loc = br.mul(loc, ra)
        return br.euler_xyz(loc)

    def frame(self, pose, ik=False):
        out, trans = super().frame(pose, ik)
        model = None if getattr(self, "fight", False) else getattr(self, "model", None)
        if getattr(self, "travel", None):
            k, rest = self.travel
            mw = br.map_world(self.m, pose)
            for mi, bi, t in self.roots:
                d = [p - q for p, q in zip(br.pos(mw[mi]), br.pos(self.mrest[mi]))]
                trans[bi] = [t[c] + self.hscale * rest[mi][c] + k * (d[c] - rest[mi][c]) for c in range(3)]
        strips = self.__dict__.setdefault("_strips", {})
        for i, e in list(out.items()):
            if i not in strips or strips[i]:
                out[i] = self._strip(i, e)
        if ARM_OUT.get(model):
            self._arm_out(out, trans, ARM_OUT[model])
        if ARM_FWD.get(model):
            self._arm_fwd(out, trans, ARM_FWD[model])
        if getattr(self, "aim", None):
            self._aim(pose, out, trans)
        if getattr(self, "hang", None):
            self._hang(out, trans)
        if ARM_FWD.get(model) and getattr(self, "hang", None):
            # the free arm again after _hang laid it down (the weapon arm went before the aim)
            hs = {("LeftArm" if str(h[0]).lower().startswith("l") else "RightArm") for h in self.hang}
            self._arm_fwd(out, trans, ARM_FWD[model], hs)
        if model in ARM_MIRROR:
            bp = self._bpose(out, trans)
            mp = mirror_arm(self.b, bp, ARM_MIRROR[model])
            ix = {n.name: n.index for n in self.b.nodes}
            for k in ("Arm", "ForeArm"):
                j = ix.get(ARM_MIRROR[model] + k)
                if j is not None and j in mp:
                    v = mp[j]["values"]
                    out[j] = self._strip(j, [v[3], v[4], v[5]])
        if ARM_TUCK.get(model):
            self._arm_tuck(out, trans, *ARM_TUCK[model])
        if getattr(self, "stride", None) and (getattr(self, "walk", False) or model in STRIDE_STAND):
            f, ref = self.stride
            for i, r in ref.items():
                if i in out:
                    out[i] = [a + f * ((b - a + 180.0) % 360.0 - 180.0) for a, b in zip(out[i], r)]
        if getattr(self, "hstride", None) and getattr(self, "walk", False):
            f, ref = self.hstride
            for i, r in ref.items():
                if i in out:
                    out[i] = [a + f * ((b - a + 180.0) % 360.0 - 180.0) for a, b in zip(out[i], r)]
        if getattr(self, "cape_hang", None):
            self._cape_hang(out, trans)
        if getattr(self, "cloth", None):
            self._cloth(out, trans)
        if getattr(self, "braid", None):
            self._braid(out, trans)
        return out, trans

    def _cape_hang(self, out, trans):
        """cape segments turned toward straight down in every frame (CAPE_HANG: the sideways /
        back lean cut by k), parents first"""
        if _cape_c:   # in C (mathfast.c)
            kept = getattr(self, "_cloth_kept", None)
            now = kept.get("cape") if kept is not None else None
            if now is None:
                nodes, segs = self.b.nodes, []
                for j, c, k in self.cape_hang:
                    h = (self.held.get(j) or {}).get("values", {})
                    segs.append((j, c, k, [h.get(6 + i, nodes[j].values[6 + i]) for i in range(3)]
                                 if any(6 + i in h for i in range(3)) else None))
                for n in nodes:
                    self._strip(n.index, (0.0, 0.0, 0.0))
                args = self.b.world({}).args
                now = (args[0], [(u["node"], u["held"]) for u in getattr(self, "cloth", None) or ()], segs,
                       [self._strips[n.index] for n in nodes], args[3])
                if kept is not None:
                    kept["cape"] = now
            _cape_c(now[0], out, trans, self.held, now[1], now[2], now[3], now[4])
            return
        nrm = lambda v: [x / (math.sqrt(sum(y * y for y in v)) or 1.0) for x in v]
        for j, c, k in self.cape_hang:
            bp = self._bpose(out, trans)
            W = self.b.world(bp)
            p, q = br.pos(W[j]), br.pos(W[c])
            d = nrm([x - y for x, y in zip(q, p)])
            t = nrm([d[0] * (1 - k), -max(0.3, abs(d[1])), d[2] * (1 - k)])
            ax = [d[1] * t[2] - d[2] * t[1], d[2] * t[0] - d[0] * t[2], d[0] * t[1] - d[1] * t[0]]
            sn = math.sqrt(sum(x * x for x in ax))
            if sn < 1e-6:
                continue
            Q = gmodel_axis_angle([x / sn for x in ax], math.atan2(sn, sum(x * y for x, y in zip(d, t))))
            Rw = br.mul(Q, br.rot(W[j]))
            out[j] = self._strip(j, br.euler_xyz(br.mul(br.tr(br.rot(W[self.b.nodes[j].parent])), Rw)))
            hv = (self.held.get(j) or {}).get("values", {})
            if any(6 + i in hv for i in range(3)):
                trans[j] = [hv.get(6 + i, self.b.nodes[j].values[6 + i]) for i in range(3)]

    def _braid(self, out, trans):
        """a braid (Titania's bandana chain from the head) lifted over the skirt flaps laid on
        the croup (its hair went through them, Enzo): turned back about its root until every
        joint is BRAID_CLEAR above the flaps"""
        bp = self._bpose(out, trans)
        for b in self.braid:
            bp.setdefault(b["root"], b["held"])
        W = self.b.world(bp)
        P = Places(W)
        segs = []
        for u in self.cloth:
            ch = [j for j, _, _ in u.get("chain") or ()]
            segs += [(P[a], P[c]) for a, c in zip(ch, ch[1:])]
        if not segs:
            return

        def surf(x, z):
            best = None
            for a, c in segs:
                dx, dz = c[0] - a[0], c[2] - a[2]
                ll = dx * dx + dz * dz
                t = 0.0 if ll < 1e-9 else max(0.0, min(1.0, ((x - a[0]) * dx + (z - a[2]) * dz) / ll))
                px, pz = a[0] + t * dx, a[2] + t * dz
                if (x - px) ** 2 + (z - pz) ** 2 <= DRAPE_WIDTH ** 2:
                    y = a[1] + t * (c[1] - a[1])
                    best = y if best is None or y > best else best
            return best
        for b in self.braid:
            r0 = b["root"]
            Rm = br.rot(W[b["mount"]])
            back = [sum(Rm[i][k] * b["back"][k] for k in range(3)) for i in range(3)]
            back[1] = 0.0
            n = math.sqrt(back[0] ** 2 + back[2] ** 2) or 1.0
            back = [x / n for x in back]
            k = [-back[2], 0.0, back[0]]   # down x back: turns down towards back
            p = P[r0]
            pts = [[P[j][i] - p[i] for i in range(3)] for j in b["chain"]]
            got = 0
            for deg in range(0, 91, 5):
                Q = gmodel_axis_angle(k, math.radians(deg))
                ok = True
                for d in pts:
                    q = [p[i] + sum(Q[i][c] * d[c] for c in range(3)) for i in range(3)]
                    h = surf(q[0], q[2])
                    if h is not None and q[1] < h + BRAID_CLEAR:
                        ok = False
                        break
                if ok:
                    got = deg
                    break
            else:
                got = 90
            Rw = br.mul(gmodel_axis_angle(k, math.radians(got)), br.rot(W[r0]))
            par = self.b.nodes[r0].parent
            out[r0] = self._strip(r0, br.euler_xyz(br.mul(br.tr(br.rot(W[par])), Rw)))
            hv = b["held"]["values"]
            if any(6 + i in hv for i in range(3)):
                trans[r0] = [hv.get(6 + i, self.b.nodes[r0].values[6 + i]) for i in range(3)]

    def _arm_out(self, out, trans, deg):
        """the sword arm turned out from the body by deg (the blade went through the dress)"""
        ix = {n.name: n.index for n in self.b.nodes}
        if "RightArm" not in ix or ix["RightArm"] not in out:
            return
        W = self.b.world(self._bpose(out, trans))
        P = lambda k: br.pos(W[ix[k]])
        lat = [x - y for x, y in zip(P("RightArm"), P("LeftArm"))]
        lat[1] = 0.0
        c = [x - y for x, y in zip(P("RightHand"), P("RightArm"))]
        k = [c[1] * lat[2] - c[2] * lat[1], c[2] * lat[0] - c[0] * lat[2], c[0] * lat[1] - c[1] * lat[0]]
        n = math.sqrt(sum(x * x for x in k))
        if n < 1e-6:
            return
        Q = gmodel_axis_angle([x / n for x in k], math.radians(deg))
        j = ix["RightArm"]
        Rw = br.mul(Q, br.rot(W[j]))
        out[j] = br.euler_xyz(br.mul(br.tr(br.rot(W[self.b.nodes[j].parent])), Rw))

    def _arm_fwd(self, out, trans, deg, sides=("LeftArm", "RightArm")):
        """both upper arms swung forward (toward the mount's head, else the toes) by deg"""
        ix = {n.name: n.index for n in self.b.nodes}
        if "LeftArm" not in ix or "RightArm" not in ix:
            return
        W = self.b.world(self._bpose(out, trans))
        P = lambda k: br.pos(W[ix[k]])
        lat = [x - y for x, y in zip(P("RightArm"), P("LeftArm"))]
        lat[1] = 0.0
        n = math.sqrt(sum(x * x for x in lat))
        if n < 1e-6:
            return
        lat = [x / n for x in lat]
        head = "Horse_Head" if "Horse_Head" in ix else ("Head" if "Head" in ix else None)
        fwd = [x - y for x, y in zip(P(head), P("Spine1"))] if head and "Spine1" in ix else None
        for side in sides:
            j = ix[side]
            hand = ix.get(side.replace("Arm", "Hand"))
            best = None
            for sg in (1.0, -1.0):
                Q = gmodel_axis_angle(lat, math.radians(sg * deg))
                if hand is None or fwd is None:
                    best = Q
                    break
                d = [P(side.replace("Arm", "Hand"))[k] - P(side)[k] for k in range(3)]
                d2 = [sum(Q[r][k] * d[k] for k in range(3)) for r in range(3)]
                if sum((d2[k] - d[k]) * fwd[k] for k in range(3)) > 0:
                    best = Q
                    break
            if best is None:
                continue
            Rw = br.mul(best, br.rot(W[j]))
            out[j] = self._strip(j, br.euler_xyz(br.mul(br.tr(br.rot(W[self.b.nodes[j].parent])), Rw)))
            W = self.b.world(self._bpose(out, trans))

    def _arm_tuck(self, out, trans, side, back, inward):
        """the <side> upper arm swung back (deg, about the shoulders' axis) and in toward the
        body (deg, about the facing): the sages' left arm stays under the cloak like the right"""
        ix = {n.name: n.index for n in self.b.nodes}
        need = ("LeftArm", "RightArm", side, side.replace("Arm", "Hand"), "LeftFoot", "RightFoot", "LeftToeBase", "RightToeBase", "Spine1")
        if any(k not in ix for k in need):
            return
        nrm = lambda v: [x / (math.sqrt(sum(y * y for y in v)) or 1.0) for x in v]
        hand = side.replace("Arm", "Hand")
        for deg, kind in ((back, "back"), (inward, "in")):
            if not deg:
                continue
            W = self.b.world(self._bpose(out, trans))
            P = lambda k: br.pos(W[ix[k]])
            lat = [x - y for x, y in zip(P("RightArm"), P("LeftArm"))]
            lat[1] = 0.0
            lat = nrm(lat)
            fwd = [(P("LeftToeBase")[k] + P("RightToeBase")[k] - P("LeftFoot")[k] - P("RightFoot")[k]) for k in range(3)]
            fwd[1] = 0.0
            fwd = nrm(fwd)
            axis = lat if kind == "back" else fwd
            mid = P("Spine1")
            d = [P(hand)[k] - P(side)[k] for k in range(3)]
            best = None
            for sg in (1.0, -1.0):
                Q = gmodel_axis_angle(axis, math.radians(sg * deg))
                d2 = [sum(Q[r][k] * d[k] for k in range(3)) for r in range(3)]
                if kind == "back":
                    # (the toes' direction points backward in these rigs' frame: tested, round 13)
                    ok = sum((d2[k] - d[k]) * fwd[k] for k in range(3)) > 0
                else:
                    h1 = [P(side)[k] + d[k] - mid[k] for k in range(3)]
                    h2 = [P(side)[k] + d2[k] - mid[k] for k in range(3)]
                    ok = abs(sum(h2[k] * lat[k] for k in range(3))) < abs(sum(h1[k] * lat[k] for k in range(3)))
                if ok:
                    best = Q
                    break
            if best is None:
                continue
            j = ix[side]
            Rw = br.mul(best, br.rot(W[j]))
            out[j] = self._strip(j, br.euler_xyz(br.mul(br.tr(br.rot(W[self.b.nodes[j].parent])), Rw)))

    def _hang(self, out, trans):
        """the free arm (self.hang: [(side, other)]) hangs at the body's side in every frame:
        upper arm and forearm turned down, a little out from the body"""
        ix0 = self.hang_ix
        nm = lambda k: ix0[k] if k in ix0 else ix0[k[:-len(k.lstrip("LeftRigh"))] + "f" + k.lstrip("LeftRigh")]
        ix = type("I", (), {"__getitem__": lambda _s, k: nm(k)})()
        nrm = lambda v: [x / (math.sqrt(sum(y * y for y in v)) or 1.0) for x in v]
        for side, other in self.hang:
            for a, b, out_k in (("Arm", "ForeArm", 0.25), ("ForeArm", "Hand", 0.12)):
                bp = self._bpose(out, trans)
                for j in self.hang_nodes:
                    bp.setdefault(j, self.hang_held[j])
                W = self.b.world(bp)
                P = lambda i: br.pos(W[i])
                lat = nrm([x - y for x, y in zip(P(ix[side + "Arm"]), P(ix[other + "Arm"]))])
                lat[1] = 0.0
                lat = nrm(lat)
                t = nrm([out_k * lat[0], -1.0, out_k * lat[2]])
                sw = ARM_SWING.get(getattr(self, "model", None)) if getattr(self, "walk", False) else None
                if sw:   # against the leg of the same side: with the other foot
                    hp, ft = P(ix0["Hips"]), P(ix0[other + "Foot"])
                    fz = (ft[2] - hp[2]) / max(1e-3, hp[1])
                    t = nrm([out_k * lat[0], -1.0, out_k * lat[2] + sw * fz + (0.35 if a == "ForeArm" else 0.0)])
                c = nrm([x - y for x, y in zip(P(ix[side + b]), P(ix[side + a]))])
                ax = [c[1] * t[2] - c[2] * t[1], c[2] * t[0] - c[0] * t[2], c[0] * t[1] - c[1] * t[0]]
                sn = math.sqrt(sum(x * x for x in ax))
                j = ix[side + a]
                Rw = br.rot(W[j])
                if sn > 1e-6:
                    Q = gmodel_axis_angle([x / sn for x in ax], math.atan2(sn, sum(x * y for x, y in zip(c, t))))
                    Rw = br.mul(Q, Rw)
                out[j] = br.euler_xyz(br.mul(br.tr(br.rot(W[self.b.nodes[j].parent])), Rw))

    def _bpose(self, out, trans):
        bp = {i: {"flags": 0x10, "values": {3: e[0], 4: e[1], 5: e[2]}} for i, e in out.items()}
        for i, tt in trans.items():
            bp.setdefault(i, {"flags": 0, "values": {}})
            bp[i]["flags"] |= 0x20
            bp[i]["values"].update({6: tt[0], 7: tt[1], 8: tt[2]})
        for i, h in self.held.items():
            bp.setdefault(i, h)
        for u in getattr(self, "cloth", None) or ():
            bp.setdefault(u["node"], u["held"])
        return bp

    def _cloth(self, out, trans):
        """capes and skirts (see cloth_units) keep the battle idle's pose; the map stance and
        walk swing the legs through them (Ike's cape, Enzo). Each cloth chain is turned about
        its root, away from the body in the direction it hangs in the battle idle, until its
        tip is CLOTH_MARGIN degrees beyond the legs (seen from the side of the chain)"""
        if _cloth_c and not MOUNT_CAPE_SPREAD.get(getattr(self, "model", None)):
            return self._cloth_fast(out, trans)
        bp = self._bpose(out, trans)
        W = self.b.world(bp)
        P = Places(W)
        down = [0.0, -1.0, 0.0]
        dot = lambda a, b: sum((a[0] * b[0], a[1] * b[1], a[2] * b[2]))
        sub = lambda a, b: [a[0] - b[0], a[1] - b[1], a[2] - b[2]]
        cross = lambda a, b: [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
        moved, kept = set(), {}
        for u in self.cloth:
            c = u["node"]
            hd = u["held"]["values"]
            if u.get("obst"):   # the flaps laid before: positions as they are now
                for j in moved:
                    bp[j] = {"flags": 0x10, "values": dict(zip((3, 4, 5), out[j]))}
                    if j in trans:
                        bp[j]["flags"] |= 0x20
                        bp[j]["values"].update(zip((6, 7, 8), trans[j]))
                    W.changed(j)
                moved = set()
                kept.clear()
            if "mount" in u:
                Rm = br.rot(W[u["mount"]])
                Rp = br.rot(W[self.b.nodes[c].parent])
                spread = MOUNT_CAPE_SPREAD.get(getattr(self, "model", None))
                for j, rel, held in u.get("chain") or [(c, u["rel"], u["held"])]:
                    Rw = br.mul(Rm, rel)
                    if spread and j == c and re.search(spread[0], self.b.nodes[c].name):
                        # swung out sideways, off the arms (they came through it walking)
                        sp = next((n.index for n in self.b.nodes if n.name == "Spine1"), None)
                        if sp is not None:
                            o = [P[c][0] - P[sp][0], 0.0, P[c][2] - P[sp][2]]
                            ol = math.sqrt(dot(o, o))
                            if ol > 1e-6:
                                o = [x / ol for x in o]
                                Rw = br.mul(gmodel_axis_angle(cross(down, o), math.radians(spread[1])), Rw)
                    out[j] = self._strip(j, br.euler_xyz(br.mul(br.tr(Rp), Rw)))
                    moved.add(j)
                    hv = held["values"]
                    if any(6 + i in hv for i in range(3)):
                        trans[j] = [hv.get(6 + i, self.b.nodes[j].values[6 + i]) for i in range(3)]
                    Rp = Rw
                continue
            Ra = br.rot(W[u["frame"]])
            h = [sum(Ra[r][k] * u["h"][k] for k in range(3)) for r in range(3)]
            h = sub(h, [x * dot(h, down) for x in down])
            n = math.sqrt(dot(h, h))
            if n < 1e-6:
                continue
            h = [x / n for x in h]
            k = cross(down, h)
            p = P[c]
            ang = lambda q: math.degrees(math.atan2(dot(sub(q, p), h), dot(sub(q, p), down)))
            tip = sub(P[u["tip"]], p)
            ln = math.sqrt(dot(tip, tip))
            need = -1e9
            near, far, side, wide = 0.25 * ln, (1.2 * ln) ** 2, dot(tip, k), u["width"]
            (px, py, pz), (hx, hy, hz), (kx, ky, kz) = p, h, k
            pts = () if _clear else self._leg_points(P, u, kept)
            if _clear:   # the loop below in C (mathfast.c)
                need = _clear(need, self._legs(P, u, kept), u.get("thick", 0.0), [P[j] for j in u["obst"]] if u.get("obst") else None,
                              u.get("obst_th", 0.0), p, h, k, near, far, side, wide)
            for (qx, qy, qz), th in pts:
                x, y, z = d = [qx + th * hx - px, qy + th * hy - py, qz + th * hz - pz]
                if -y < near or x * x + y * y + z * z > far:
                    continue
                if abs(x * kx + y * ky + z * kz - side) > wide:
                    continue
                need = max(need, ang([p[x] + d[x] for x in range(3)]))
            if u.get("skin"):
                need = max(need, self._skin_angle(u, W, p, h, k, tip, ln, kept))
            need = min(need + u.get("margin", CLOTH_MARGIN) - ang(P[u["tip"]]), u.get("max", CLOTH_MAX))
            if u.get("tuck"):
                need = -u["tuck"]
            if need > 0 or u.get("tuck"):
                Q = gmodel_axis_angle(k, math.radians(need))
                Rw = br.mul(Q, br.rot(W[c]))
                par = self.b.nodes[c].parent
                out[c] = self._strip(c, br.euler_xyz(br.mul(br.tr(br.rot(W[par])), Rw)))
            elif c not in out:   # (a hung cape keeps its frame pose)
                out[c] = [hd.get(3 + i, self.b.nodes[c].values[3 + i]) for i in range(3)]
            moved.add(c)
            if any(6 + i in hd for i in range(3)):
                trans[c] = [hd.get(6 + i, self.b.nodes[c].values[6 + i]) for i in range(3)]

    def _cloth_fast(self, out, trans):
        """the same in C (mathfast.c)"""
        kept = getattr(self, "_cloth_kept", None)
        if not kept or 0 not in kept:
            nodes, units = self.b.nodes, []
            place = lambda j, h: [h.get(6 + i, nodes[j].values[6 + i]) for i in range(3)] if any(6 + i in h for i in range(3)) else None
            for u in self.cloth:
                c, hd = u["node"], u["held"]["values"]
                head = (c, u["held"], list(u["obst"]) if u.get("obst") else None)
                if "mount" in u:
                    units.append((0,) + head + (u["mount"], [(j, rel, place(j, h["values"])) for j, rel, h in
                                                             u.get("chain") or [(c, u["rel"], u["held"])]]))
                    continue
                if u.get("skin") and "skin_c" not in u:
                    bones = sorted({b for b, _ in u["skin"]})
                    nr = {b: n for n, b in enumerate(bones)}
                    n = len(u["skin"])
                    u["skin_c"] = (bones, struct.pack("=%di" % n, *(nr[b] for b, _ in u["skin"])),
                                   b"".join(struct.pack("=%dd" % n, *(v[k] for _, v in u["skin"])) for k in range(3)))
                units.append((1,) + head + (u["frame"], u["h"], u["tip"], u["width"], list(u["legs"]), u.get("thick", 0.0),
                                            u.get("obst_th", 0.0), u.get("margin", CLOTH_MARGIN), u.get("max", CLOTH_MAX),
                                            u.get("tuck") or None, u["skin_c"] if u.get("skin") else None,
                                            [hd.get(3 + i, nodes[c].values[3 + i]) for i in range(3)], place(c, hd)))
            for n in nodes:
                self._strip(n.index, (0.0, 0.0, 0.0))
            args = self.b.world({}).args
            now = args[0], units, [self._strips[n.index] for n in nodes], args[3]
            if kept is not None:
                kept[0] = now
        else:
            now = kept[0]
        _cloth_c(now[0], out, trans, self.held, now[1], now[2], now[3], MOUNT_SKIN_CLEAR, _arctan2)

    def _skin_angle(self, u, W, p, h, k, tip, ln, kept):
        """_cloth's largest angle over the mount's skin (its rump came through, Enzo): thousands
        of points in every frame, so with numpy. The mount's chains share the skin: its points
        are kept in kept for the frame"""
        import numpy as np
        at = kept.get(id(u["skin"]))
        if at is None:
            if "skin_np" not in u:
                bones = sorted({b for b, _ in u["skin"]})
                nr = {b: n for n, b in enumerate(bones)}
                u["skin_np"] = (bones, np.array([nr[b] for b, _ in u["skin"]]), np.array([v for _, v in u["skin"]]).T)
            bones, ix, v = u["skin_np"]
            M = np.array([W[b] for b in bones]).transpose(1, 2, 0)[:, :, ix]
            at = kept[id(u["skin"])] = [(r[0] * v[0] + r[1] * v[1] + r[2] * v[2], r[3]) for r in M]
        x, y, z = ((o - p[i]) + r + MOUNT_SKIN_CLEAR * h[i] for i, (r, o) in enumerate(at))
        below = -y
        ok = (below >= 0.25 * ln) & (x * x + y * y + z * z <= (1.2 * ln) ** 2)
        ok &= abs((x * k[0] + y * k[1] + z * k[2]) - (tip[0] * k[0] + tip[1] * k[1] + tip[2] * k[2])) <= u["width"]
        if not ok.any():
            return -1e9
        return math.degrees(np.arctan2((x * h[0] + y * h[1] + z * h[2])[ok], below[ok]).max())

    def _legs(self, P, u, kept):
        """the legs' joints and the middles between them; the chains share the legs, so they are
        kept in kept for the frame"""
        legs = kept.get(id(u["legs"]))
        if legs is None:
            if type(u["legs"]) is list and hasattr(P.W, "places"):
                legs = kept[id(u["legs"])] = P.W.places(u["legs"])
                return legs
            legs = kept[id(u["legs"])] = []
            for i, j in u["legs"]:
                a = P[i]
                legs.append(a)
                if j is not None:
                    b = P[j]
                    legs.append([(a[0] + b[0]) / 2, (a[1] + b[1]) / 2, (a[2] + b[2]) / 2])
        return legs

    def _leg_points(self, P, u, kept):
        """the points a chain has to stay clear of, with their thickness"""
        th = u.get("thick", 0.0)
        pts = [(q, th) for q in self._legs(P, u, kept)]
        if u.get("obst"):
            th = u.get("obst_th", 0.0)
            pts += [(P[j], th) for j in u["obst"]]
        return pts

    def _aim(self, pose, out, trans):
        """weapon direction: the hand (holder) is turned by the shortest arc that puts the
        weapon's +z on the map weapon part's +z, so the wrist keeps the roll of the arm copy /
        battle grip (a full match of the map part's frame flipped Mia's hand palm-out: blades
        are symmetric about their axis, the map parts' roll is arbitrary)"""
        mi, holder, hand, J, ax = self.aim
        nw = None
        if ax == "up":
            t = [0.0, 1.0, 0.0]
            tilt = UP_TILT.get(getattr(self, "model", None))
            if tilt:   # leaned forward / out to the right, in the model root's frame
                R0 = br.rot(self.b.world(self._bpose(out, trans))[0])
                f = [R0[k][2] for k in range(3)]
                r = [-R0[k][0] for k in range(3)]
                t = [t[k] + tilt[0] * f[k] + tilt[1] * r[k] for k in range(3)]
        elif isinstance(ax, tuple) and ax[0] == "head":
            _, c, nl, grip, gc = ax[:5]
            mw = br.map_world(self.m, pose)
            hp = gmodel.mat_apply(mw[mi], c)
            gp = gmodel.mat_apply(mw[grip], gc)
            t = [hp[k] - gp[k] for k in range(3)]
            if len(ax) > 5:   # WEAPON_FLIP: the head below the hand
                t = [-x for x in t]
            R = br.rot(mw[mi])
            nw = [sum(R[k][j] * nl[j] for j in range(3)) for k in range(3)]
        elif isinstance(ax, tuple) and ax[0] == "bow":
            # from the lower limb to the upper one, the limbs bent back to the archer (a battle
            # bow's limbs lie on its z, bent to -x)
            mw = self.m.world(pose)
            grip, up, low = (gmodel.mat_apply(mw[i], c) for i, c in ax[1:])
            t = [a - b for a, b in zip(up, low)]
            nw = [g - (a + b) / 2 for g, a, b in zip(grip, up, low)]
        else:
            mw = br.map_world(self.m, pose)
            R = br.rot(mw[mi])
            t = [sum(R[k][c] * ax[c] for c in range(3)) for k in range(3)]
        if sum(x * x for x in t) < 1e-6:
            return
        bp = self._bpose(out, trans)
        if holder not in bp and getattr(self, "aim_held", None):
            bp[holder] = self.aim_held   # the battle idle's grip
        W = self.b.world(bp)
        B = br.mul(br.rot(W[hand]), br.tr(J))
        v = [B[k][2] for k in range(3)]
        if nw is not None:   # the blade in the map blade's plane: weapon x onto its normal
            Q = br.align2(v, [B[k][0] for k in range(3)], t, nw)
        else:
            Q = br.align(v, t)
        a = math.radians(getattr(self, "aim_roll", 0.0)) if nw is None else 0.0
        if a:   # turned about the weapon's own axis (WEAPON_ROLL)
            n = br.norm(t)
            c, s_ = math.cos(a), math.sin(a)
            K = [[0, -n[2], n[1]], [n[2], 0, -n[0]], [-n[1], n[0], 0]]
            Rr = [[(1 if i == j else 0) * c + s_ * K[i][j] + (1 - c) * n[i] * n[j] for j in range(3)] for i in range(3)]
            Q = br.mul(Rr, Q)
        Wh = br.mul(Q, br.rot(W[holder]))
        par = self.b.nodes[holder].parent
        Pr = br.rot(W[par]) if par >= 0 else [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
        out[holder] = self._strip(holder, br.euler_xyz(br.mul(br.tr(Pr), Wh)))


CLOTH = re.compile(r"mant|cape|cloak|robe|skirt|hire|coat|cloth", re.I)
CLOTH_MARGIN = 10.0   # degrees between the legs and a cloth chain's tip
CLOTH_MAX = 70.0


def gmodel_axis_angle(k, a):
    x, y, z = k
    c, s, t = math.cos(a), math.sin(a), 1 - math.cos(a)
    return [[t * x * x + c, t * x * y - s * z, t * x * z + s * y],
            [t * x * y + s * z, t * y * y + c, t * y * z - s * x],
            [t * x * z - s * y, t * y * z + s * x, t * z * z + c]]


def _arctan2(a, b):
    import numpy as np
    return float(np.arctan2(np.array(a), np.array(b)).max())


_cloth_c, _strip_c, _cape_c = (gmodel._FAST.get(k) for k in ("cloth", "strip", "cape"))
_clear, _tint = gmodel._FAST.get("clear"), gmodel._FAST.get("tint")
gmodel_axis_angle = gmodel._FAST.get("axis_angle", gmodel_axis_angle)   # in C (mathfast.py)


def cloth_roots(bs, mapped=frozenset()):
    """(root, its subtree) of each cloth chain below a "Hips" joint: nodes named like a cape /
    skirt (CLOTH; rider included, not the horse), starting where the parent is no cloth or a
    cloth node that branches (manto_Base -> mantoL1 / mantoN1 / mantoR1)"""
    kids = {}
    for n in bs.nodes:
        kids.setdefault(n.parent, []).append(n.index)
    cloth = lambda i: bool(CLOTH.search(bs.nodes[i].name)) and not bs.nodes[i].name.startswith("Horse")
    out = []
    for n in bs.nodes:
        i = n.index
        if not cloth(i) or i in mapped:
            continue
        par = n.parent
        if par >= 0 and cloth(par) and len([j for j in kids.get(par, []) if cloth(j)]) < 2:
            continue
        sub = _subtree(bs, i)
        if sub & mapped or any(cloth(j) and j != i and len([x for x in kids.get(bs.nodes[j].parent, []) if cloth(x)]) >= 2
                               and bs.nodes[j].parent in sub for j in sub):
            continue   # a branching base (manto_Base): its chains are the units
        a = par
        while a >= 0 and bs.nodes[a].name != "Hips":
            a = bs.nodes[a].parent
        if a >= 0:
            out.append((i, sub))
    return out


class MountSurface:
    """the mount's skin (every vertex not weighted to the rider or the tail: horse body and
    caparison) in
    the frame of the seat anchor (the mount's hips / spine), gathered over poses (battle idle,
    then every retargeted stand / walk motion: the caparison swings) as a height map:
    height(x, z) = the highest skin point within 0.5 (horizontally), or None"""
    CELL = 0.2

    def __init__(self, bs, body, rider, anchor):
        self.bs, self.anchor = bs, anchor
        self.gm = gmodel.GModel(body)
        if not self.gm.envelope:
            raise ValueError("no envelope")
        ev = self.gm.envelope.vertices
        # the tail is left out: it swings up in the walk and held the flaps out like planks
        self.slots = {sl for sl in ev if not any(i in rider or "tail" in bs.nodes[i].name.lower()
                                                 for i, _ in ev[sl]["influences"])}
        self.cells = {}

    def add(self, pose):
        """(thousands of vertices in hundreds of poses: with numpy)"""
        import numpy as np
        env = self.gm.envelope
        if not hasattr(self, "pts"):
            v = [env.vertices[sl] for sl in sorted(self.slots)]
            self.batches = sorted({x["batch"] for x in v})
            at = {b: n for n, b in enumerate(self.batches)}
            self.batch = np.array([at[x["batch"]] for x in v], int)
            self.pts = np.array([x["pos"] for x in v]).reshape(-1, 3)
        W = self.bs.world_matrices(pose)
        mats = {n: gmodel.mat_mul(W[n], self.bs.nodes[n].inv_bind) for n in env.bone_nodes()}
        B = np.array([env.blend_matrix(env.batches[b]["influences"], mats) for b in self.batches])[self.batch]
        M, o = np.array(br.rot(W[self.anchor])), np.array(br.pos(W[self.anchor]))
        v = ((B[:, :, :3] * self.pts[:, None, :]).sum(2) + B[:, :, 3] - o) @ M   # M^T d
        for x, y, z in zip(np.rint(v[:, 0] / self.CELL).astype(int).tolist(), v[:, 1].tolist(),
                           np.rint(v[:, 2] / self.CELL).astype(int).tolist()):
            if y > self.cells.get((x, z), -1e9):
                self.cells[x, z] = y

    def __call__(self, x, z):
        r = int(math.ceil(0.5 / self.CELL))
        cx, cz = round(x / self.CELL), round(z / self.CELL)
        ys = [self.cells[(cx + i, cz + j)] for i in range(-r, r + 1) for j in range(-r, r + 1)
              if (cx + i, cz + j) in self.cells and (i * i + j * j) * self.CELL ** 2 <= 0.25]
        return max(ys) if ys else None


BRAID_CLEAR = 0.3
DRAPE_CLEAR = 0.5    # above the skin (round 9: 0.15 let the caparison poke through the big skirt triangles, Enzo)
DRAPE_WIDTH = 0.9    # half the width of a skirt flap: its edges and the cloth between the flaps are checked too


def drape(bs, P, R, chain, height, heading):
    """world rotations for the joints of a cloth chain so that it lies on the mount: each
    segment, from the root on, goes along heading (back over the croup), turned down as far as
    it can while its end and middle stay DRAPE_CLEAR above the mount's skin (height), so it
    follows the croup and falls down behind it"""
    q = list(P[chain[0]])
    rots = []
    A = None
    for a, b in zip(chain, chain[1:]):
        seg = [y - x for x, y in zip(P[a], P[b])]
        ln = math.sqrt(sum(x * x for x in seg))
        best = None
        for deg in range(-10, 91, 5):
            t = math.radians(deg)
            d = [math.cos(t) * heading[0], -math.sin(t), math.cos(t) * heading[2]]
            ok = True
            for f in (0.5, 1.0):
                for w in (-DRAPE_WIDTH, 0.0, DRAPE_WIDTH):
                    e = [q[k] + f * ln * d[k] for k in range(3)]
                    e[0] += w * heading[2]
                    e[2] -= w * heading[0]
                    hy = height(e[0], e[2])
                    if hy is not None and e[1] < hy + DRAPE_CLEAR:
                        ok = False
            if ok:
                best = d
        d = best or [math.cos(math.radians(-10)) * heading[0], math.sin(math.radians(10)), math.cos(math.radians(-10)) * heading[2]]
        A = br.align(seg, d)
        rots.append(br.mul(A, R[a]))
        q = [q[k] + ln * d[k] for k in range(3)]
    rots.append(br.mul(A, R[chain[-1]]) if A else R[chain[-1]])
    return rots


def redrape(u, held, rest):
    Pa, Ra, chain, ha, height = u["drape"]
    n = math.sqrt(ha[0] ** 2 + ha[2] ** 2) or 1.0
    rots = drape(None, Pa, Ra, chain, height, [ha[0] / n, 0.0, ha[2] / n])
    u["chain"] = [(j, Rj, held.get(j, rest)) for j, Rj in zip(chain, rots)]


MOUNT_LEG = re.compile(r"(UpLeg|Leg|Foot|Toe|Arm|ForeArm|hand)", re.I)
MOUNT_THICK = 0.9   # a horse leg's thickness (its joints run down the middle)
# the paladins' caparisons stood out too far from the horse (Enzo, round 2: Kieran, Astrid):
# thinner legs and less margin for them (thickness, margin degrees)
# round 7 (Enzo): the knights' shields should sit like Titania's: their caparison as narrow as hers
MOUNT_CLOTH_TUNE = {"pal1": (0.2, 1.0), "pal2": (0.2, 1.0), "pal3": (0.2, 1.0),
                    "timt": (0.2, 1.0)}   # Titania: caparison not so far out (round 5, Enzo)
# the caparison turned out at most this far (degrees): Geoffrey's spread like a wide skirt in the
# walk (round 10, Enzo: "Rock fixen"; the paladins share the model)
MOUNT_CLOTH_MAX = {"pal1": float(os.environ.get("BM_MOUNT_MAX_PAL1", "25"))}


def mount_skin(bs, body, pose, W, skip):
    """the horse body's skin as (bone, offset in the bone's frame) points, each vertex on its
    strongest bone (not the rider, the tail or the caparison: `skip`), thinned to MOUNT_SKIN"""
    try:
        gm = gmodel.GModel(body)
        ev = gm.envelope
        if not ev:
            return []
        sk = ev.skinned(bs, pose)
    except Exception:  # noqa: BLE001
        return []
    pts = []
    for sl, v in ev.vertices.items():
        inf = v["influences"]
        if any(i in skip for i, _ in inf):
            continue
        b = max(inf, key=lambda iw: iw[1])[0]
        R, o = br.rot(W[b]), br.pos(W[b])
        d = [sk[sl][0][k] - o[k] for k in range(3)]
        pts.append((b, [sum(R[r][k] * d[r] for r in range(3)) for k in range(3)]))
    step = max(1, len(pts) // MOUNT_SKIN)
    return pts[::step]


MOUNT_SKIN = 600
MOUNT_SKIN_CLEAR = 0.3   # the caparison kept this far outside the skin


def mount_cloth(rt, bs, W, P, kids, rest, body=None, pose=None):
    """the mount's own caparison chains (*cape* below the horse's hips / spine: Titania's blue
    one, the paladin horses'): held in the battle idle they stay put while the map's walk
    swings the horse's legs, whose thighs came through the back of it (Enzo). They get the
    skirt rule against the mount's legs: turned out / back from the body until the legs,
    MOUNT_THICK thick, are CLOTH_MARGIN degrees inside"""
    mapped = {b for _, b, _ in rt.pairs}
    hips = next((n.index for n in bs.nodes if n.name == "Hips"), None)
    rider = _subtree(bs, hips) if hips is not None else set()
    cape = lambda i: "cape" in bs.nodes[i].name.lower() and i not in rider
    legs = [(n.index, n.parent if n.parent >= 0 and MOUNT_LEG.search(bs.nodes[n.parent].name) else None)
            for n in bs.nodes if n.index not in rider and MOUNT_LEG.search(n.name) and not n.name.startswith("_")]
    if not legs:
        return []
    skin = []
    if body is not None and pose is not None:
        skip = set(rider) | {n.index for n in bs.nodes if "tail" in n.name.lower() or cape(n.index)}
        skin = mount_skin(bs, body, pose, W, skip)
    out = []
    for n in bs.nodes:
        i = n.index
        if not cape(i) or i in mapped or (n.parent >= 0 and cape(n.parent)):
            continue
        sub = _subtree(bs, i)
        tip = max(sub, key=lambda j: sum((x - y) ** 2 for x, y in zip(P[j], P[i])))
        d = [x - y for x, y in zip(P[tip], P[i])]
        ln = math.sqrt(sum(x * x for x in d))
        if ln < 1e-3 or n.parent < 0:
            continue
        f = n.parent   # the body joint it hangs from (horse hips / spine)
        mid = [(x + y) / 2 - z for x, y, z in zip(P[tip], P[i], P[f])]
        mid[1] = 0.0
        Rf = br.rot(W[f])
        h = [sum(Rf[r][k] * mid[r] for r in range(3)) for k in range(3)]
        th, mg = MOUNT_CLOTH_TUNE.get(getattr(rt, "model", None), (MOUNT_THICK, CLOTH_MARGIN))
        out.append({"node": i, "anchor": f, "frame": f, "tip": tip, "h": h, "legs": legs, "skin": skin,
                    "width": max(0.5 * ln, 1.0), "thick": th, "margin": mg, "held": rt.held.get(i, rest),
                    "base": None})
        if getattr(rt, "model", None) in MOUNT_CLOTH_MAX:
            out[-1]["max"] = MOUNT_CLOTH_MAX[rt.model]
    return out


HEAD_YAW = {"thm1": 15.0, "thm2": 15.0}   # degrees to the unit's right (Volke, Sothe)
CAPE_NAME = re.compile(r"mant|cape|cloak", re.I)
CAPE_DIR = {"reng": (-0.114, -1.0)}   # heri's cape (x, z in the hips' frame)
# a cape lifted less far off the legs (margin, max in degrees): the generic sage's cape stood far
# out (Enzo, NPC round: "zu groß und weit")
# skirts / dresses (margin, max): Mist's short skirt was lifted up to her waist, Mia's and Lucia's
# long dresses opened (round 5, Enzo)
SKIRT_TUNE = {"bsm2": (0.0, 0.0), "nasr": (6.0, 20.0), "sam1": (6.0, 20.0), "sam2": (6.0, 20.0), "sam3": (6.0, 20.0), "mist": (0.0, 0.0), "misv": (4.0, 25.0), "sase": (0.0, 0.0), "smf1": (14.0, 85.0), "smf2": (14.0, 85.0)}
# capes turned in toward the body by this many degrees, each chain about its own outward
# direction: the sages' bell-shaped cloaks (round 5, Enzo: Tormod, Bastian, the generic sage)
# cloth chains left as in the battle model (held on their parent, not laid on the mount):
# Mist's scarf as valkyrie (round 7: "Schal so wie im Kampfmodell")
CLOTH_SKIP = {"misv": r"Mantle"}
CAPE_TUCK = {}   # round 8: the sages' cloaks hang instead (CAPE_HANG)
CAPE_TUNE = {"nasr": (10.0, 30.0), "sase": (0.0, 0.0), "sam1": (4.0, 30.0), "sam2": (4.0, 30.0), "sam3": (4.0, 30.0), "bsm2": (0.0, 0.0),   # Oliver: it rose through his collar in the walk (Enzo 2026-12-25)
             "heri": (24.0, 85.0), "reng": (24.0, 85.0)}   # Ike: legs came through in the walk (round 5)


def cloth_units(rt, bs, base, body=None):
    """cloth chains of a battle model that the retarget holds in the battle idle: nodes named
    like a cape / skirt (CLOTH) below a "Hips" joint (rider included, not the horse), not
    mapped, starting where the parent is no cloth or a cloth node that branches (manto_Base ->
    mantoL1 / mantoN1 / mantoR1). Each gets its tip (farthest node of the chain in the idle),
    the direction to push it (in the hips' frame: back of the body for a cape hanging from the
    chest, away from the hips for a skirt flap) and the leg segments
    (children of the hips other than the spine and cloth)"""
    mapped = {b for _, b, _ in rt.pairs}
    idle = base.sample(base.start_frame)
    W = bs.world_matrices(idle)
    P = [br.pos(m) for m in W]
    kids = {}
    for n in bs.nodes:
        kids.setdefault(n.parent, []).append(n.index)
    cloth = lambda i: bool(CLOTH.search(bs.nodes[i].name)) and not bs.nodes[i].name.startswith("Horse")
    # the body's front in the battle idle: from the feet to the toes
    fwd = [0.0, 0.0, 0.0]
    for n in bs.nodes:
        if "toe" in n.name.lower() and n.parent >= 0 and "toe" not in bs.nodes[n.parent].name.lower():
            fwd = [f + x - y for f, x, y in zip(fwd, P[n.index], P[n.parent])]
    fwd = fwd if fwd[0] ** 2 + fwd[2] ** 2 > 1e-6 else None
    seat = getattr(rt, "seat", None)
    out = []
    rest = {"flags": 0, "values": {}}
    roots = cloth_roots(bs, mapped)
    skip = CLOTH_SKIP.get(getattr(rt, "model", None))
    if skip:   # kept in the battle idle on its parent (held)
        roots = [(i, sub) for i, sub in roots if not re.search(skip, bs.nodes[i].name)]
    hips = next((n.index for n in bs.nodes if n.name == "Hips"), None)
    height = None
    if seat and body and hips is not None:
        def body_of(i):
            while i >= 0 and CLOTH.search(bs.nodes[i].name):
                i = bs.nodes[i].parent
            return i
        # a rider without a cape (Titania): the skirt flaps behind her hips are laid back over
        # the horse's croup, where the map model has its cape (Enzo)
        if all(body_of(i) == hips for i, _ in roots):
            try:
                height = MountSurface(bs, body, _subtree(bs, hips), seat[1])
                height.add(idle)
            except Exception:  # noqa: BLE001
                height = None
    for i, sub in roots:
        par = bs.nodes[i].parent
        a = par
        while a >= 0 and bs.nodes[a].name != "Hips":
            a = bs.nodes[a].parent
        if seat:
            # a rider's cape / skirt lies on the mount as in the battle idle (Titania's and
            # Oscar's capes over the horse's back, Enzo): its world rotation follows the
            # mount's hips / spine (the seat anchor), not the rider's legs
            anc = seat[1]
            mb = MOUNT_CAPE_BODY.get(getattr(rt, "model", None))
            if mb and mb[1] and re.search(mb[0], bs.nodes[i].name):
                anc = next((n.index for n in bs.nodes if n.name == mb[1]), anc)
            Ma = br.tr(br.rot(W[anc]))
            u = {"node": i, "mount": anc, "held": rt.held.get(i, rest),
                 "rel": br.mul(Ma, br.rot(W[i]))}
            fwd = [P[hips][0] - P[seat[1]][0], 0.0, P[hips][2] - P[seat[1]][2]]
            fl = math.sqrt(fwd[0] ** 2 + fwd[2] ** 2)
            off = [P[i][0] - P[hips][0], 0.0, P[i][2] - P[hips][2]]
            if height and fl > 1e-6 and (off[0] * fwd[0] + off[2] * fwd[2]) / fl < -0.2:
                fwd = [x / fl for x in fwd]
                lat = [o - fwd[k] * (off[0] * fwd[0] + off[2] * fwd[2]) for k, o in enumerate(off)]
                ll = math.sqrt(lat[0] ** 2 + lat[2] ** 2) or 1.0
                hd = [-fwd[k] + 0.25 * lat[k] / ll for k in range(3)]
                hl = math.sqrt(hd[0] ** 2 + hd[2] ** 2)
                hd = [x / hl for x in hd]
                chain = [i]
                while True:
                    nxt = [n.index for n in bs.nodes if n.parent == chain[-1] and n.index in sub]
                    if len(nxt) != 1:
                        break
                    chain.append(nxt[0])
                if len(chain) > 1:
                    # in the anchor's frame (Ma = its rotation transposed)
                    o = P[seat[1]]
                    Pa = {j: [sum(Ma[r][k] * (P[j][k] - o[k]) for k in range(3)) for r in range(3)] for j in chain}
                    Ra = {j: br.mul(Ma, br.rot(W[j])) for j in chain}
                    ha = [sum(Ma[r][k] * hd[k] for k in range(3)) for r in range(3)]
                    ha[1] = 0.0
                    u["drape"] = (Pa, Ra, chain, ha, height)
                    redrape(u, rt.held, rest)
            out.append(u)
            continue
        tip = max(sub, key=lambda j: sum((x - y) ** 2 for x, y in zip(P[j], P[i])))
        d = [x - y for x, y in zip(P[tip], P[i])]
        if sum(x * x for x in d) < 1e-6:
            continue
        ln = math.sqrt(sum(x * x for x in d))
        body = par
        while body >= 0 and cloth(body):
            body = bs.nodes[body].parent
        Ra = br.rot(W[a])
        mid = [(x + y) / 2 - z for x, y, z in zip(P[tip], P[i], P[a])]
        # pushed which way: the chain's own direction failed (Ike's battle cape hangs slightly
        # forward and to the side of its root, the cape flew out sideways)
        tuck = CAPE_TUCK.get(getattr(rt, "model", None))
        if tuck and CAPE_NAME.search(bs.nodes[i].name):
            d = mid                 # tucked in toward the body (below)
        elif body != a and fwd:
            d = [-x for x in fwd]   # a cape (hangs from the chest): back of the body
        else:
            d = mid                 # a skirt flap: away from the hips
        d[1] = 0.0
        h = [sum(Ra[r][k] * d[r] for r in range(3)) for k in range(3)]   # Ra^T d, hips frame
        legs, roots = [], []
        for j in kids.get(a, []):
            js = _subtree(bs, j)
            if cloth(j) or not js & mapped or any(bs.nodes[x].name in ("Head", "Neck") for x in js):
                continue
            roots.append(j)
            for x in js:
                pp = bs.nodes[x].parent
                legs.append((x, pp if pp in js else None))
        if not legs:
            continue
        width = max((abs(P[x][0] - P[y][0]) for x in roots for y in roots), default=0.0)
        width = max(width, 0.25 * ln)
        out.append({"node": i, "anchor": a, "tip": tip, "h": h, "legs": legs, "width": width,
                    "held": rt.held.get(i, rest), "frame": a, "base": par if par >= 0 and cloth(par) else None})
        if tuck and CAPE_NAME.search(bs.nodes[i].name) and abs(h[0]) > abs(h[2]):
            out[-1]["tuck"] = tuck   # side chains only: the back one tucked in went through the legs
    if seat:
        out += mount_cloth(rt, bs, W, P, kids, rest, body, idle)
    # a cape pushed the way of another model's (in the hips' frame, x / z): normal Ike's
    # battle idle stands sideways, his feet-to-toes front turned the cape out to his right;
    # the Hero's cape is right (Enzo, round 2: "nimm das als Referenz")
    ob = CAPE_OBST.get(getattr(rt, "model", None))
    if ob:
        pts = [n.index for n in bs.nodes if re.search(ob, n.name)]
        for u in out:
            if CAPE_NAME.search(bs.nodes[u["node"]].name) and "legs" in u:
                u["obst"] = pts
                u["obst_th"] = CAPE_OBST_THICK.get(rt.model, 0.0)
    tune = CAPE_TUNE.get(getattr(rt, "model", None))
    if tune:
        for u in out:
            if CAPE_NAME.search(bs.nodes[u["node"]].name):
                u["margin"], u["max"] = tune
    st = SKIRT_TUNE.get(getattr(rt, "model", None))
    if st:
        for u in out:
            if not CAPE_NAME.search(bs.nodes[u["node"]].name) and "h" in u:
                u["margin"], u["max"] = st
    want = CAPE_DIR.get(getattr(rt, "model", None))
    if want:
        for u in out:
            if CAPE_NAME.search(bs.nodes[u["node"]].name) and "h" in u:
                hl = math.hypot(u["h"][0], u["h"][2])
                wl = math.hypot(*want)
                u["h"] = [want[0] / wl * hl, u["h"][1], want[1] / wl * hl]
    # chains of one skirt / cape base are pushed one way (the sum of theirs)
    for u in out:
        if u.get("base") is not None:
            sib = [v["h"] for v in out if v["base"] == u["base"]]
            u["h"] = [sum(v[k] for v in sib) for k in range(3)]
    return out


class BeastRetarget(_JointOrient, br.Retarget):
    pass


# the head and the free hand keep the battle idle's pose (Enzo, round 21: Ike's hero model bent
# its head into the chest and stuck the free hand out as a stiff fist). The map skeletons' face
# and hand parts are rigid meshes whose rest orientation does not match the battle bind pose, so
# copying their rotation turned the battle head 30-60 degrees and the left hand up to 90 away
# from the idle. The head then stays as in the battle idle relative to the chest (it still turns
# with the chest), the left hand relative to the forearm (the arm still swings). Bow users (the
# bow is in the left hand) and models with a shield keep the mapped left hand.
KEEP_HEAD = os.environ.get("BM_KEEP_HEAD", "1") != "0"
KEEP_LHAND = os.environ.get("BM_KEEP_LHAND", "1") != "0"
HEAD_PITCH = None if os.environ.get("BM_HEAD_PITCH", "25") == "off" else float(os.environ.get("BM_HEAD_PITCH", "25"))
# only Ike (Enzo, round 22: every other model looked right with the copied head and hand).
# Promoted Ike (Ranger / Lord: battle model heri on the map folder lord2): head and free hand;
# in the walk his chest is also turned `upright` degrees back (round 25: the walk leaned 27
# degrees forward and the head hung down). Normal Ike (reng on lord, round 28): the head only,
# raised to 15 degrees, so it shows above the cape's collar from behind; hand and cape as before
_env = lambda k, d: float(os.environ.get(k, d))
HOLD_IDLE = {("lord2", "heri"): {"lhand": True, "pitch": None, "upright": _env("BM_WALK_UPRIGHT", "15"),
                                 "walk_pitch": _env("BM_WALK_PITCH", "10")},
             ("lord", "reng"): {"lhand": False, "pitch": _env("BM_RENG_HEAD_PITCH", "15"), "upright": 0.0}}
# the head faces where the body goes, as on the map models (Enzo, gallery review 2026-12-18:
# Ike, Volke and Sothe looked to the side; the battle idles turn the head towards the foe)
# round 4 (Enzo): not down at the toe, simply straight ahead
for _k in (("lord2", "heri"), ("lord", "reng")):
    HOLD_IDLE[_k]["face"] = True
    HOLD_IDLE[_k]["pitch"] = _env("BM_IKE_HEAD_PITCH", "0")
for _k in (("thief", "thm1"), ("thief2", "thm1"), ("thief", "thm2")):
    HOLD_IDLE[_k] = {"lhand": False, "pitch": _env("BM_THIEF_HEAD_PITCH", "0"), "upright": 0.0, "face": True}
_lr = os.environ.get("BM_LHAND_ROLL")
LHAND_ROLL = {"neps": float(_lr) if _lr else 0.0}
SHIELDS = re.compile(r"^(tate|shield|sheld|bw\d|BW\d)", re.I)


# winged laguz in human form (Reyson, Leanne, Tibarn; Ulki, Janaff, Naesala since 2026-12-25: their
# wings stood still in the walk, and the battle idle's beat was swept forward on the lying body): the battle model's wings take the map
# model's wing chain (round 6, Enzo: "Flügel fixen": held in the battle idle they wrapped round
# the body, the map model spreads them)
HUMAN_WINGS = {"rieu", "lear", "tiba", "haw2", "haw3", "naes"}
# map wing chains (left, right) with names of their own, three joints for the battle wing's outer
# bones: bird_fath (Tibarn), bird_crne (Naesala), bird_share (Ulki, Janaff)
WING_CHAINS = ((("joint12", "joint13", "joint14"), ("joint15", "joint16", "joint17"), "joint11", "bird_fath"),
               (("joint21", "joint22", "joint23"), ("joint25", "joint26", "joint27"), "joint20", "bird_crne"),
               (("Wing_L_J1", "Wing_L_J3", "Wing_L_J4"), ("Wing_R_J1", "Wing_R_J3", "Wing_R_J4"), "Wing_J0", "bird_share"))


# battle wings folded up in the bind pose (flat side to the side): the bone direction alone left
# their roll, so they flew with the flat side forward (Enzo, review 3: Ulki, Janaff, Naesala)
WING_FLAT = ("haw2", "haw3", "naes", "tiba", "rieu")


def flat_wings(rt, joints):
    """the pairs' corrections for the wing bones: span and trailing edge of the battle wing (bind
    pose: up and back, trailing edge back and down) onto those of the map wing (spread to the
    side, trailing edge down)"""
    import numpy as np

    def frame(span, trail):
        s = np.array(span, float)
        s /= np.linalg.norm(s)
        t = np.array(trail, float)
        t -= s * (t @ s)
        t /= np.linalg.norm(t)
        return np.column_stack([s, t, np.cross(s, t)])
    names = {n.name: n.index for n in rt.b.nodes}
    mnames = {n.name: n.index for n in rt.m.nodes}
    mp = lambda n: np.array(br.pos(rt.mrest[mnames[n]]), float)
    bp = lambda n: np.array(br.pos(rt.brest[names[n]]), float)
    fix = {}
    for mj, bj, mc, bc in joints:
        md = mp(mj) - mp(mc[1:]) if mc[0] == "@" else mp(mc) - mp(mj)
        fix[names[bj]] = (frame(md, (0, -1, 0)) @ frame(bp(bc) - bp(bj), (0, -1, -1)).T).tolist()
    rt.pairs = [(m, b, fix.get(b, c)) for m, b, c in rt.pairs]


def human_wing_joints(mscene, bscene, model):
    mn = {n.name for n in mscene.nodes}
    bn = {n.name for n in bscene.nodes}
    by = {n.index: n.name for n in mscene.nodes}
    parent = {n.name: by.get(n.parent) for n in mscene.nodes}
    js = []
    for S, s in (("L", "l"), ("R", "r")):
        own = next((c for c in WING_CHAINS if (c[3] != "bird_share" or model in WING_FLAT) and all(parent.get(c[i][0]) == c[2] and set(c[i]) <= mn for i in (0, 1))), None)
        if own:
            m3 = own[0 if S == "L" else 1]
            if model in WING_FLAT:   # the whole wing spread from the shoulder blade
                b4 = ["%s_%s" % (s, x) for x in ("wing_bone_01", "wing_bone_02", "wing_bone_03", "feather_04", "feather_04_tip")]
                if all(x in bn for x in b4):
                    js += [(m3[0], b4[0], m3[1], b4[1]), (m3[0], b4[1], m3[1], b4[2]),
                           (m3[1], b4[2], m3[2], b4[3]), (m3[2], b4[3], "@" + m3[1], b4[4])]
                continue
            b3 = ["%s_wing_bone_03" % s, "%s_feather_04" % s, "%s_feather_04_tip" % s]
            if all(x in bn for x in b3):
                js += [(m3[0], b3[0], m3[1], b3[1]), (m3[1], b3[1], m3[2], b3[2]), (m3[2], b3[2], "@" + m3[1], None)]
            continue
        chain = next((c for c in (["%s_wing%d" % (S, k) for k in (1, 2, 3, 4)],
                                  ["Wing_%s_J%d" % (S, k) for k in (1, 2, 3, 4)]) if all(x in mn for x in c)), None)
        bc = ["%s_wing_bone_01" % s, "%s_wing_bone_02" % s, "%s_wing_bone_03" % s, "%s_feather_04" % s]
        if not chain or not all(x in bn for x in bc):
            continue
        for k in range(3):
            js.append((chain[k], bc[k], chain[k + 1], bc[k + 1]))
        js.append((chain[3], bc[3], "@" + chain[2], None))
    return js


class PorRetarget(_JointOrient, br.Retarget):
    def __init__(self, mscene, bscene, base, bow=False, hold=None, model=None):
        keep = br.canonical_names
        br.canonical_names = por_names
        joints = joints_for(bscene)
        if model in HUMAN_WINGS:
            wj = human_wing_joints(mscene, bscene, model)
            if wj:
                raw = {x for j in wj for x in (j[0], j[2]) if x}
                br.canonical_names = lambda sc: dict(por_names(sc), **{n.name: n.index for n in sc.nodes if n.name in raw})
                joints = joints + wj
        drop = set()
        if hold and KEEP_HEAD:
            drop.add("head")
        if hold and hold.get("lhand") and KEEP_LHAND and not bow and not any(SHIELDS.match(n.name) for n in bscene.nodes):
            drop.add("hand_l")
        joints = [j for j in joints if j[0] not in drop]
        try:
            super().__init__(mscene, bscene, base, joints=joints)
        finally:
            br.canonical_names = keep
        if model in WING_FLAT and model in HUMAN_WINGS and wj:
            flat_wings(self, wj)
        names = {n.name: n.index for n in bscene.nodes}
        if model in WING_SCALE:
            self.scaled = dict(getattr(self, "scaled", {}) or {})
            # the mapped joints (a scale track is only written for an animated one)
            for w in ("l_wing_bone_03", "r_wing_bone_03"):
                if w in names:
                    self.scaled[names[w]] = WING_SCALE[model]
        for w in HIDE_PARTS.get(model, ()):
            if w in names:
                i = names[w]
                if i in {b for _, b, _ in self.pairs}:
                    self.scaled = dict(getattr(self, "scaled", {}) or {})
                    self.scaled[i] = 0.01   # 0 is drawn at full size by the game
                else:
                    h = dict(self.held.get(i) or {"flags": 0, "values": {}})
                    h["flags"] = h.get("flags", 0) | 0x08
                    h["values"] = {**h.get("values", {}), 0: 0.01, 1: 0.01, 2: 0.01}
                    self.held[i] = h
        if model in JOINT_SCALE:
            self.scaled = dict(getattr(self, "scaled", {}) or {})
            for w, z in JOINT_SCALE[model].items():
                if w in names:
                    self.scaled[names[w]] = z
        # the left hand turned about the forearm (degrees), per model: the shield is skinned to
        # the hand, and the bone direction alone left its roll so the face pointed into the body
        # (Enzo, gallery review: Nephenee's shield on her back)
        roll = LHAND_ROLL.get(bscene.nodes[0].name.split("_")[0] if model is None else model, 0.0)
        hb = next((names[k] for k in ("LeftHand", "Lefthand") if k in names), None)
        if roll and hb is not None:
            ch = next((n.index for n in bscene.nodes if n.parent == hb), None)
            if ch is not None:
                axis = br.norm([a - b for a, b in zip(br.pos(self.brest[ch]), br.pos(self.brest[hb]))])
                Rb = gmodel_axis_angle(axis, math.radians(roll))
                self.pairs = [(m_, b_, br.mul(c_, Rb) if b_ == hb else c_) for m_, b_, c_ in self.pairs]
        self.pitch = hold.get("pitch") if hold and hold.get("pitch") is not None else HEAD_PITCH
        self.level = (names.get("Neck"), names.get("Head")) if hold and KEEP_HEAD and self.pitch is not None else None
        if self.level and None in self.level:
            self.level = None
        self.face = (hold.get("face") or False) if hold else False
        self.model = model
        self.upright = hold.get("upright", 0.0) if hold else 0.0
        self.walk_pitch = hold.get("walk_pitch") if hold else None
        self.walk = False
        self.trunk = [names.get(x) for x in ("Spine", "Hips", "Neck", "LeftFoot", "LeftToeBase", "RightFoot", "RightToeBase")]
        if None in self.trunk:
            self.upright = 0.0
        self.bind = bscene.world_matrices()
        self.neck_idle = self.held.get(self.level[0]) if self.level else None
        # a shield bone that is not below the hand (neps: Shield1 below LeftUpLeg, set by the
        # battle motions on their own): held at the idle's first frame it went with the thigh
        # and sat on her back (Enzo, gallery review: Nephenee). It follows the left hand now,
        # as it lies against the hand in the battle idle
        self.shield = []
        lh = next((names[k] for k in ("_l_hand_", "LeftHand", "Lefthand") if k in names), None)
        if lh is not None and base is not None:
            import numpy as np
            m4 = lambda m: np.vstack([np.array(m, float)[:3, :4], [0.0, 0.0, 0.0, 1.0]])
            self._m4 = m4
            Wi = bscene.world_matrices(base.sample(base.start_frame))
            mapped = {b for _, b, _ in self.pairs}
            for n in bscene.nodes:
                if not re.match(r"^shield\d+$", n.name, re.I) or n.index in mapped:
                    continue
                a, under = n.parent, False
                while a >= 0:
                    under |= a == lh or bscene.nodes[a].name.lower().startswith("shield")
                    a = bscene.nodes[a].parent
                if not under:
                    self.shield.append((n.index, lh, np.linalg.inv(m4(Wi[lh])) @ m4(Wi[n.index])))
                    self.held.pop(n.index, None)
                    if model in SHIELD_FROM_MAP:
                        # the map model's shield is drawn instead (map_shield): this one hidden
                        # (Enzo, round 2: Nephenee's shield sat wrong on the arm)
                        self.scaled = dict(getattr(self, "scaled", {}) or {})
                        self.scaled[n.index] = 0.0

    def frame(self, pose, ik=False):
        out, trans = super().frame(pose, ik)
        if self.upright and self.walk:
            self._upright(out, trans)
        if self.level:
            self._level_head(out, trans)
        if self.shield:
            self._shield(out, trans)
        return out, trans

    def _shield(self, out, trans):
        import numpy as np
        W = self.b.world(self._bpose(out, trans))
        for s, lh, rel in self.shield:
            M = self._m4(W[lh]) @ rel
            par = self.b.nodes[s].parent
            L = np.linalg.inv(self._m4(W[par])) @ M
            R = L[:3, :3] / np.linalg.norm(L[:3, :3], axis=0)
            out[s] = self._strip(s, br.euler_xyz([list(r) for r in R]))
            trans[s] = [float(L[0, 3]), float(L[1, 3]), float(L[2, 3])]

    def _upright(self, out, trans):
        """the walk's chest turned back by `upright` degrees in the body's forward plane (the
        hips to the neck); the arms and the head on it turn with it"""
        spine, hips, neck, lf, lt, rf, rt_ = self.trunk
        if spine not in out:
            return
        bp = self._bpose(out, trans)
        if self.neck_idle:
            bp.setdefault(neck, self.neck_idle)
        W = self.b.world(bp)
        P = Places(W)
        f = [P[lt][k] - P[lf][k] + P[rt_][k] - P[rf][k] for k in range(3)]
        f[1] = 0.0
        n = math.sqrt(f[0] ** 2 + f[2] ** 2)
        if n < 1e-6:
            return
        f = [x / n for x in f]
        d = [P[neck][k] - P[hips][k] for k in range(3)]
        fw, up = d[0] * f[0] + d[2] * f[2], d[1]
        lat = [d[k] - fw * f[k] for k in range(3)]
        lat[1] = 0.0
        a = math.atan2(fw, up)
        b = a - math.radians(min(self.upright, max(0.0, math.degrees(a))))
        r = math.hypot(fw, up)
        t = [lat[0] + r * math.sin(b) * f[0], r * math.cos(b), lat[2] + r * math.sin(b) * f[2]]
        Rs = br.mul(br.align(d, t), br.rot(W[spine]))
        par = self.b.nodes[spine].parent
        out[spine] = self._strip(spine, br.euler_xyz(br.mul(br.tr(br.rot(W[par])), Rs)))

    def _level_head(self, out, trans):
        """the head's face axis (bind +z) is raised to HEAD_PITCH degrees above level: the battle
        idles look down into the fight (heri 15 degrees below its bind axis), and seen from the
        map camera above even a level bind axis hid the face under the hair (Enzo, round 21:
        25 shows Ike's face). The neck is turned about the horizontal axis only, the head keeps
        its turn to the side"""
        neck, head = self.level
        bp = self._bpose(out, trans)
        if self.neck_idle:   # the neck's track is written here, not as a held one
            bp[neck] = self.neck_idle
        W = self.b.world(bp)
        M = br.mul(br.rot(W[head]), br.tr(br.rot(self.bind[head])))
        f = [M[k][2] for k in range(3)]
        h = math.sqrt(f[0] ** 2 + f[2] ** 2)
        if h < 0.3:
            return
        a = math.radians(self.walk_pitch if self.walk and self.walk_pitch is not None else self.pitch)
        hx, hz = f[0] / h, f[2] / h
        if self.face and None not in self.trunk:
            # the body's forward: from the heels to the toes of both feet
            _, _, _, lf, lt, rf, rt_ = self.trunk
            P = Places(W)
            g = [P[lt][0] - P[lf][0] + P[rt_][0] - P[rf][0], P[lt][2] - P[lf][2] + P[rt_][2] - P[rf][2]]
            if self.face == "ltoe" and not self.walk:
                # standing: towards the left toe, from between the heels (Enzo, round 2:
                # Ike looks about at his left toe tip, as the map model)
                g = [P[lt][0] - (P[lf][0] + P[rf][0]) / 2, P[lt][2] - (P[lf][2] + P[rf][2]) / 2]
            n = math.hypot(g[0], g[1])
            if n > 1e-6:
                hx, hz = g[0] / n, g[1] / n
        yaw = math.radians(HEAD_YAW.get(getattr(self, "model", None), 0.0))
        if yaw:
            # turned to the unit's right (forward x up), Enzo round 3: Volke, Sothe
            hx, hz = hx * math.cos(yaw) - hz * math.sin(yaw), hz * math.cos(yaw) + hx * math.sin(yaw)
        t = [hx * math.cos(a), math.sin(a), hz * math.cos(a)]
        if self.face == "ltoe" and not self.walk and None not in self.trunk:
            # standing: the face straight at the left toe tip, down from the head (Enzo,
            # round 3: Ike looks down, not ahead)
            lt = self.trunk[4]
            P = Places(W)
            d = [P[lt][k] - P[head][k] for k in range(3)]
            dl = math.sqrt(sum(c * c for c in d))
            if dl > 1e-6:
                t = [c / dl for c in d]
        if self.face:
            # the whole head turned, not only its face axis: the side tilt of the battle idle
            # goes too, it looks straight ahead (Enzo, round 2: Volke and Sothe looked down to
            # the side). Bind: face +z, up +y
            up = [0.0, 1.0, 0.0]
            d = sum(up[k] * t[k] for k in range(3))
            y = [up[k] - d * t[k] for k in range(3)]
            ny = math.sqrt(sum(c * c for c in y)) or 1.0
            y = [c / ny for c in y]
            x = [y[1] * t[2] - y[2] * t[1], y[2] * t[0] - y[0] * t[2], y[0] * t[1] - y[1] * t[0]]
            Mt = [[x[r], y[r], t[r]] for r in range(3)]
            Rn = br.mul(br.mul(Mt, br.tr(M)), br.rot(W[neck]))
        else:
            Rn = br.mul(br.align(f, t), br.rot(W[neck]))
        par = self.b.nodes[neck].parent
        out[neck] = self._strip(neck, br.euler_xyz(br.mul(br.tr(br.rot(W[par])), Rn)))


def map_weapon_axis(mbody, ms, part, lance=False):
    """the direction the map model's weapon mesh on node `part` points in that node's frame
    (its bind pose: the part's inverse bind matrix, not its rest transform): the mesh's long
    axis, towards the blade. Weapons are held like on the map models (Enzo): most parts lie
    near +z but tilted (the lord's and armours' swords and lances 22 degrees, the knights'
    lances 7), the wyvern riders' lance along +x (Jill's pointed out sideways)"""
    try:
        gm = gmodel.GModel(mbody)
        ib = ms.nodes[part].inv_bind
        pts = []
        for me in gm.meshes:
            for _, vs in me.primitives:
                for v in vs:
                    node = me.palette[v["pnmtx"] // 3] if me.palette and "pnmtx" in v else me.node
                    if node == part and "pos" in v:
                        pts.append(gmodel.mat_apply(ib, gm.positions[v["pos"]]))
    except Exception:  # noqa: BLE001
        return [0.0, 0.0, 1.0]
    if len(pts) < 4:
        return [0.0, 0.0, 1.0]
    n = len(pts)
    c = [sum(v[k] for v in pts) / n for k in range(3)]
    q = [[v[k] - c[k] for k in range(3)] for v in pts]
    C = [[sum(v[a] * v[b] for v in q) for b in range(3)] for a in range(3)]
    ax = [0.0, 0.0, 1.0]
    for _ in range(60):   # the principal axis (power iteration)
        ax = [sum(C[a][b] * ax[b] for b in range(3)) for a in range(3)]
        ln = math.sqrt(sum(x * x for x in ax)) or 1.0
        ax = [x / ln for x in ax]
    # elongation: the spread across the axis must be small against the length
    pr = [sum(v[k] * ax[k] for k in range(3)) for v in pts]
    lo, hi = min(pr), max(pr)
    L = hi - lo
    side = [math.sqrt(max(sum(x * x for x in d) - sum(d[k] * ax[k] for k in range(3)) ** 2, 0.0))
            for d in q]
    if L < 3.0 or sum(side) / n > 0.25 * L:
        return [0.0, 0.0, 1.0]
    if abs(lo) > abs(hi):
        ax, pr, lo, hi = [-x for x in ax], [-x for x in pr], -hi, -lo
    # the blade: the far end when the grip sits at one end (swords, axes); for a weapon held
    # in the middle (lances) the clearly wider end (the spearhead, not the butt)
    if lance and abs(lo) > 0.25 * L:
        def width(keep):   # mean distance of the end's points from their centre
            e = [v for v, x in zip(pts, pr) if keep(x)]
            if not e:
                return 0.0
            m = [sum(v[k] for v in e) / len(e) for k in range(3)]
            return sum(math.dist(v, m) for v in e) / len(e)
        far = width(lambda x: x > hi - 0.2 * L)
        near = width(lambda x: x < lo + 0.2 * L)
        if near > 1.5 * far:
            ax = [-x for x in ax]
    return ax


# lances held upright, spearhead up, instead of the map part's slant (gallery round 5, Enzo:
# the soldier and Nephenee)
LANCE_UP = {"som1", "neps"}
# weapons held straight up: Ashnard's Gurgurant (round 10, Enzo: bigger again, and it must not
# go through the dragon's wing: held down at the side it crossed the wing)
UP_TILT = {m: tuple(float(x) for x in os.environ.get("BM_TILT_" + m, "0.6,0.25").split(",")) for m in ("asnd", "asn2")}
WEAPON_UP = {m: tuple(os.environ.get("BM_UP_" + m, "ax,sw").split(",")) for m in ("asnd", "asn2")}
# Boyd / the fighters and Sirkuko / the warriors hold the axe upright, blade up, as their map
# models (round 6, Enzo: "Original mit Waffe rendern, dann siehst du den Winkel"; aimed at the
# map axe head it pointed down, along the part's axis it lay flat)
# Largo / berserkers (brm1) too: aimed at the flipped head the axe stood up only standing and
# hung down walking, the original holds it up in both
for _m in ("fig1",) + tuple(m for m in ("war1", "brm1") if m not in os.environ.get("BM_AXE_SHAFT", "war1,brm1").split(",")):
    UP_TILT[_m] = tuple(float(x) for x in os.environ.get("BM_TILT_" + _m, "0.2,0.1").split(","))
    WEAPON_UP[_m] = tuple(os.environ.get("BM_UP_" + _m, "ax").split(","))
# a weapon turned about its own axis, degrees (round 5: Kieran's axe the wrong way round, the
# bandit's and Largo's axe blades pointing out sideways)
# by (model, weapon motion suffix): kni1 is Oscar's and Makalov's too (lance, sword)
WEAPON_ROLL = {("timt", "ax"): 180.0, ("kni1", "ax"): 180.0, ("pal1", "ax"): 180.0, ("bam1", "ax"): 90.0, ("brm1", "ax"): 90.0}


# bows held in the left hand along the map bow (round 6, Enzo: Rolf and Shinon "so halten wie
# original"; held in the battle grip the bow lay across the back)
BOW_AIM = {"arc1", "arc2", "sni1", "sni2", "snis"}
# a weapon pointed the other way along its axis (round 6, Enzo: "Axt verkehrt rum", checked
# against the original map models rendered with the weapon): (model, weapon motion suffix)
# by (map folder, suffix): the folders whose axe part is a flat blade / plane, so its mesh gives
# no head end (the bandits' "barbarian", Titania's "tiamat", the axe knights' "knight2");
# checked in a test render each way: Titania, Kieran and the bandit match the original then,
# the fighter, warrior, Largo and Greil did not and stay
WEAPON_FLIP = set() | {
    tuple(x.split(":")) for x in os.environ.get("BM_FLIP", "").split(",") if ":" in x}


# axes aimed at the map axe head (map_axe_head), round 9: Titania, Kieran / Oscar / Makalov
# (kni1, pal1), the bandits (bam1, brm1), Ashnard; the others still along the part's axis
AXE_HEAD = {"timt", "kni1", "pal1", "bam1", "brm1", "asnd", "asn2",
            "helg"}   # round 6 (checked round 14): Greil's axe over the shoulder as his map model
# poleaxes (warriors, berserkers): aimed along the haft at the blade, frame by frame as the map
# model holds it (round 15, Enzo: "Waffenposition wie im Original"; held straight up it did not
# follow the map model's stand / walk)
AXE_SHAFT = set(x for x in os.environ.get("BM_AXE_SHAFT", "war1,brm1").split(",") if x)
AXE_HEAD |= set(x for x in os.environ.get("BM_AXE_HEAD", "").split(",") if x)


def map_axe_head(mbody, ms, part, shaft=False):
    """("head", centre, normal, grip) for an axe: the map models' axe parts are mostly the
    blade alone, a flat quad (the bandits' pPlane4, Titania's Ax_Blade) with no long axis, so
    the weapon is aimed from the grip (the hand above the part) at the blade's centre, and
    turned about that line so its blade lies in the quad's plane (round 9, Enzo: the axes
    still held unlike the originals). centre / normal in the part's frame"""
    try:
        gm = gmodel.GModel(mbody)
        ib = ms.nodes[part].inv_bind
        pts = []
        for me in gm.meshes:
            for _, vs in me.primitives:
                for v in vs:
                    node = me.palette[v["pnmtx"] // 3] if me.palette and "pnmtx" in v else me.node
                    if node == part and "pos" in v:
                        pts.append(gmodel.mat_apply(ib, gm.positions[v["pos"]]))
    except Exception:  # noqa: BLE001
        return None
    if len(pts) < 3:
        return None
    n = len(pts)
    c = [sum(v[k] for v in pts) / n for k in range(3)]
    q = [[v[k] - c[k] for k in range(3)] for v in pts]
    C = [[sum(v[a] * v[b] for v in q) for b in range(3)] for a in range(3)]
    # the plane's normal: the direction of least spread (inverse power iteration on C + eps)
    import numpy as np
    w, V = np.linalg.eigh(np.array(C) + 1e-9 * np.eye(3))
    nrm = [float(x) for x in V[:, 0]]
    i = ms.nodes[part].parent
    grip = None
    if shaft:   # AXE_SHAFT: from the haft's middle (the part's parent mesh), not the hand
        grip = i
        i = -1
    while i >= 0:
        if "hand" in ms.nodes[i].name.lower():
            grip = i
            break
        i = ms.nodes[i].parent
    if grip is None:
        p1 = ms.nodes[part].parent
        grip = ms.nodes[p1].parent if p1 >= 0 and ms.nodes[p1].parent >= 0 else p1
    if grip is None or grip < 0:
        return None
    # the grip: the centre of the hand's own mesh, not its joint (the bandits' hand cube
    # pCube17 pivots 4 units off its mesh, round 10: the axe stood up from the shoulder)
    gp = []
    gib = ms.nodes[grip].inv_bind
    for me in gm.meshes:
        for _, vs in me.primitives:
            for v in vs:
                node = me.palette[v["pnmtx"] // 3] if me.palette and "pnmtx" in v else me.node
                if node == grip and "pos" in v:
                    gp.append(gmodel.mat_apply(gib, gm.positions[v["pos"]]))
    gc = [sum(v[k] for v in gp) / len(gp) for k in range(3)] if gp else [0.0, 0.0, 0.0]
    return ("head", c, nrm, grip, gc)


def along_haft(ms, mk, head, anim):
    """a hand axe's head (map_axe_head) with the grip moved so that the axe points along its haft,
    from the marker _ha2_ (the grip) to _ha1_ (the edge): from the hand the blade of the short axe
    lies to the side"""
    k2 = next((n.index for n in ms.nodes if n.name == "_ha2_"), None)
    if k2 is None:
        return head
    part = mk.parent
    W = br.map_world(ms, anim.sample(anim.start_frame))
    d = br.norm([p - q for p, q in zip(br.pos(W[mk.index]), br.pos(W[k2]))])
    R = br.rot(W[part])
    u = [sum(R[k][j] * d[k] for k in range(3)) for j in range(3)]
    return head[:3] + (part, [x - 10.0 * y for x, y in zip(head[1], u)]) + head[5:]


# a map bow's grip, upper and lower limb
MAP_BOWS = (("Bow", "Bow_up", "Bow_down"), (None, "bow1", "bow2"), ("pCube3", "pCube4", "pCube5"))


def map_bow(mbody, ms):
    """((node, centre of its mesh) of a map bow's grip, upper and lower limb) or None"""
    ix = {}
    for n in ms.nodes:
        ix.setdefault(n.name, n.index)
        ix.setdefault(n.name.split("|")[-1], n.index)
    for names in MAP_BOWS:
        if names[1] in ix and names[2] in ix and (
                names[0] is None or ix.get(names[0]) == ms.nodes[ix[names[1]]].parent):
            low, up = ix[names[2]], ix[names[1]]
            gm = gmodel.GModel(mbody)
            out = []
            for i in (ms.nodes[up].parent, up, low):
                pts = [gmodel.mat_apply(ms.nodes[i].inv_bind, gm.positions[v["pos"]]) for me in gm.meshes
                       for _, vs in me.primitives for v in vs if "pos" in v
                       and (me.palette[v["pnmtx"] // 3] if me.palette and "pnmtx" in v else me.node) == i]
                if not pts:
                    return None
                out.append((i, [sum(p[k] for p in pts) / len(pts) for k in range(3)]))
            return tuple(out)
    return None


def weapon_aim(ms, bs, motion, mbody=None, model=None, folder=None, fight=None):
    """(map weapon part, battle holder, _r_hand_, J) for Retarget.aim, or None. The port puts
    the weapon model on _r_hand_ (unit matrix x hand matrix x J^-1, J = the joint orients from
    the hand up to the root, fn_800656C8 as the class change scene); xwp weapons and the map's
    weapon parts (parent of _sw1_, _ax1_, ...) both point along +z. Copying the arm alone left
    the weapon in the battle grip's direction (Mia's sword up, Enzo). fight: a fighting motion
    (GAnim): the weapon points exactly where the map weapon does"""
    suf = os.path.splitext(motion)[0].split("_")[-1]
    if suf not in ("sw", "ax", "sp", "ha", "ja") + (("bw",) if model in BOW_AIM or fight else ()):
        return None
    mk = next((n for n in ms.nodes if n.name == "_%s1_" % suf), None)
    # bows on the left hand (battlemodels.cpp: item type 3 on _l_hand_)
    hand = next((n for n in bs.nodes if n.name == ("_l_hand_" if suf == "bw" else "_r_hand_")), None)
    if hand is None and suf == "bw":
        hand = next((n for n in bs.nodes if n.name == "lhand"), None)
    if mk is None or hand is None or mk.parent < 0 or hand.parent < 0:
        return None
    holder = hand.parent
    if "forearm" in bs.nodes[holder].name.lower():
        holder = hand.index   # no hand joint above _r_hand_ (red / white dragon riders)
    J = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
    i = hand.index
    while i >= 0:
        n = bs.nodes[i]
        if n.flags & 0x40:
            J = br.mul(J, br.rot(gmodel.mat_euler(*n.values[9:12], n.rot_order)))
        i = n.parent
    if fight and suf == "bw":   # (the map's _bw1_ marks the arrow)
        parts = map_bow(mbody, ms)
        return (mk.parent, holder, hand.index, J, ("bow",) + parts) if parts else None
    if not fight and suf in WEAPON_UP.get(model, ()):
        return (mk.parent, holder, hand.index, J, "up")
    if not fight and model in LANCE_UP and suf in ("sp", "ja"):
        return (mk.parent, holder, hand.index, J, "up")
    if (suf == "ax" and (model in AXE_HEAD or model in AXE_SHAFT) or fight and suf in ("ax", "ha")) and mbody:
        head = map_axe_head(mbody, ms, mk.parent, suf == "ax" and model in AXE_SHAFT)
        if head and fight and suf == "ha":
            head = along_haft(ms, mk, head, fight)
        if head and ((model, suf) in WEAPON_FLIP or (folder, suf) in WEAPON_FLIP):
            head = head + ("flip",)
        if head:
            return (mk.parent, holder, hand.index, J, head)
    ax = map_weapon_axis(mbody, ms, mk.parent, suf in ("sp", "ja")) if mbody else [0.0, 0.0, 1.0]
    if (model, suf) in WEAPON_FLIP or (folder, suf) in WEAPON_FLIP:
        ax = [-x for x in ax]
    if fight:
        # _sw1_ is the tip, _sw2_ near the grip (the trail of the blow hangs on them): some lances'
        # mesh reads the wrong way round (falcon knights, wyvern lords)
        k2 = next((n.index for n in ms.nodes if n.name == "_%s2_" % suf), None)
        W = br.map_world(ms, fight.sample(fight.start_frame))
        if k2 is not None:
            R = br.rot(W[mk.parent])
            t = [sum(R[k][c] * ax[c] for c in range(3)) for k in range(3)]
            if sum(x * (p - q) for x, p, q in zip(t, br.pos(W[mk.index]), br.pos(W[k2]))) < 0:
                ax = [-x for x in ax]
    return (mk.parent, holder, hand.index, J, ax)


# battle models whose battle model has no shield, the map model has: the map model's shield
# goes on the battle model's left hand (Enzo, gallery review: the paladins Oscar, Kieran,
# Geoffrey, Titania, the halberdiers Nephenee and Devdan). battlemodels.cpp draws it.
# pal2 (female paladins, Astrid) without: round 8, Enzo "ohne Schild"
# round 9 (Enzo): Oscar, Makalov, Geoffrey, Kieran (pal1) without shield again
# the map model's own axe (haft and blade) on the right hand instead of the battle axe
# (battlemodels.cpp mapaxe.cmp): the warriors' and berserkers' map poleaxes are far longer than
# the iron axe (round 15, Enzo: Boyd, Sirkuko, Largo, Gasirama "Waffenposition wie im Original")
GRIP_FLIP = {"war1"} | set(x for x in os.environ.get("BM_GRIP_FLIP", "").split(",") if x)
MAP_AXE = set(x for x in os.environ.get("BM_MAP_AXE", "war1,brm1").split(",") if x)
SHIELD_FROM_MAP = {"pal3", "timt", "neph", "him1", "neps", "som1"}
# the shield's size against the map model's (Enzo, round 3: Nephenee's a bit smaller)
SHIELD_SCALE = {}   # Nephenee had 0.85, back to the full size (Enzo 2026-12-25)
# riders: the shield moved out from the horse, map units to the unit's left (round 3: it went
# through the caparison)
# round 5 (Enzo): the shield clipped the leg armour / caparison: Oscar, Makalov (pal1), Titania
# round 8: still on Oscar's leg (pal1) -> further out
SHIELD_OUT_MODEL = {"pal1": 1.0, "pal2": 0.5, "pal3": 0.5, "timt": 0.5}
SHIELD_OUT = float(os.environ.get("BM_SHIELD_OUT", "0"))   # round 4: 1.5 took it out of the hand
# a rider's shield in the colour of their battle armour (Enzo, round 4): the map shield's
# texture greyed and tinted, one pack per person (shield_<PID>.cmp, battlemodels.cpp)
SHIELD_TINT = {"PID_TIAMAT": (236, 232, 228), "PID_OSCAR": (73, 114, 63), "PID_KEVIN": (236, 232, 228),
               # round 8: Oscar's green measured against his armour in the render; Kieran and
               # Geoffrey white (Enzo)
               "PID_GEOFFRAY": (236, 232, 228), "PID_STELLA": (228, 224, 240),
               "PID_PRAGUE": (80, 80, 92), "PID_NEPENEE": (45, 80, 150)}
SHIELD_TINT_MODELS = {"pal1", "pal3", "timt", "neps"}
# a model's own shield (every army) tinted: the generic soldier's red armour (round 6, Enzo)
SHIELD_BASE_TINT = {"som1": (215, 40, 30)}   # neps: Nephenee as soldier (round 5)


def tint_tpl(raw, rgb, gain=1.25):
    """the TPL's first image, level 0, as RGBA8: grey (luminance) times rgb / 255"""
    import struct
    import tpl as tplmod
    t = tplmod.TPL(raw)
    im = t.images[0]
    w, h, px = im.decode()
    fast = _tint(bytes(px), w, h, rgb[0], rgb[1], rgb[2], gain) if _tint else None
    out = bytearray(len(px))
    for i in range(0, 0 if _tint else len(px), 4):
        r, g, b, a = px[i:i + 4]
        L = (0.299 * r + 0.587 * g + 0.114 * b) / 255.0 * gain
        out[i:i + 4] = bytes([min(255, int(L * rgb[0])), min(255, int(L * rgb[1])), min(255, int(L * rgb[2])), a])
    data = bytearray()
    for by in range(0, 0 if _tint else h, 4):
        for bx in range(0, w, 4):
            ar, gb = bytearray(), bytearray()
            for y in range(by, by + 4):
                for x in range(bx, bx + 4):
                    if x < w and y < h:
                        o = 4 * (y * w + x)
                        r, g, b, a = out[o:o + 4]
                    else:
                        r = g = b = a = 0
                    ar += bytes([a, r])
                    gb += bytes([g, b])
            data += ar + gb
    hdr = struct.pack(">IIIII", 0x0020AF30, 1, 0x0C, 0x14, 0)
    img = struct.pack(">HHIIIIIIfBBBB", h, w, 6, 0x40, im.wrap_s, im.wrap_t, 1, 1, 0.0, 0, 0, 0, 0)
    head = hdr + img
    return head + b"\0" * (0x40 - len(head)) + (fast or bytes(data))


def map_grip_frame(ms, mbody, haft, Wm, Pm, flip=False):
    """(R, origin) in map world of the map axe's grip: origin = the hand mesh's centre projected
    onto the haft's long axis, z = that axis towards the blade (the haft's child part), y = from
    the axis to the blade's centre (the edge side), x = y x z"""
    import numpy as np
    gm = gmodel.GModel(mbody)

    def pts(nodes):
        out = []
        for me in gm.meshes:
            for _, vs in me.primitives:
                for v in vs:
                    node = me.palette[v["pnmtx"] // 3] if me.palette and "pnmtx" in v else me.node
                    if node in nodes and "pos" in v:
                        M = np.array(Wm[node], float)[:3, :4] @ np.vstack([np.array(ms.nodes[node].inv_bind, float)[:3, :4], [0, 0, 0, 1]])
                        out.append(M @ np.append(np.array(gm.positions[v["pos"]], float), 1.0))
        return np.array(out)
    kids = [n.index for n in ms.nodes if n.parent == haft]
    H, B = pts({haft}), pts(set(kids))
    hand = ms.nodes[haft].parent
    G = pts({hand})
    if len(H) < 4 or len(B) < 3:
        return None
    c = H.mean(axis=0)
    w, V = np.linalg.eigh(np.cov((H - c).T))
    z = V[:, -1]
    bc = B.mean(axis=0)
    if np.dot(bc - c, z) < 0:
        z = -z
    g = G.mean(axis=0) if len(G) else np.array(br.pos(Pm[hand]), float)
    o = c + z * np.dot(g - c, z)
    y = (bc - o) - z * np.dot(bc - o, z)
    if np.linalg.norm(y) < 1e-6:
        return None
    y = y / np.linalg.norm(y)
    if flip:   # turned 180 degrees about the haft (round 17, Enzo: warriors "Axt 180 Grad drehen")
        y = -y
    x = np.cross(y, z)
    return np.column_stack([x, y, z]), o


def shield_node(ms):
    return next((n for n in ms.nodes if n.name in ("Shield", "pCube2")), None)   # soldier: pCube2


def map_axe_node(ms):
    """the haft of the map model's axe (MAP_AXE)"""
    mk = next((n for n in ms.nodes if n.name == "_ax1_"), None)
    hp = ms.nodes[mk.parent].parent if mk is not None and mk.parent >= 0 else -1
    return ms.nodes[hp] if hp >= 0 else None


def part_wait(ms, mpk, anims, sh, waits=None):
    """(name, world matrices, map world) of the first wait motion that shows the map part sh (the
    soldier's wait_n hides his shield: scale 0), or None"""
    import numpy as np
    wait = sorted(n for n in anims if n.startswith("wait"))
    first = [x for x in (waits or ["wait_n.ga"]) if x in wait]
    for w in first + [x for x in wait if x not in first]:
        try:
            mraw = mpk.get(next(n for n in mpk.names() if n.lower() == w))
        except StopIteration:
            mraw = None
        ma = gmodel.GAnim(mraw) if mraw else None
        mpose = ma.sample(ma.start_frame) if ma else None
        Wm = ms.world_matrices(mpose)
        if abs(np.linalg.det(np.array(Wm[sh.index], float)[:3, :3])) > 1e-6:
            return w, Wm, br.map_world(ms, mpose)
    return None


def map_shield(ms, mpk, bscene, anims, mdir, model=None, mounted=False, part=None, hand="_l_hand_",
               waits=None, name="shield", texpre="tex_"):
    """shield.cmp (shield.g + shield.gs) for the port's shield actor: the map model's scene with
    its root made identity, every part but the shield scaled to nothing and the shield a child
    of the root at the place it has against the left hand in the map wait motion, relative to
    the battle model's _l_hand_ in the retargeted wait motion (battlemodels.cpp puts the actor
    on that hand, the rotation without scale, in map model units)"""
    import struct
    from lz10 import compress
    from pack_replace import build
    import numpy as np
    if part is not None:   # another map part (MAP_AXE: the haft with its blade)
        sh = ms.nodes[part]
    else:
        sh = shield_node(ms)
    lh = next((n.index for n in bscene.nodes if n.name == hand), None)
    wait = sorted(n for n in anims if n.startswith("wait"))
    if sh is None or lh is None or not wait or sh.parent < 0:
        return None
    found = part_wait(ms, mpk, anims, sh, waits)
    if not found:
        return None
    w, Wm, Pm = found
    ba = gmodel.GAnim(anims[w])
    Wb = bscene.world_matrices(ba.sample(ba.start_frame))
    m4 = lambda m: np.vstack([np.array(m, float)[:3, :4], [0.0, 0.0, 0.0, 1.0]])
    Hb = m4(Wb[lh])[:3, :3]
    Hb = Hb / np.linalg.norm(Hb, axis=0)
    # the port's frame on the hand is the hand matrix x J^-1 (J: the joint orients from the hand
    # up to the root, as weapon_aim): the warriors' RightShoulder turns 180 degrees, so their
    # map axe came out upside down (round 15)
    J = np.eye(3)
    i = lh
    while i >= 0:
        n = bscene.nodes[i]
        if n.flags & 0x40:
            J = J @ np.array(br.rot(gmodel.mat_euler(*n.values[9:12], n.rot_order)), float)
        i = n.parent
    Hb = Hb @ J.T
    S0 = m4(Wm[sh.index])
    hand = np.array(br.pos(Pm[sh.parent]), float)
    rel = np.eye(4)
    rel[:3, :3] = Hb.T @ S0[:3, :3]
    k = SHIELD_SCALE.get(model, 1.0) if name == "shield" else 1.0
    rel[:3, :3] *= k
    # scaled about the hand (the vertices are in model space: k * (S0 v - hand))
    off = k * (S0[:3, 3] - hand)
    so = SHIELD_OUT_MODEL.get(model, SHIELD_OUT) if name == "shield" else 0
    if mounted and so:
        off = off + np.array([so, 0.0, 0.0])   # +x: the unit's left (model space)
    rel[:3, 3] = Hb.T @ off
    # the node: T * R * S, rotate order xyz
    sc = np.linalg.norm(rel[:3, :3], axis=0)
    R = rel[:3, :3] / sc
    e = br.euler_xyz([list(r) for r in R])
    raw = bytearray(ms.raw)
    base = 0x10

    def node_off(i):
        return base + i * gmodel.GNode.SIZE
    links = {n.index: [n.parent, n.next, n.child] for n in ms.nodes}
    # take the shield out of its parent's children, make it the root's first child
    p = sh.parent
    if links[p][2] == sh.index:
        links[p][2] = links[sh.index][1]
    else:
        c = links[p][2]
        while links[c][1] != sh.index:
            c = links[c][1]
        links[c][1] = links[sh.index][1]
    root = next(n.index for n in ms.nodes if n.parent < 0)
    links[sh.index] = [root, links[root][2], links[sh.index][2]]
    links[root][2] = sh.index
    for i, (a, b, c) in links.items():
        struct.pack_into(">iii", raw, node_off(i), a, b, c)
    # root: identity
    fr = struct.unpack_from(">I", raw, node_off(root) + 0xC)[0] & ~0xFF8
    struct.pack_into(">I", raw, node_off(root) + 0xC, fr)
    # everything else under the root and every other top node: scale 0
    hide = [i for i in range(len(ms.nodes)) if (links[i][0] == root and i != sh.index) or (links[i][0] < 0 and i != root)]
    for i in hide:
        o = node_off(i)
        f = struct.unpack_from(">I", raw, o + 0xC)[0] | 0x8
        struct.pack_into(">I", raw, o + 0xC, f)
        struct.pack_into(">3f", raw, o + 0x40, 0.0, 0.0, 0.0)
    o = node_off(sh.index)
    f = (struct.unpack_from(">I", raw, o + 0xC)[0] & ~0xFF8) | 0x38
    struct.pack_into(">I", raw, o + 0xC, f)
    struct.pack_into(">9f", raw, o + 0x40, *[float(x) for x in sc], *[float(x) for x in e],
                     *[float(x) for x in rel[:3, 3]])
    pk = struct.unpack_from(">I", raw, o + 0xEC)[0]
    struct.pack_into(">I", raw, o + 0xEC, (pk & ~0xF) | 1)
    # an actor without a motion draws the rest matrices (node +0xBC), not the channels
    for i in hide:
        struct.pack_into(">12f", raw, node_off(i) + 0xBC, *([0.0] * 12))
    struct.pack_into(">12f", raw, node_off(sh.index) + 0xBC, *[float(v) for v in rel[:3, :4].reshape(-1)])
    struct.pack_into(">12f", raw, node_off(root) + 0xBC, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0)
    chk = gmodel.GScene(bytes(raw))
    got = np.array(chk.world_matrices()[sh.index], float)[:3, :4]
    if not np.allclose(got, rel[:3, :4], atol=2e-2):   # a little shear is dropped (pal2)
        print("    shield: node differs by %.3f" % float(np.abs(got - rel[:3, :4]).max()))
    # the map model's textures (in its pack and its folder): the port loads the unit's one
    # (record +0xC per army) from here, ymu/<map folder>/ is not mounted for a battle model
    tex = [(n, mpk.get(n)) for n in mpk.names() if re.match(r"tex_\d+\.tpl$", n)]
    have = {n for n, _ in tex}
    for n in sorted(os.listdir(mdir)):
        if re.match(r"tex_\d+\.tpl$", n) and n not in have:
            tex.append((n, open(os.path.join(mdir, n), "rb").read()))
    if name != "shield":   # own texture names: a texture is found by name among the loaded packs
        res = {name + ".cmp": compress(build([(name + ".g", bytes(raw)), (name + ".gs", mpk.get("body.gs"))]
                                             + [(texpre + n[4:], d) for n, d in tex]))}
        grip = map_grip_frame(ms, mpk.get("body.gs"), sh.index, Wm, Pm, flip=model in GRIP_FLIP)
        if grip is not None:
            # mapaxe.x: the equipped (battle) weapon's frame on the hand, as the map model holds
            # its axe: origin at the grip on the haft, +z along the haft to the blade, +y to the
            # blade's edge side; rows of a 3x4 matrix in the port's hand frame, map units
            # (battlemodels.cpp: round 16, Enzo "nur die Position der Axt, das Modell der
            # ausgerüsteten Axt")
            Fr, Ft = grip
            D = np.zeros((3, 4))
            D[:, :3] = Hb.T @ Fr
            D[:, 3] = Hb.T @ (Ft - hand)
            res[name + ".x"] = (" ".join("%.6f" % v for v in D.reshape(-1)) + "\n").encode()
        return res
    files = [("shield.g", bytes(raw)), ("shield.gs", mpk.get("body.gs"))]
    if model in SHIELD_BASE_TINT:
        tex = [(n, tint_tpl(d, SHIELD_BASE_TINT[model])) for n, d in tex]
    packs = {"shield.cmp": compress(build(files + tex))}
    if model in SHIELD_TINT_MODELS:
        for pid, rgb in SHIELD_TINT.items():
            # the port opens <pack name>.g / .gs inside the pack
            # short names: the port's file lookup inside a pack failed for paths over 40
            # characters (ymu/bm_pal1/knight2/shield_pid_geoffray.g hung the game, round 5)
            short = pid[4:8].lower()
            named = [("sh_%s%s" % (short, n[6:]), d) for n, d in files]
            # own texture names too: the port finds a texture by name among the loaded packs,
            # so tex_<k>.tpl gave Kieran the shield of a rider loaded before him (round 5)
            packs["shield_%s.cmp" % pid] = compress(build(
                named + [("t_%s_%s" % (short, n[4:]), tint_tpl(d, rgb)) for n, d in tex]))
    return packs


def thrown(ms, anim, name):
    """the frame ranges (at most two) in which the map model's hand axe / javelin is out of the
    hand: the map motions scale its part to 0 there"""
    suf = os.path.splitext(name)[0].split("_")[-1]
    mk = next((n for n in ms.nodes if n.name == "_%s1_" % suf), None) if suf in ("ha", "ja") else None
    if mk is None or mk.parent < 0:
        return []
    out = []
    for f in range(anim.start_frame, anim.end_frame + 1):
        R = br.rot(br.map_world(ms, anim.sample(f))[mk.parent])
        if sum(abs(x) for row in R for x in row) < 0.05:
            if out and out[-1][1] == f - 1:
                out[-1][1] = f
            else:
                out.append([f, f])
    return out[:2]


def flight(ms, anim, name, away, scale):
    """[(frame, x, y, z)]: the middle of a thrown weapon's blade in the frames before it vanishes
    (thrown), when it has left the hand: the map model's axe / javelin flies there. In the battle
    model's units (scale = the hip scale)"""
    suf = os.path.splitext(name)[0].split("_")[-1]
    ends = [next((n for n in ms.nodes if n.name == "_%s%d_" % (suf, k)), None) for k in (1, 2)]
    if not away or None in ends:
        return []
    # blade < haft < hand: the topmost part that vanishes, its parent is the hand
    part = ends[0].parent
    W = br.map_world(ms, anim.sample((away[0][0] + away[0][1]) // 2))
    while ms.nodes[part].parent >= 0 and sum(abs(x) for r in br.rot(W[ms.nodes[part].parent]) for x in r) < 0.05:
        part = ms.nodes[part].parent
    hand = ms.nodes[part].parent
    if hand < 0:
        return []

    def grip(f):   # where the hand has the weapon, and the middle of the blade
        W = br.map_world(ms, anim.sample(f))
        R, d = br.rot(W[hand]), [a - b for a, b in zip(br.pos(W[part]), br.pos(W[hand]))]
        g = [sum(R[k][j] * d[k] for k in range(3)) / (sum(R[k][j] ** 2 for k in range(3)) or 1.0) for j in range(3)]
        return g, [(a + b) / 2 for a, b in zip(*(br.pos(W[n.index]) for n in ends))]

    held, out = grip(anim.start_frame)[0], []
    for a, _ in away:
        for f in range(a - 1, max(anim.start_frame, a - 6), -1):
            g, mid = grip(f)
            if sum((x - y) ** 2 for x, y in zip(g, held)) < 1.5 ** 2:
                break
            out.append((f, *(x * scale for x in mid)))
    return sorted(out)


def with_events(src, ga, away=(), fly=()):
    """ga with the event block (hits, sounds) of the map motion src. Only that one: the other
    slots name nodes and materials of the map model. away: thrown()'s ranges, four s16 in the
    16 bytes before the slots; fly: flight()'s frames before them, each four s16 (frame, place
    in 1/256). Byte 10 = 1 + the number of these (battlemodels.cpp readPose)"""
    slots, = struct.unpack_from(">I", src, 0)
    block = struct.unpack_from(">I", src, slots)[0] if slots and not src[8] else 0
    if not block:
        return ga
    count, = struct.unpack_from(">H", src, block)
    end = 8 + 2 * count
    for off in struct.unpack_from(">%dH" % count, src, block + 8):
        end = max(end, off + 4 + 2 * struct.unpack_from(">H", src, block + off + 2)[0])
    out = bytearray(ga) + b"\0" * (-len(ga) % 32)
    if away:
        r = [x for a in away for x in a] + [-1, -1]
        t = b"".join(struct.pack(">4h", f, *(max(-32768, min(32767, round(x * 256))) for x in d)) for f, *d in fly)
        t += struct.pack(">4h8x", *r[:4])
        out += b"\0" * (-len(t) % 32) + t
        out[10] = 1 + len(fly)
    at = len(out)
    struct.pack_into(">I", out, 0, at)
    out += struct.pack(">I", at + 0x28) + bytes(0x24) + src[block:block + end]
    return bytes(out + b"\0" * (-len(out) % 32))


def retarget_folder(files, folder, bscene, base, min_joints=12, laguz=None, body=None, model=None, want=None, fight=False, travel=None):
    """{motion file name: .ga bytes} of the map folder's stand / walk motions (fight: the fighting
    ones) for this battle
    skeleton, or ({}, reason). laguz: "beast" / "bird" / "dragon" for a transformed laguz battle
    model (only a map skeleton of that form is used). want(name): only these motions (None = all).
    retarget_folder.hscale: the hip scale, 0 = this folder does not fit the model"""
    retarget_folder.hscale = 0.0
    try:
        mpk = open_pack(os.path.join(files, "ymu", folder, "pack.cmp"))
        ms = gmodel.GScene(mpk.get("skeleton.g"))
    except Exception as e:  # noqa: BLE001
        return {}, "no map skeleton (%s)" % e
    try:
        mbody = mpk.get("body.gs")
    except Exception:  # noqa: BLE001
        mbody = None
    hands = any(n.name == "_r_hand_" for n in bscene.nodes) and not any(n.name == "Wing_L_J1" for n in ms.nodes)
    kind = None if hands else beast_kind(ms, bscene)
    if laguz and kind != laguz and not (laguz == "beast" and kind == "cat"):
        return {}, "map skeleton is no %s form" % laguz
    if kind:
        rt = BeastRetarget(ms, bscene, base, beast_joints(kind, ms, bscene), (BEAST_ROOT[kind], "Hips"))
        min_joints = 8
    elif not any(n.name == "_r_hand_" for n in bscene.nodes):
        return {}, "no laguz form matches"
    elif mount_prefix(bscene):
        lay = mount_layout(ms)
        if lay is None:
            return {}, "mounted: rider / mount not found"
        rt = MountRetarget(ms, bscene, base, lay)
        if rt.seat and model in SEAT_SCALE:   # the rider's seat nearer the mount's anchor
            k = SEAT_SCALE[model]
            rt.seat = rt.seat[:3] + ([x * k for x in rt.seat[3]],)
        rt.model = model
        kind = "mounted"
    else:
        bow = any("_bw" in n for n in map_motions(files, folder))
        hold = None if fight else HOLD_IDLE.get((folder, model or bscene.nodes[0].name.split("_")[0]))
        rt = PorRetarget(ms, bscene, base, bow=bow, hold=hold, model=model)
        arms, src = ARM_IDLE.get(None if fight else model, (None, None))
        mirror = src == "mirror"
        src = battle_motion(files, model, src) if src and not mirror else base
        if arms and src is not None:
            idle = src.sample(src.start_frame)
            if mirror:
                rt.hang = [(sd, "Right" if sd == "Left" else "Left") for sd in arms]
                rt.hang_ix = ix0 = {n.name: n.index for n in bscene.nodes}
                rt.hang_nodes = [ix0.get(sd + j, ix0.get(sd + "f" + j)) for sd in arms for j in ("Arm", "ForeArm")]
                rt.hang_held = {j: idle.get(j, {"flags": 0, "values": {}}) for j in rt.hang_nodes}
            names = {s + j for s in arms for j in ("Shoulder", "Arm", "ForeArm", "Hand", "hand", "fShoulder", "fArm", "fForeArm", "fHand")}
            drop = {n.index for n in bscene.nodes if n.name in names}
            rt.pairs = [p for p in rt.pairs if p[1] not in drop]
            for i in drop:
                if i in idle:
                    rt.held[i] = idle[i]
            min_joints -= len(drop)
        if hold:
            min_joints -= 2 if hold.get("lhand") else 1   # head (and left hand) held from the battle idle
    if len(rt.pairs) < min_joints:
        return {}, "%d joints mapped" % len(rt.pairs)
    rt.fight = fight
    motions = {n: raw for n, raw in map_motions(files, folder).items() if n.split("_")[0] in (FIGHT if fight else RETARGET)}
    if not motions:
        return {}, "no map motions"
    keep = set(motions) if want is None else {n for n in motions if want(n)}
    # the map model's shield / axe is placed by a wait motion, written or not
    grips = []
    if not fight and (not kind or kind == "mounted"):
        if model in SHIELD_FROM_MAP:
            grips.append((shield_node(ms), None))
        if model in MAP_AXE and not kind:
            grips.append((map_axe_node(ms), ["wait_ax.ga"]))
    grips = {(part_wait(ms, mpk, motions, sh, waits) or [None])[0] for sh, waits in grips if sh} - {None}
    if not keep and not grips:
        retarget_folder.hscale = rt.hscale
        return {}, "%d joints, hip scale %.2f, no motion needed" % (len(rt.pairs), rt.hscale)
    out = {}
    if fight and travel and rt.hscale > 0:
        # a flyer moves as far as the map model does (the hip heights say nothing about that)
        first = next((motions[n] for n in sorted(motions) if n.startswith("ready")), None) or next(iter(motions.values()))
        a = gmodel.GAnim(first)
        W = br.map_world(ms, a.sample(a.start_frame))
        rt.travel = (travel, {mi: [p - q for p, q in zip(br.pos(W[mi]), br.pos(rt.mrest[mi]))] for mi, _, _ in rt.roots})
    if model in CAPE_FROM:
        borrow_cape(rt, bscene, files, CAPE_FROM[model])
    if model in CAPE_TURN and not fight:   # standing (the only map motion of the Ranger with this cape)
        turn_cape(rt, bscene, CAPE_TURN[model])
    if model in STRIDE and kind is None:
        idle = base.sample(base.start_frame)
        ref = {}
        for n in bscene.nodes:
            if LEG_NAME.match(n.name) and n.index in idle:
                v = idle[n.index]["values"]
                ref[n.index] = [v.get(3 + k, n.values[3 + k]) for k in range(3)]
        rt.stride = (STRIDE[model], ref)
    if model in HIND_STRIDE:
        idle = base.sample(base.start_frame)
        ref = {}
        for n in bscene.nodes:
            if re.match(HIND_STRIDE[model][1], n.name) and n.index in idle:
                v = idle[n.index]["values"]
                ref[n.index] = [v.get(3 + k, n.values[3 + k]) for k in range(3)]
        rt.hstride = (HIND_STRIDE[model][0], ref)
    if model in CAPE_CALM:
        calm_cape(rt, bscene, CAPE_CALM[model])
    if model in CAPE_HANG:
        kids = {}
        for n in bscene.nodes:
            kids.setdefault(n.parent, []).append(n.index)
        rt.cape_hang = [(n.index, kids[n.index][0], k) for n in bscene.nodes
                        for k in [next((k for pat, k in CAPE_HANG[model] if re.search(pat, n.name)), None)]
                        if k is not None and kids.get(n.index) and n.index not in {b for _, b, _ in rt.pairs}]
    rt.cloth = cloth_units(rt, bscene, base, body) if keep and kind in (None, "mounted") else []
    rt.braid = []
    if any("drape" in u for u in rt.cloth):
        head = next((n.index for n in bscene.nodes if n.name == "Head"), None)
        seat = rt.seat
        idle = base.sample(base.start_frame)
        Wi = bscene.world_matrices(idle)
        Pi = [br.pos(m) for m in Wi]
        hips = next(n.index for n in bscene.nodes if n.name == "Hips")
        fwd = [Pi[hips][0] - Pi[seat[1]][0], 0.0, Pi[hips][2] - Pi[seat[1]][2]]
        Ma = br.tr(br.rot(Wi[seat[1]]))
        back = [-sum(Ma[r][k] * fwd[k] for k in range(3)) for r in range(3)]
        for n in bscene.nodes:
            if n.parent == head and re.search(r"bandana|braid|pony|hair", n.name, re.I):
                rt.braid.append({"root": n.index, "chain": sorted(_subtree(bscene, n.index)),
                                 "mount": seat[1], "back": back, "held": rt.held.get(n.index, {"flags": 0, "values": {}})})
    cl = {u["node"] for u in rt.cloth} | {j for u in rt.cloth for j, _, _ in u.get("chain", ())} | \
        {b["root"] for b in rt.braid} | set(getattr(rt, "hang_nodes", ()))
    held = {i: t for i, t in rt.held.items() if i not in cl}
    if getattr(rt, "level", None):
        held.pop(rt.level[0], None)   # PorRetarget._level_head writes the neck
    drapes = [u for u in rt.cloth if "drape" in u]
    if not (keep and drapes):   # (the caparison's surface below is taken from every motion)
        motions = {n: raw for n, raw in motions.items() if n in keep or n in grips}
    for rnd in range(2 if drapes and keep else 1):
        if rnd:
            # second round: the mount's skin of every retargeted motion (the caparison swings
            # in the walk) joins the battle idle's, the skirt flaps are laid again
            surf = drapes[0]["drape"][4]
            for data in out.values():
                a = gmodel.GAnim(data)
                n = a.end_frame - a.start_frame
                for k in range(0, n + 1, max(1, n // 8)):
                    surf.add(a.sample(a.start_frame + k))
            for u in drapes:
                redrape(u, {j: h for j, _, h in u["chain"]}, {"flags": 0, "values": {}})
        for name, raw in motions.items():
            anim = gmodel.GAnim(raw)
            rt.javelin_clip = False
            rt.walk = name.startswith("move")
            suf = os.path.splitext(name)[0].split("_")[-1]
            rt.aim_roll = float(os.environ.get("BM_ROLL_%s_%s" % (model, suf), WEAPON_ROLL.get((model, suf), 0.0)))
            rt.aim = weapon_aim(ms, bscene, name, mbody, model, folder, anim if fight else None) if not kind or kind == "mounted" else None
            # a hand held from the battle idle (not mapped) is turned by the aim now
            rt.held = {i: t for i, t in held.items() if not rt.aim or i != rt.aim[1]}
            rt.aim_held = held.get(rt.aim[1]) if rt.aim else None
            rt.beat = None
            if name.split("_")[0].rstrip("2") in WING_BEAT.get(model, ()) or \
                    fight and "wait" in WING_BEAT.get(model, ()) and not name.startswith("dead"):
                rt.beat = lambda tr, _, a=anim: wing_beat(rt, bscene, base, a, tr)
            elif not fight and CAPE_SWAY.get(model, ("",))[0] == name:
                anim = Repeated(anim, CAPE_SWAY[model][1])
                rt.beat = lambda tr, per, a=anim: cape_sway(rt, bscene, files, CAPE_FROM[model], a)
            elif model in HAND_PROP:
                rt.beat = lambda tr, per: hand_prop(rt, bscene, base, model, tr, per)
            # fighting: every second frame is enough, and half the work (they are long)
            step = 2 if fight and not laguz else 1
            if step == 2 and drapes and keep and not rnd:   # only the frames the surface is taken from
                step = max(1, (anim.end_frame - anim.start_frame) // 8)
            data = br.retarget_anim(rt, anim, name.startswith("move"), step)
            if fight and (rnd or not (drapes and keep)):
                away = thrown(ms, anim, name)
                data = with_events(raw, data, away, flight(ms, anim, name, away, rt.hscale))
                data = data[:9] + b"\xb2" + data[10:]   # marked for the port (readPose)
            gmodel.GAnim(data)
            out[name] = data
    if not fight and model in SHIELD_FROM_MAP and (not kind or kind == "mounted"):
        sh = map_shield(ms, mpk, bscene, out, os.path.join(files, "ymu", folder), model, kind == "mounted")
        if sh:
            out.update(sh)
    if not fight and model in MAP_AXE and not kind:
        haft = map_axe_node(ms)
        ax = map_shield(ms, mpk, bscene, out, os.path.join(files, "ymu", folder), model, part=haft.index,
                        hand="_r_hand_", waits=["wait_ax.ga"], name="mapaxe", texpre="axt_") if haft else None
        if ax:
            out.update(ax)
    retarget_folder.hscale = rt.hscale
    out = {n: d for n, d in out.items() if n not in motions or n in keep}
    return out, "%d joints, hip scale %.2f%s" % (len(rt.pairs), rt.hscale, ", " + kind if kind else "")


# ---------------------------------------------------------------- riders (horse, pegasus, wyvern)
# Map skeletons of mounted classes (knight*, pegasu*, dragon*) are rigid parts with Maya default
# names that differ between variants, so rider and mount are found from the structure: the
# weapon marker's arm leads to the rider's torso (the first ancestor with a mirrored arm), its
# parent is the rider's hips; everything else is the mount, whose limbs are classified by
# their rest positions (map: +z = front, +x = left). Battle mounts: Horse_* (horses) or
# prefix_* (pegasi, wyverns) next to the rider's own Hips.
def _subtree(scene, i):
    out, todo = set(), [i]
    while todo:
        k = todo.pop()
        out.add(k)
        todo += [n.index for n in scene.nodes if n.parent == k]
    return out


def _inv34(m):
    """inverse of a 3x4 affine matrix (rows)"""
    a = [[m[r][c] for c in range(3)] for r in range(3)]
    det = (a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0])
           + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]))
    inv = [[(a[(c + 1) % 3][(r + 1) % 3] * a[(c + 2) % 3][(r + 2) % 3]
             - a[(c + 1) % 3][(r + 2) % 3] * a[(c + 2) % 3][(r + 1) % 3]) / det for c in range(3)] for r in range(3)]
    t = [-sum(inv[r][k] * m[k][3] for k in range(3)) for r in range(3)]
    return [inv[r] + [t[r]] for r in range(3)]


def arm_locals(bs, base):
    """the rider's right arm (RightShoulder and below) in the battle idle's first frame, each
    joint relative to its parent: units.txt A lines, so the map can give a wyvern / pegasus
    rider the battle scene's lance-holding arm (map.battle_models_wyvern_arm)"""
    top = next((n.index for n in bs.nodes if n.name == "RightShoulder"), None)
    if top is None or base is None:
        return []
    W = bs.world_matrices(base.sample(0))
    out = []
    for i in sorted(_subtree(bs, top)):
        p = bs.nodes[i].parent
        if p < 0:
            continue
        L = gmodel.mat_mul(_inv34(W[p]), W[i])
        out.append((bs.nodes[i].name, bs.nodes[p].name, [L[r][c] for r in range(3) for c in range(4)]))
    return out


def mount_layout(ms):
    """{rider_hips, torso, head, arm_l, arm_r (3-node chains), root, legs: [(side, front, chain)],
    neck, tail, wings: [(side, chain)], spine} of a mounted map skeleton, or None"""
    W = br.map_world(ms)
    P = [br.pos(m) for m in W]
    kids = {}
    for n in ms.nodes:
        kids.setdefault(n.parent, []).append(n.index)
    real = lambda i: not ms.nodes[i].name.startswith("_") and not ms.nodes[i].name.startswith("pPlane")

    def chain(i, k=3):
        c = [i]
        while len(c) < k:
            ch = [j for j in kids.get(c[-1], []) if real(j)]
            if not ch:
                break
            c.append(max(ch, key=lambda j: len(_subtree(ms, j))))
        return c
    mk = next((n.index for n in ms.nodes if WEAPON.match(n.name)), None)
    if mk is None:
        return None
    path = []
    i = ms.nodes[mk].parent
    while i is not None and i >= 0:
        path.append(i)
        i = ms.nodes[i].parent
    torso = arm_r = arm_l = None
    for a, b in zip(path, path[1:]):
        hx = P[a][0]
        other = [j for j in kids.get(b, []) if j != a and real(j) and abs(P[j][0]) > 1.0 and P[j][0] * hx < 0
                 and len(chain(j)) == 3]
        if abs(hx) > 1.0 and other:
            torso, arm_r, arm_l = b, chain(a), chain(other[0])
            break
    if torso is None or ms.nodes[torso].parent < 0:
        return None
    if P[arm_r[0]][0] > 0:      # the weapon arm on the left (x > 0): swap
        arm_r, arm_l = arm_l, arm_r
    hips = ms.nodes[torso].parent
    head = next((j for j in kids.get(torso, []) if real(j) and abs(P[j][0]) < 0.5 and P[j][1] > P[torso][1]), None)
    rider = _subtree(ms, hips)
    mount = [n.index for n in ms.nodes if n.index not in rider and real(n.index)]
    ms_set = set(mount)
    # limb chains start below a branching mount node
    chains = []
    for i in mount:
        par = ms.nodes[i].parent
        if par < 0 or par not in ms_set:
            continue
        sib = [j for j in kids.get(par, []) if j in ms_set]
        if len(sib) < 2 and ms.nodes[par].parent >= 0:
            continue
        c = [i]
        while True:
            ch = [j for j in kids.get(c[-1], []) if j in ms_set]
            if len(ch) != 1:
                if ch and len(c) < 2:
                    c.append(max(ch, key=lambda j: len(_subtree(ms, j))))
                    continue
                break
            c.append(ch[0])
        if len(c) >= 2:
            chains.append(c)
    legs, wings, necks, tails = [], [], [], []
    for c in chains:
        f, l = P[c[0]], P[c[-1]]
        if max(abs(P[j][0]) for j in c) > 7.0:
            wings.append(("l" if f[0] > 0 else "r", c))
        elif abs(f[0]) > 0.5 and l[1] < f[1] - 2.5:
            legs.append(c)
        elif all(abs(P[j][0]) < 0.6 for j in c) and l[2] < f[2] - 1.5:
            tails.append(c)
        elif all(abs(P[j][0]) < 0.6 for j in c) and l[2] > f[2] + 1.0:
            necks.append(c)
    if len(legs) < 4:
        return None
    # mount root: lowest common ancestor of the legs
    def anc(i):
        a = []
        while i >= 0:
            a.append(i)
            i = ms.nodes[i].parent
        return a
    common = set(anc(legs[0][0]))
    for c in legs[1:]:
        common &= set(anc(c[0]))
    root = max(common, key=lambda i: len(anc(i)))
    rz = P[root][2]
    # one chain per leg; several (rigid parts and skinned joints, knight2): skinned first
    skinned = lambda c: sum(1 for j in c if ms.nodes[j].file_flags & 2)
    best = {}
    for c in legs:
        k = ("l" if P[c[0]][0] > 0 else "r", P[c[0]][2] > rz)
        if k not in best or (skinned(c), len(c)) > (skinned(best[k]), len(best[k])):
            best[k] = c
    out_legs = [(k[0], k[1], c) for k, c in sorted(best.items())]
    fronts = [c for _, fr, c in out_legs if fr]
    spine = ms.nodes[fronts[0][0]].parent if fronts and ms.nodes[fronts[0][0]].parent != root else None
    necks = [[j for j in c if j != spine] for c in necks]
    necks = [c for c in necks if len(c) >= 2]
    return dict(rider_hips=hips, torso=torso, head=head, arm_l=arm_l, arm_r=arm_r, root=root,
                legs=out_legs, neck=max(necks, key=len) if necks else None,
                tail=max(tails, key=len) if tails else None, wings=wings, spine=spine)


def mount_prefix(bscene):
    """(prefix, suffix) of the battle mount's joint names: Horse_Hips, prefix_Hips (pegasi,
    wyverns), Hips2 (Titania's horse)"""
    names = {n.name for n in bscene.nodes}
    for p, x in (("Horse_", ""), ("prefix_", ""), ("", "2")):
        if p + "Hips" + x in names:
            return p, x
    return None


def mount_joints(ms, bscene, lay):
    bn = {n.name for n in bscene.nodes}
    pre, suf = mount_prefix(bscene)
    nm = lambda i: ms.nodes[i].name

    def pick(*alts):
        return next((a for a in alts if a in bn), None)

    def M(*bases):
        return pick(*[pre + b + suf for b in bases])
    js = []

    def limb(mchain, bnames):
        pairs = [(m, b) for m, b in zip(mchain, bnames) if b]
        for k, (m, b) in enumerate(pairs):
            if k + 1 < len(pairs):
                js.append((nm(m), b, nm(pairs[k + 1][0]), pairs[k + 1][1]))
            elif k:
                js.append((nm(m), b, "@" + nm(pairs[k - 1][0]), None))
            else:
                js.append((nm(m), b, None, None))
    # mount
    js.append((nm(lay["root"]), M("Hips"), None, None))
    if lay["spine"] is not None:
        js.append((nm(lay["spine"]), M("Spine1", "Spine"), None, None))
    for side, front, c in lay["legs"]:
        S = "Left" if side == "l" else "Right"
        s = side
        if front:
            limb(c, [M(S + "Arm"), M(S + "ForeArm"), M("_%s_hand" % s, "%s_hand" % s, "_%s_hand_" % s)])
        else:
            # the map's hind leg is thigh -> hock -> hoof; the battle horse's has the stifle
            # between (UpLeg -> Leg -> Foot = hock -> ToeBase = fetlock): mapping the map hock
            # onto the stifle bent the hind legs the wrong way (#13, Enzo). The stifle keeps the
            # battle idle's bend
            hind = [M(S + "UpLeg"), M(S + "Foot"), M(S + "ToeBase")]
            limb(c, hind if all(hind) else [M(S + "UpLeg"), M(S + "Leg"), M(S + "Foot")])
    # the pegasus' wings keep the battle idle's spread (round 5, Enzo: "Flügel fixen": mapped
    # from the map wing chain they folded up crumpled over the rider)
    if os.environ.get("BM_MAP_WINGS") == "1" or M("l_wing_bone_tip"):   # wyverns: mapped
        for side, c in lay["wings"]:
            limb(c, [M("%s_wing_bone_0%d" % (side, k)) for k in (1, 2, 3)])
    if lay["tail"]:
        limb(lay["tail"], [M("Tail%d" % k) for k in (1, 2, 3)])
    if lay["neck"]:
        c = lay["neck"]
        names = [M("Neck"), M("Neck1"), M("Neck2")][:max(len(c) - 1, 1)]
        limb(c, (names + [M("Head")])[-len(c):] if len(c) > 1 else [M("Head")])
    # rider
    js.append((nm(lay["rider_hips"]), "Hips", None, None))
    if lay["head"] is not None:
        js.append((nm(lay["torso"]), pick("Spine1", "Spine"), nm(lay["head"]), pick("Head", "Neck")))
        js.append((nm(lay["head"]), pick("Head", "Neck"), "@" + nm(lay["torso"]), None))
    else:
        js.append((nm(lay["torso"]), pick("Spine1", "Spine"), None, None))
    for side, key in (("Left", "arm_l"), ("Right", "arm_r")):
        limb(lay[key], [side + "Arm", side + "ForeArm", pick(side + "Hand", ("lhand" if side == "Left" else "rhand"))])
    return [j for j in js if j[1]], (pre, suf)


# the rider's offset from the mount's anchor scaled (round 9, Enzo: Ashnard's second form sat
# above his dragon, "Sitzposition wie den anderen")
SEAT_SCALE = {"asn2": float(os.environ.get("BM_SEAT_ASN2", "0.3"))}


class MountRetarget(_JointOrient, br.Retarget):
    """rider + mount: rotations by the joint pairs, translations of both hips follow the map
    (mount root, rider hips) from the battle idle's riding pose"""

    def __init__(self, ms, bscene, base, lay):
        joints, (pre, suf) = mount_joints(ms, bscene, lay)
        mh = pre + "Hips" + suf
        super().__init__(ms, bscene, base, joints, (ms.nodes[lay["root"]].name, mh))
        b0 = base.sample(base.start_frame) if base is not None else {}
        bi = {n.name: n.index for n in bscene.nodes}

        def base_t(i):
            v = list(bscene.nodes[i].values[6:9])
            for ch, x in b0.get(i, {}).get("values", {}).items():
                if 6 <= ch <= 8:
                    v[ch - 6] = x
            return v
        self.roots = [(lay["root"], bi[mh], base_t(bi[mh])),
                      (lay["rider_hips"], bi["Hips"], base_t(bi["Hips"]))]
        # the rider's seat: in the battle idle the rider's hips sit at a fixed place on the
        # mount. That offset is kept from the mount's hips or spine (whichever is nearer) and
        # turned with that joint's map part (its turn from the map rest pose); the mount follows the map, so the
        # rider would otherwise float off it (ch15 Jill under her wyvern, Enzo)
        self.seat = None
        if base is not None:
            bw = br.map_world(bscene, base.sample(base.start_frame))
            rh = bi["Hips"]
            body = {lay["root"], lay["spine"]}   # not a leg or wing: they swing
            cand = [(m_, b_) for m_, b_, _ in self.pairs if m_ in body and b_ in _subtree(bscene, bi[mh])]
            if cand:
                dist = lambda mb: sum((x - y) ** 2 for x, y in zip(br.pos(bw[mb[1]]), br.pos(bw[rh])))
                m_, b_ = min(cand, key=dist)
                self.seat = (m_, b_, rh, [x - y for x, y in zip(br.pos(bw[rh]), br.pos(bw[b_]))])

    def frame(self, pose, ik=False):
        out, trans = super().frame(pose, ik)
        if self.seat:
            mi, anchor, rh, off = self.seat
            bp = {i: {"flags": 0x10, "values": {3: e[0], 4: e[1], 5: e[2]}} for i, e in out.items()}
            for i, t in trans.items():
                bp.setdefault(i, {"flags": 0, "values": {}})
                bp[i]["flags"] |= 0x20
                bp[i]["values"].update({6: t[0], 7: t[1], 8: t[2]})
            for i, t in self.held.items():
                bp.setdefault(i, t)
            w = br.map_world(self.b, bp)
            mw = br.map_world(self.m, pose)
            D = br.mul(br.rot(mw[mi]), br.tr(br.rot(self.mrest[mi])))
            want = [br.pos(w[anchor])[r] + sum(D[r][k] * off[k] for k in range(3)) for r in range(3)]
            par = self.b.nodes[rh].parent
            if par >= 0:   # the parent's matrix itself (map_world gives a rigid node's pivot)
                Wp = self.b.world(bp)[par]
                Rp, pp = br.rot(Wp), [Wp[k][3] for k in range(3)]
                d = [want[k] - pp[k] for k in range(3)]
                want = [sum(Rp[k][r] * d[k] for k in range(3)) for r in range(3)]
            trans[rh] = want
        return out, trans


BONES = [("body", "chest"), ("chest", "head"), ("chest", "shoulder_l"), ("shoulder_l", "arm_l"), ("arm_l", "hand_l"),
         ("chest", "shoulder_r"), ("shoulder_r", "arm_r"), ("arm_r", "hand_r"), ("body", "thigh_l"),
         ("thigh_l", "knee_l"), ("knee_l", "foot_l"), ("body", "thigh_r"), ("thigh_r", "knee_r"), ("knee_r", "foot_r")]


def sheet(path, figs):
    """stick figures of the mapped joints, front and side view: [(scene, pose, scale, {key: node})]"""
    from PIL import Image, ImageDraw
    cw, ch = 160, 260
    im = Image.new("RGB", (cw * len(figs) * 2, ch), "white")
    d = ImageDraw.Draw(im)
    for k, (scene, pose, s, keys) in enumerate(figs):
        w = br.map_world(scene, pose)
        for view in (0, 1):
            ox = (2 * k + view) * cw + cw / 2
            for a, b in BONES:
                if a in keys and b in keys:
                    pa, pb = br.pos(w[keys[a]]), br.pos(w[keys[b]])
                    ax = 2 if view else 0
                    col = (200, 40, 40) if a.endswith("_l") or b.endswith("_l") else (30, 60, 190)
                    d.line([(ox + pa[ax] * s, ch - 10 - pa[1] * s), (ox + pb[ax] * s, ch - 10 - pb[1] * s)], fill=col, width=2)
    im.save(path)


def main(argv):
    files, folder, model = argv[:3]
    shp = argv[argv.index("--sheet") + 1] if "--sheet" in argv else None
    mot = argv[argv.index("--motion") + 1].lower() if "--motion" in argv else None
    zdir = os.path.join(files, "zu", model)
    pk = Pack(open(os.path.join(zdir, sorted(p for p in os.listdir(zdir) if p.endswith(".pak"))[0]), "rb").read())
    bs = gmodel.GScene(pk.get(next(n for n in pk.names() if n.endswith(".g"))))
    ms = gmodel.GScene(open_pack(os.path.join(files, "ymu", folder, "pack.cmp")).get("skeleton.g"))
    names = por_names(ms)
    print({k: ms.nodes[v].name for k, v in names.items()})
    base = battle_base(files, model)
    out, why = retarget_folder(files, folder, bs, base)
    print(why, sorted(out))
    if shp:
        figs = []
        src = map_motions(files, folder)
        rt = PorRetarget(ms, bs, base)
        mk = {v: k for k, v in names.items()}
        bkeys = {mk[m_]: b_ for m_, b_, _ in rt.pairs if m_ in mk}
        for name in ([mot] if mot else sorted(out))[:4]:
            a, r = gmodel.GAnim(src[name]), gmodel.GAnim(out[name])
            for f in (a.start_frame, (a.start_frame + a.end_frame) // 2):
                figs.append((ms, a.sample(f), 12, names))
                figs.append((bs, r.sample(f), 20, bkeys))
        figs.append((bs, base.sample(base.start_frame), 20, bkeys))
        sheet(shp, figs)


if __name__ == "__main__":
    main(sys.argv[1:])
