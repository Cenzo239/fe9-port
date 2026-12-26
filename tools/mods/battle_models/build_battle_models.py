#!/usr/bin/env python3
"""Build the "battle-models" mod: every humanoid map unit drawn with its battle model.

The port (port/dol-extra/battlemodels.cpp) gives each map unit whose class / person has a
humanoid battle model a copy of its FE8Anim record whose folder is the virtual folder
ymu/bm_<model>/ (files that exist only in the mod, dvd_dol.cpp). This tool writes those
folders and the table the port decides with:

  <mods>/battle-models/mod.ini
  <mods>/battle-models/units.txt                 rules, textures, sizes, motions (see below)
  <mods>/battle-models/files/ymu/bm_<m>/pack.cmp skeleton.g + body.gs of zu/<m>/
  <mods>/battle-models/files/ymu/bm_<m>/tex_<k>.tpl  battle textures (army colours, persons)
  <mods>/battle-models/files/ymu/bm_<m>/<m>_<code>_<w>.ga  every battle motion of zu/<m>/*.pak

Sources (game data, read only): zdbx.cmp zdbx/jobList.dbx (class / person / AID -> battle
model, the battle scene's own table), zu/<m>_prm.dbx (army and person textures),
zu/<m>/<m>_<weapon>.pak (mesh, skeleton, motions), FE8Data.bin (class categories: transformed
laguz and dragons keep their map model).

units.txt lines (tab separated):
  R <key> <model>             key = JID, JID,PID or AID (AID without the weapon suffix)
  M <model> <scale> <tex army0> <army1> <army2> <army3>
  T <model> <PID_or_AID> <tex>
  G <model> <motion> ...      battle motions in the folder (file names without .ga)
  N <model> <motion> ...      the model's own battle runs that stay in place (loops the map can use)
  S <model> <node> ...        mounted: the rider's joints (the battle "Hips" and below), the
                              ones map.battle_models_rider_scale scales about the rider's hips
  C <model> <root> <node> ... mounted: a cape / skirt chain of the rider (root first); it moves
                              with the scaled rider but keeps its size, so it still lies on the
                              mount
  F <model> <map folder>      ymu/bm_<model>/<map folder>/ has that map folder's wait / move /
                              ready / event motions retargeted onto the battle skeleton
  B <PID or model> <weapons>  fights on the map with the battle scene's motions (digits = record
                              suffix, 1 sword .. 6 bow; * all, - none; the PID goes first)

usage: build_battle_models.py FILES_DIR MODS_DIR [--only m1,m2] [--all-motions]
--all-motions: the map motions of every model, also those the game does not ask for with PICK
(for map.battle_models_battle_motions = 0 and the comparison gallery)
Game data: keep the output out of the repository (e.g. build/mods/).
"""
import os
import sys
if os.environ.get("FE9_PYC"):   # build_all.py: compiled modules, for the worker processes too
    sys.pycache_prefix = os.environ["FE9_PYC"]
import multiprocessing
import shutil
import re
import struct
from concurrent.futures import ProcessPoolExecutor, as_completed
from concurrent.futures.process import BrokenProcessPool

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "formats"))
sys.path.insert(0, os.path.join(HERE, ".."))
# retarget_map.py (map poses and motions) sits next to this script: python -I (the apps' mod
# builder, build_all.py) leaves the script's folder off sys.path, so add it
sys.path.insert(0, HERE)
from lz10 import compress, load  # noqa: E402
from pack import Pack  # noqa: E402
from pack_replace import build  # noqa: E402
import fe8data  # noqa: E402

# map army (unit +0x190 -> +8) -> _prm.dbx key, as the battle scene picks it: fn_800CAE9C puts
# the army in scene+0x68, fn_80113030 looks up lbl_8028F6B8[army & 3] (after the PID / AID keys)
ARMY_KEYS = ["自軍", "敵軍", "中立", "味方"]
# paks written first lose name clashes (mg's <m>_poi_no is the casting stance: no.pak wins)
PAK_ORDER = ["ms", "ja", "ha", "kn", "mg", "br", "cr", "sw", "sp", "ax", "ar", "no"]
# motions per model (Enzo's choice for every unit, 2026-12-25): standing with a weapon in hand,
# standing without, walking; b = the battle motion, m = the map motion on the battle model. All
# others "bbb". (model, PID) for a person who differs from the rest of the model
PICK = {"reng": "mbb", "swm1": "mbb", "smm1": "mbb", ("smm1", "PID_SOANVALCKE"): "bbb", "helg": "mbb",
        "neph": "mbm", "him1": "mbm", ("him1", "PID_DALAHOWE"): "mmm",
        **{m: "mmm" for m in ("mist", "amr1", "amr2", "gen1", "gen2", "geb1", "som1", "pek1", "fak1", "fak2", "elin")}}
# who fights on the map with the battle scene's motions (Enzo's choice, 2026-12-26, after films of 46
# persons and 52 classes with both). A person's own line goes before the model's; who has none
# fights with the map's motions
FIGHT_PERSON = {"*": "IKE SOTHE LOFA SENERIO MIST KILROY CHINON GATRIE VOKE CHAP NEPENEE TOPUCK ELAICE NASIR ENA CALILL ULYSSES",
                "-": "TIAMAT OSCAR BOLE BOLE_MAP1 WAYU KEVIN ZIHARK JILL MARCIA STELLA MAKAROV DALAHOWE TANIS SOANVALCKE HAAR LARGO "
                     "GEOFFRAY ERINCIA_QUEEN GREIL LETHE MORDY MWARIM LAY JANAFF VULCI TIBARN NAESALA GIFFCA TAURONEO LUCHINO"}
# model -> the weapons (1 sword, 6 bow; * = all): archers, fighters, berserkers, myrmidons (not the women),
# thieves, assassins, rangers, mages, sages, clergy, valkyries, red dragons, Black Knight, Petrine
# (pal3), Oliver (bsm2); generals only with the sword, riders only with the bow
FIGHT_MODEL = {**{m: "*" for m in ("arc1 sni1 fig1 brm1 swm1 thm1 asm1 reng mgm1 mgf1 sam1 saf1 pri1 bsm1 bsm2 bsf1 "
                                  "mist misv red1 red2 geb1 pal3").split()}, "gen1": "1", "kni1": "6"}
# per model size corrections after comparing with the map models (gallery.py web, Enzo's review
# 2026-12-18): measured front height battle / map model -> factor that brings it to about 1
KEEP_MAP = ("AID_PEGASU2_SIG", "AID_BIRDCR_NR", "AID_DRAGON_2AS3", "JID_BIRD_C",   # Sigrun, Nealuchi, Rajaion, enemy ravens
            "JID_BISHOP,PID_CEPHERAN_FAKE", "JID_BISHOP,PID_CEPHERAN",   # Sephiran (round 6)
            "JID_FALCONKNIGHT/F,PID_SIGRUN")
SIZE_FIX = {"kni1": 1.05, "pal1": 1.14, "amr1": 1.07, "gen1": 1.15, "bet1": 1.40, "bet2": 1.52}
# one person's size on top of the model's (Z lines; gallery round 5, Enzo: Brom and Muarim
# smaller than their map models; amr2 / gen2 are Brom's own, bet1 is shared with enemy tigers)
# a model's weapon size (W lines; round 5: Alondite down to the ground)
WEAPON_SIZE = {"geb1": 1.6, "asnd": 2.0, "asn2": 2.0,   # round 6: Gurgurant bigger (round 10: not smaller again)
               "war1": 1.0, "brm1": 1.0}   # round 17: 1.4 for the axe at the map grip; the battle run went into the ground with it (Enzo 2026-12-25)
# per item type (0 sword, 1 lance, 2 axe, 3 bow): (model, type) -> factor. Empty: the axes of
# Titania and the paladins are at their own size again (Enzo 2026-12-25, smaller than 1.3)
WEAPON_SIZE_T = {}
SHIELD_BORROW = {"som1": {"soldier": "soldier2"}}
PERSON_SIZE = [("amr2", "PID_CHAP", 1.12), ("gen2", "PID_CHAP", 1.15), ("bet1", "PID_MWARIM", 1.15)]
# generals are 1.15 times as big, knights 1.07 (Brom 1.12), their weapons are not (Enzo, 2026-12-26): the W factor takes the body's back
WEAPON_SIZE.update({m: round(1 / SIZE_FIX[m], 3) for m in ("amr1", "gen1")})
WEAPON_SIZE.update({m: round(1 / z, 3) for m, _, z in PERSON_SIZE if m in ("amr2", "gen2")})
SIZE = {"foot": 1.8, "horse": 1.15, "pegasus": 1.15, "wyvern": 1.0, "beast": 1.15, "bird": 1.15, "dragon": 1.0}


def borrow_shield(files, sp, dp, folder, src):
    """copy the sibling's shield.cmp to dp. The port loads the unit's own map texture from
    the shield pack (tex_<record +0xC>.tpl), and a texture missing from every loaded pack hangs
    the game (Windows regression, chap14_base: the Begnion soldiers' tex_65). Every texture
    the borrowing folder's records name that the sibling's pack lacks gets the sibling's
    texture of the same army slot of its plain record (soldier tex_65 -> soldier2 tex_32)."""
    from lz10 import compress, load
    ac = fe8data.load(os.path.join(files, "FE8Anim.bin"))
    n, p = ac.table("AnimData")
    recs = {}
    for i in range(n):
        o = p + 0x14 * i
        f = (ac.str_at(o + 4) or "").rstrip("/")
        if f in (folder, src):
            recs.setdefault(f, []).append((ac.str_at(o), list(ac.data[o + 0xC:o + 0x10])))
    pk = Pack(load(sp))
    ents = [(nm, pk.get(nm)) for nm in pk.names()]
    have = {nm for nm, _ in ents}
    plain = min(recs.get(src, [("", [])]), key=lambda r: len(r[0]))[1]
    added = []
    for _, tex in recs.get(folder, []):
        for a, t in enumerate(tex):
            nm = "tex_%d.tpl" % t
            alt = "tex_%d.tpl" % plain[a] if a < len(plain) else None
            if nm not in have and alt in have:
                ents.append((nm, pk.get(alt)))
                have.add(nm)
                added.append("%s<-%s" % (nm[4:-4], alt[4:-4]))
    if not added:
        shutil.copyfile(sp, dp)
        return
    with open(dp, "wb") as fo:
        fo.write(compress(build(ents)))
    print("    %s: shield of %s, textures %s" % (folder, src, " ".join(added)), flush=True)


def dbx_lines(raw):
    """key / value pairs of a .dbx block (Shift-JIS text, tab separated, # comments)"""
    out = []
    for line in raw.decode("shift_jis", "replace").replace("\r", "").split("\n"):
        line = line.split("#", 1)[0].strip()
        if not line or line in "{}" or line.startswith("¥"):
            continue
        parts = line.split()
        if len(parts) >= 2:
            out.append((parts[0], parts[1]))
    return out


def g_nodes(graw):
    """.g node names and Hips rest height: ([name], hips_y)"""
    _, strtab, count, nodes = struct.unpack_from(">IIII", graw, 0)
    names, hips = [], None
    for i in range(count):
        o = nodes + 0xF4 * i
        no = struct.unpack_from(">I", graw, o + 0xF0)[0]
        e = graw.index(b"\0", strtab + no)
        n = graw[strtab + no:e].decode("latin-1")
        names.append(n)
        if n == "Hips" and hips is None:
            hips = struct.unpack_from(">f", graw, o + 0x58 + 4)[0]
    return names, hips


def retarget(ga, src_names, dst_names, ratio):
    """a .ga of another skeleton for this one: tracks by node name (missing nodes dropped),
    Hips translateY scaled by the hip height ratio"""
    ga = bytearray(ga)
    flags, = struct.unpack_from(">I", ga, 0xC)
    count, toff, coff, _, koff = struct.unpack_from(">IIIII", ga, 0x1C)
    mode = "s16" if flags & 0x10 else ("p32" if flags & 0x20 else "float")
    index = {n: i for i, n in reversed(list(enumerate(dst_names)))}
    kept = []
    for t in range(count):
        node, tf, first, n = struct.unpack_from(">IIII", ga, toff + 16 * t)
        name = src_names[node] if node < len(src_names) else None
        if name not in index:
            continue
        if name == "Hips" and mode != "float":
            for c in range(first, first + n):
                ch, shift, _, _, nk, ko = struct.unpack_from(">HBBHHI", ga, coff + 12 * c)
                if ch != 7:
                    continue
                for k in range(nk):
                    o = koff + 4 * (ko + k)
                    if mode == "s16":
                        f, v = struct.unpack_from(">hh", ga, o)
                        struct.pack_into(">hh", ga, o, f, max(-32768, min(32767, int(round(v * ratio)))))
                    else:
                        w, = struct.unpack_from(">I", ga, o)
                        v = (w & 0x7FFFF) - (w & 0x80000)
                        v = max(-0x80000, min(0x7FFFF, int(round(v * ratio))))
                        struct.pack_into(">I", ga, o, (w & 0xFFF00000) | (v & 0xFFFFF))
        kept.append(struct.pack(">IIII", index[name], tf, first, n))
    kept.sort()   # in this skeleton's order, see battle_retarget.write_ga
    for i, k in enumerate(kept):
        ga[toff + 16 * i:toff + 16 * i + 16] = k
    struct.pack_into(">I", ga, 0x1C, len(kept))
    return bytes(ga), len(kept), count


SUFFIXES = ("_N", "_SW", "_AX", "_HA", "_SP", "_JA", "_BW", "_EX")


def base_aid(n):
    for x in SUFFIXES:
        if n.upper().endswith(x) and len(n) > len(x):
            return n[:-len(x)]
    return n


def unit_folders(files, data, rules):
    """(battle model, map folder) pairs the port will meet: the model is chosen as
    battlemodels.cpp does (animation set > class + person > class), the map folder is the one
    of the FE8Anim record the unit resolves as the game does (src/fepor/auto/text_80042558.c
    get_4F128_resource): the person's set for the class's tier (SID_HIGHER), without one the
    class's. A knight never meets the paladin's folder: building those took a third of the time"""
    ac = fe8data.load(os.path.join(files, "FE8Anim.bin"))
    n, p = ac.table("AnimData")
    folders = {}
    for i in range(n):
        name, folder = ac.str_at(p + 0x14 * i), ac.str_at(p + 0x14 * i + 4)
        if name and folder:
            folders.setdefault(base_aid(name), set()).add(folder.rstrip("/"))
    rd = dict(rules)
    classes = {c["jid"]: c for c in fe8data.parse_classes(data)}
    units = [(j, None, c["anim"]) for j, c in classes.items() if j not in ONE_PERSON]
    for pr in fe8data.parse_persons(data):
        j = pr["job"]
        for jj in (j, (classes.get(j) or {}).get("counterpart")):
            if jj in classes:
                c = classes[jj]
                own = [pr["anims"][c["runtime"]["1c_skill_bits"][0] >> 2 & 1] or c["anim"]]
                # laguz: another bit when transformed, so both of theirs
                for a in own if "human" in c["categories"] else pr["anims"] + [c["anim"]]:
                    units.append((jj, pr["pid"], a))
    pairs = set()
    for j, pid, a in units:
        if not a:
            continue
        a = base_aid(a)
        m = rd.get(a) or (rd.get(j + "," + pid) if pid else None) or rd.get(j)
        if m:
            for f in folders.get(a, ()):
                pairs.add((m, f))
    # a folder that lends its shield (finish_model)
    pairs |= {(m, src) for m, b in SHIELD_BORROW.items() for f, src in b.items() if (m, f) in pairs}
    return pairs


ONE_PERSON = {"JID_TIAMAT/F"}   # a class only its person has, with an animation set of her own


def motion_key(name):
    """wait_sw.ga -> (walk?, weapon suffix)"""
    n = os.path.splitext(name)[0].split("_")
    return n[0].startswith("move"), n[-1]


def map_motions_needed(m, im):
    """the map motions the game can ask for with Enzo's choice (PICK), as motion_key: the ones
    picked, and those of a battle motion the model does not have (battlemodels.cpp battleMotion:
    a walk without a run of its own). The others are left out, they took most of the time"""
    picks = {v for k, v in PICK.items() if k == m or k[0] == m and len(k) == 2} | {PICK.get(m, "bbb")}
    battle = {"n": "no", "sw": "sw", "ax": "ax", "ha": "ax", "sp": "sp", "ja": "sp", "bw": "ar", "ex": "no"}
    need = set()
    for suf, wp in battle.items():
        stand = any(n.endswith(("_poi_" + wp, "_poi_no")) for n in im["motions"])
        armed = suf not in ("n", "ex")
        if not stand or any(p[0 if armed else 1] != "b" for p in picks):
            need.add((False, suf))
        if not im["runs"] or any(p[2] != "b" for p in picks):
            need.add((True, suf))
    return need


def own_runs(graw, motions):
    """the runs of the battle motions that loop in place. The fliers' (pegasus, wyvern, Ashnard)
    are take-offs: they travel 15 to 23 units and climb 30 to 50"""
    import retarget_map
    gm = retarget_map.gmodel
    out, sc = [], gm.GScene(graw)
    hip = next((n.index for n in sc.nodes if n.name in ("Hips", "Hip")), None)
    if hip is None:
        return out
    for n in sorted(motions):
        if not re.search(r"_mov_[a-z]+$", n):
            continue
        a = gm.GAnim(motions[n])
        p, q = (sc.world_matrices(a.sample(f))[hip] for f in (a.start_frame, a.end_frame))
        if max(abs(p[r][3] - q[r][3]) for r in range(3)) < 2.0:
            out.append(n)
    return out


def kind_of(graw, jids, cats):
    """mount from the classes using the model (FE8Data categories), else from node names"""
    c = set()
    for j in jids:
        c |= cats.get(j, set())
    for laguz in ("beast", "bird", "dragon"):   # transformed laguz
        if laguz in c:
            return laguz
    if "fly" in c:
        return "pegasus" if any("PEGASUS" in j or "FALCON" in j for j in jids) else "wyvern"
    if "knight" in c or b"horse" in graw.lower():
        return "horse"
    return "foot"


# tenths of a second of one map folder's motions, for the models where it takes long (M3 Max,
# 2026-12-25): only the order the work starts in, the longest first; never the result
SLOW = {"pal3": 30, "lear": 11, "geb1": 10, "fak1": 8, "fak2": 8, "drm1": 7, "drm2": 7}
# ... and of its fighting motions: the riders whose skirt is laid on the horse in every frame
SLOW_FIGHT = {"pal1": 82, "timt": 67, "pal3": 63, "pal2": 63, "asnd": 39, "asn2": 39, "geb1": 28, "drm1": 27,
              "drm2": 27, "kni1": 23, "kni2": 23, "fak1": 20, "fak2": 20, "heri": 17, "drk1": 15, "drk2": 15,
              "pek1": 15, "misv": 15, "elin": 14, "war1": 13, "gen1": 13, "gen2": 13, "helg": 12}


# battle idles that stand turned to the side, turned back to the front on the map (degrees about
# the vertical axis; Enzo 2026-12-25)
POI_TURN = {"asm1": -45.0}


def turn_motion(ga, node, deg):
    """a .ga with one more track: <node> (the skeleton's root, not animated itself) turned"""
    flags, = struct.unpack_from(">I", ga, 0xC)
    count, toff, coff, _, koff = struct.unpack_from(">IIIII", ga, 0x1C)
    if not flags & 0x30:
        raise ValueError("float keys")
    end, = struct.unpack_from(">i", ga, 0x18)
    tracks = bytes(ga[toff:toff + 16 * count])
    ncurve = max(sum(struct.unpack_from(">II", tracks, 16 * t + 8)) for t in range(count))
    curves = bytearray(ga[coff:coff + 12 * ncurve])
    ga = bytearray(ga) + b"\0" * ((koff - len(ga)) % 4)
    key = (len(ga) - koff) // 4   # keys have 4 bytes each and are counted from the key table
    for k in range(3):
        v = int(round(deg * 64)) if k == 1 else 0
        ga += struct.pack(">hh", 0, v) if flags & 0x10 else struct.pack(">I", v & 0xFFFFF)
        curves += struct.pack(">HBBHHI", 3 + k, 6, 0, end, 1, key + k)
    ga += b"\0" * (-len(ga) % 32)
    # the curve table goes to the end and leaves its place to the grown track table, which has to
    # stay at 0x30; nothing else in the file moves (event blocks hold offsets)
    if coff != toff + 16 * count or len(curves) < 16:
        raise ValueError("unknown .ga layout")
    struct.pack_into(">I", ga, 0x24, len(ga))
    struct.pack_into(">I", ga, 0x1C, count + 1)
    ga[toff:toff + 16 * count + 16] = struct.pack(">IIII", node, 0x10, ncurve, 3) + tracks
    ga += curves
    return bytes(ga + b"\0" * (-len(ga) % 32))


def short_dodge(ga, scene, limit):
    """a dodge of the battle scene that goes at most <limit> back. There the fighters stand far
    apart and the dodge goes up to 14 units back, more than a field of the map; the figure then slid
    back to its place standing (Enzo 2026-12-26: "jumps"). The map's dodges go 2.4 to 4.7 units"""
    import retarget_map
    hip = next((n.index for n in scene.nodes if n.name in ("Hips", "Hip")), None)
    chain = set()
    while hip is not None and hip >= 0:
        chain.add(hip)
        hip = scene.nodes[hip].parent
    anim = retarget_map.gmodel.GAnim(ga)
    if anim.mode == "float":
        return ga
    out, users, todo = bytearray(ga), {}, []
    for t in range(len(anim.tracks)):
        node, _, first, count = struct.unpack_from(">IIII", ga, anim.tracks_off + 16 * t)
        for c in range(first, first + count):
            ch, shift, _, _, n, at = struct.unpack_from(">HBBHHI", ga, anim.curves_off + 12 * c)
            for k in range(at, at + n):
                users[k] = users.get(k, 0) + 1
            if node in chain and ch in (6, 8):
                todo.append((anim.tracks[t]["curves"][c - first]["keys"], shift & 0x3F, at))
    far = max((abs(v - keys[0][1]) for keys, _, _ in todo for _, v in keys), default=0)
    if far <= limit:
        return ga
    for keys, shift, at in todo:
        if len(keys) < 2:
            continue
        if any(users[k] > 1 for k in range(at, at + len(keys))):
            raise ValueError("shared keys")
        for i, (f, v) in enumerate(keys):
            v = int(round((keys[0][1] + (v - keys[0][1]) * limit / far) * (1 << shift)))
            struct.pack_into(">hh" if anim.mode == "s16" else ">I", out, anim.keys_off + 4 * (at + i),
                             *((f, v) if anim.mode == "s16" else (f << 20 | v & 0xFFFFF,)))
    return bytes(out)


def map_events(ga):
    """an attack motion with every event a battle on the map waits for. The map's own motions
    report a blow, an arrow or a throw as 1 (the foe dodges) and then 0 (the hit), and the
    casting of a spell or a magic sword as 2. The battle scene has 0 and 1 for a blow only and
    2 for whatever flies: with 2 alone the map never saw the hit of a bow or a throw and played
    the attack again and again, and a sword without 2 never let its spell go"""
    slots, = struct.unpack_from(">I", ga, 0)
    if ga[8] or not slots:
        return ga
    block, = struct.unpack_from(">I", ga, slots)
    if not block:
        return ga
    count, half = struct.unpack_from(">HH", ga, block)
    keys = []
    for off in struct.unpack_from(">%dH" % count, ga, block + 8):
        f, n = struct.unpack_from(">HH", ga, block + off)
        keys.append((f, list(struct.unpack_from(">%dH" % n, ga, block + off + 4))))

    def at(i):
        return next((f for f, ids in keys if i in ids), None)
    hit = at(0) if at(0) is not None else at(2)
    if hit is None or (at(0) is not None and at(1) is not None and at(2) is not None):
        return ga
    want = []
    if at(0) is None:
        hit += 1
        want.append((hit, 0))
    if at(1) is None:
        want.append((max(hit - 2, 1), 1))
    if at(2) is None:
        want.append((max(min(hit, at(1) if at(1) is not None else hit) - 1, 1), 2))
    for f, i in want:
        same = next((ids for g, ids in keys if g == f), None)
        if same is None:
            keys.append((f, [i]))
        else:
            same.insert(0, i)
    keys.sort(key=lambda k: k[0])
    table, data = bytearray(), bytearray()
    for f, ids in keys:
        table += struct.pack(">H", 8 + 2 * len(keys) + len(data))
        data += struct.pack(">HH%dH" % len(ids), f, len(ids), *ids)
    out = bytearray(ga) + b"\0" * (-len(ga) % 32)
    struct.pack_into(">I", out, slots, len(out))   # the old block stays, unused
    out += struct.pack(">HHI", len(keys), half, 0) + table + data
    return bytes(out + b"\0" * (-len(out) % 32))


def build_model(job):
    """one model's folder without the map motions: (its units.txt lines, log)"""
    files, out, m, im = job
    retarget_map = import_retarget()
    lines, log = [], []
    zdir, graw, motions, tex, kind = im["zdir"], im["graw"], im["motions"], im["tex"], im["kind"]
    gname = im["gname"]
    dst = os.path.join(out, "files", "ymu", "bm_" + m)
    os.makedirs(dst, exist_ok=True)
    if retarget_map and m in retarget_map.RUN_ARMS:
        sc = retarget_map.gmodel.GScene(graw)
        motions = {n: retarget_map.run_arms(d, sc, m) if n in im["runs"] else d for n, d in motions.items()}
    if retarget_map and m in POI_TURN:
        sc = retarget_map.gmodel.GScene(graw)
        root = next(n.index for n in sc.nodes if n.name == "Reference")
        motions = {n: turn_motion(d, root, POI_TURN[m]) if "_poi_" in n else d for n, d in motions.items()}
    for n, d in motions.items():
        if re.search(r"_(poi|mov)_[a-z]+$", n):   # battle idles and runs: marked for the port (readPose)
            d = d[:9] + b"\xb1" + d[10:]
        elif re.search(r"_(at1|at2|cr1|cr2|lda|ldc)_[a-z]+$", n):
            d = map_events(d)
        elif retarget_map and re.search(r"_dog_[a-z]+$", n):
            d = short_dodge(d, retarget_map.gmodel.GScene(graw), 3.0 if kind == "foot" else 4.5)
        with open(os.path.join(dst, n + ".ga"), "wb") as f:
            f.write(d)
    lines.append("G\t%s\t%s" % (m, "\t".join(sorted(motions))))
    if im["runs"]:
        lines.append("N\t%s\t%s" % (m, "\t".join(im["runs"])))
    for i, t in enumerate(tex):
        with open(os.path.join(zdir, t + ".tpl"), "rb") as f:
            d = f.read()
        with open(os.path.join(dst, "tex_%d.tpl" % i), "wb") as f:
            f.write(d)
    with open(os.path.join(dst, "pack.cmp"), "wb") as f:
        f.write(compress(build([("skeleton.g", graw), ("body.gs", im["gs"])])))
    log.append("bm_%s: %s, %d motions, %d textures, %s%s" % (m, gname, len(motions), len(tex), kind,
          ", run of " + im["borrowed"] if im.get("borrowed") else ""))
    if retarget_map:
        bs = retarget_map.gmodel.GScene(graw)
        base = retarget_map.battle_base(files, m)
        if retarget_map.mount_prefix(bs):
            hips = next((n.index for n in bs.nodes if n.name == "Hips"), None)
            if hips is not None:
                lines.append("S\t%s\t%s" % (m, "\t".join(
                    bs.nodes[i].name for i in [hips] + sorted(retarget_map._subtree(bs, hips) - {hips}))))
                for n, par, L in retarget_map.arm_locals(bs, base):
                    lines.append("A\t%s\t%s\t%s\t%s" % (m, n, par, "\t".join("%.5f" % v for v in L)))
                for root, sub in retarget_map.cloth_roots(bs):
                    lines.append("C\t%s\t%s" % (m, "\t".join(
                        bs.nodes[i].name for i in [root] + sorted(sub - {root}))))
    return lines, log


def behind():
    """the workers let the fonts and the icons go first: those are few long steps, this work fills
    every core until the end anyway"""
    try:
        if sys.platform == "win32":
            import ctypes
            k = ctypes.windll.kernel32
            k.GetCurrentProcess.restype = ctypes.c_void_p
            k.SetPriorityClass.argtypes = [ctypes.c_void_p, ctypes.c_uint]
            k.SetPriorityClass(k.GetCurrentProcess(), 0x4000)   # BELOW_NORMAL_PRIORITY_CLASS
        else:
            os.nice(5)
    except (OSError, AttributeError):
        pass


def build_folder(job):
    """the motions of one map folder on a model's battle skeleton: (motions built?, hip scale, log)"""
    files, out, m, f, graw, gs, kind, want, fight = job
    retarget_map = import_retarget()
    if not retarget_map:
        return False, 0.0, []
    dst = os.path.join(out, "files", "ymu", "bm_" + m, f)
    try:
        got, why = retarget_map.retarget_folder(
            files, f, retarget_map.gmodel.GScene(graw), retarget_map.battle_base(files, m),
            laguz=kind if kind in ("beast", "bird", "dragon") else None, body=gs, model=m,
            want=None if want is None or fight else lambda n: motion_key(n) in want, fight=fight,
            travel=1.0 / SIZE[kind] if kind in ("pegasus", "wyvern") else None)
    except Exception as e:  # noqa: BLE001
        got, why = {}, "failed: %s" % e
        retarget_map.retarget_folder.hscale = 0.0
    hs = retarget_map.retarget_folder.hscale
    for n, d in got.items():
        os.makedirs(dst, exist_ok=True)
        with open(os.path.join(dst, n), "wb") as fo:
            fo.write(d)
    return hs > 0, hs, ["    %s: %s" % (f, why if hs > 0 else "battle motions (%s)" % why)]


def finish_model(job, model, parts):
    """a model's parts put together in the order of its map folders, whichever was ready first:
    (model, its units.txt lines, size or None, log)"""
    files, out, m, im, folders = job[:5]
    lines, log = model
    size, kind = None, im["kind"]
    dst = os.path.join(out, "files", "ymu", "bm_" + m)
    for f, (got, hs, flog) in zip(folders, parts):
        if got:
            lines.append("F\t%s\t%s" % (m, f))
            if kind in ("beast", "bird", "dragon") and size is None:
                # laguz forms: as big as the map beast (hip heights)
                size = max(0.8, min(2.5, 1.0 / hs)) if hs > 0 else SIZE[kind]
        log += flog
    # a map folder without a shield takes a sibling's (round 5, Enzo: the generic soldier,
    # whose map model has none, as the halberdier's soldier2 has)
    for f, src in SHIELD_BORROW.get(m, {}).items():
        sp, dp = os.path.join(dst, src, "shield.cmp"), os.path.join(dst, f, "shield.cmp")
        if os.path.exists(sp) and os.path.isdir(os.path.dirname(dp)) and not os.path.exists(dp):
            borrow_shield(files, sp, dp, f, src)
    return m, lines, size, log


def import_retarget():
    """retarget_map.py with the FE10 port's battle_retarget.py copied here; None = not there"""
    try:
        import retarget_map
        return retarget_map
    except ImportError as e:
        print("no retarget (%s): units stand in the battle idle" % e)
        if os.environ.get("FE9_MODBUILD"):
            raise   # the apps' builder: fail the step instead of building models without map poses
        return None


def build_models(jobs):
    """every model on all cores: {model: finish_model's result}. A model and each of its map
    folders are work of their own, so that a big model does not end up alone on one core"""
    os.environ.setdefault("OPENBLAS_NUM_THREADS", "1")   # one thread per process
    work = []   # (tenths of a second, key, function, its job)
    for j in jobs:
        files, out, m, im, folders, want = j
        work.append((0, (m, None), build_model, (files, out, m, im)))
        for fight in (False, True):
            work += [((SLOW_FIGHT.get(m, 6) if fight else SLOW.get(m, 2)), (m, f, fight), build_folder,
                      (files, out, m, f, im["graw"], im["gs"], im["kind"], want, fight)) for f in folders]
    work.sort(key=lambda w: -w[0])
    left = {j[2]: 1 + 2 * len(j[4]) for j in jobs}
    byname = {j[2]: j for j in jobs}
    got, done = {}, {}

    def took(key, r):
        got[key] = r
        m = key[0]
        left[m] -= 1
        if not left[m]:
            done[m] = finish_model(byname[m], got[m, None], [got[m, f, False] for f in byname[m][4]])
            for f in byname[m][4]:
                if got[m, f, False][0] and not got[m, f, True][0]:
                    print("    %s: %s fights with battle motions" % (m, f))
            print("\n".join(done[m][3]))
        print("PROGRESS battle %d %d" % (len(got), len(work)), flush=True)

    print("PROGRESS battle 0 %d" % len(work), flush=True)
    from mathfast import F
    print("matrices and animations in %s" % ("C" if F else "Python (slow)"), flush=True)
    n = min(len(work), os.cpu_count() or 1, 16)
    if n > 1:
        try:
            # Linux: workers that have everything loaded already (nothing runs in threads here);
            # the Mac's system libraries do not allow that, Windows has no fork
            how = "fork" if sys.platform.startswith("linux") else "spawn"
            if how == "fork" and import_retarget():
                import numpy  # noqa: F401
            with ProcessPoolExecutor(n, mp_context=multiprocessing.get_context(how), initializer=behind) as ex:
                running = {ex.submit(fn, job): key for _, key, fn, job in work}
                for f in as_completed(running):
                    took(running[f], f.result())
        except (OSError, BrokenProcessPool) as e:
            print("no worker processes (%s): one after the other" % e, flush=True)
    for _, key, fn, job in work:
        if key not in got:
            took(key, fn(job))
    return done


def main(argv):
    args = [a for a in argv if not a.startswith("--")]
    only = None
    for i, a in enumerate(argv):
        if a == "--only":
            only = set(argv[i + 1].split(","))
            args.remove(argv[i + 1])
    if len(args) < 2:
        sys.exit(__doc__)
    files, mods = args[0], args[1]
    out = os.path.join(mods, "battle-models")
    os.makedirs(out, exist_ok=True)
    with open(os.path.join(out, "mod.ini"), "w") as f:
        f.write("[mod]\nname = Battle models on the map\ncategories = ignore\n")

    zdbx = dict(Pack(load(os.path.join(files, "zdbx.cmp"))).items())
    data = fe8data.load(os.path.join(files, "FE8Data.bin"))
    cats = {c["jid"]: set(x for x in c["categories"] if x) for c in fe8data.parse_classes(data)}
    laguz_cat = {"beast", "dragon", "bird"}   # transformed laguz: battle models without hands

    rules = []   # (key, model)
    for k, v in dbx_lines(zdbx["zdbx/jobList.dbx"]):
        if k == "class":
            continue
        pid = None
        if "=" in v:
            pid, v = v.split("=", 1)
        if v == "no":
            continue
        rules.append((k + ("," + pid if pid else ""), v))

    # a person's own animation set (AID_KNIGHT2_TIA): the model of that person's class, keyed by
    # the animation set, with the person's texture. An event copy of the person can carry
    # another class (Enzo: Titania in the map talk after the prologue showed as the generic
    # paladin, PID_TIAMAT_EV on the map with JID_PALADIN_?/F). Only when the person's own class
    # uses that animation set, laguz left out (their second set is the transformed one)
    rd = dict(rules)
    classes = {c["jid"]: c for c in fe8data.parse_classes(data)}
    anim_classes = {}
    for c in classes.values():
        if c["anim"]:
            anim_classes.setdefault(base_aid(c["anim"]), set()).add(c["jid"])
    aid_pids = {}
    for pr in fe8data.parse_persons(data):
        for a in pr["anims"]:
            if a:
                aid_pids.setdefault(base_aid(a), set()).add((re.sub(r"_EV$", "", pr["pid"]), pr["job"]))
    aid_person = {}   # animation set -> person (its texture)
    for a, owners in sorted(aid_pids.items()):
        if len({o[0] for o in owners}) != 1 or a in rd or a in KEEP_MAP:
            continue
        pid = next(iter(owners))[0]
        base = max((x for x in anim_classes if a.startswith(x + "_")), key=len, default=None)
        jobs = {j for _, j in owners if base and j in anim_classes[base]}
        if len(jobs) != 1:
            continue
        j = next(iter(jobs))
        if cats.get(j, set()) & laguz_cat or j + "," + pid in KEEP_MAP:   # Sephiran keeps his map model
            continue
        m = rd.get(j + "," + pid) or rd.get(j)
        if m:
            rules.append((a, m))
            aid_person[a] = pid

    models = sorted(set(m for _, m in rules))
    lines = []
    usable = set()
    info = {}
    for m in models:
        zdir = os.path.join(files, "zu", m)
        if not os.path.isdir(zdir):
            continue
        paks = {p[len(m) + 1:-4]: p for p in os.listdir(zdir) if p.endswith(".pak") and p.startswith(m + "_")}
        if not paks:
            continue
        order = sorted(paks, key=lambda w: PAK_ORDER.index(w) if w in PAK_ORDER else -1)
        first = Pack(open(os.path.join(zdir, paks[order[-1]]), "rb").read())
        gname = next(n for n in first.names() if n.endswith(".g"))
        gsname = next(n for n in first.names() if n.endswith(".gs"))
        graw = first.get(gname)
        jids = [k.split(",")[0] for k, v in rules if v == m and k.startswith("JID_")]
        if b"_r_hand_" not in graw and not any(cats.get(j, set()) & laguz_cat for j in jids):
            continue
        usable.add(m)
        prm = dict(dbx_lines(zdbx.get("zu/%s_prm.dbx" % m, b"")))
        tex = []   # battle texture file names, index = tex_<k>
        def tex_index(name):
            if name not in tex:
                tex.append(name)
            return tex.index(name)
        army = []
        for key in ARMY_KEYS:
            t = prm.get(key, m)
            if not os.path.exists(os.path.join(zdir, t + ".tpl")):
                t = m
            army.append(tex_index(t))
        keyed = []
        for k, v in prm.items():
            if (k.startswith("PID_") or k.startswith("AID_")) and os.path.exists(os.path.join(zdir, v + ".tpl")):
                keyed.append((k, tex_index(v)))
                keyed += [(a, tex_index(v)) for a, pid in sorted(aid_person.items())
                          if pid == k and rd.get(a, m) == m and (a, m) in rules and a not in prm]
        jids = [k.split(",")[0] for k, v in rules if v == m and k.startswith("JID_")]
        kind = kind_of(graw, jids, cats)
        scale = SIZE[kind]
        mline = len(lines)
        lines.append("M\t%s\t%.2f\t%s" % (m, scale, "\t".join(str(a) for a in army)))
        for k, i in keyed:
            lines.append("T\t%s\t%s\t%d" % (m, k, i))
        motions = {}
        for w in order:
            for n, d in Pack(open(os.path.join(zdir, paks[w]), "rb").read()).items():
                if n.endswith(".ga"):
                    motions[n[:-3]] = d
        names, hips = g_nodes(graw)
        info[m] = dict(zdir=zdir, graw=graw, gs=first.get(gsname), gname=gname, motions=motions,
                       tex=tex, kind=kind, names=names, hips=hips, mline=mline, army=army)
    # classes that never walk in battle (archers, mages, healers, ...) borrow the run of a
    # model of the same kind with the most node names in common (motions address nodes by index)
    def walk(m):
        return [n for n in info[m]["motions"] if re.search(r"_(mov|sds)_", n)]
    walkers = [d for d in sorted(info) if walk(d) and info[d]["hips"]]
    for m in info:
        info[m]["runs"] = own_runs(info[m]["graw"], info[m]["motions"])
    for m in sorted(info):
        im = info[m]
        if walk(m) or not im["hips"]:
            continue
        best = None
        for d in walkers:
            if info[d]["kind"] != im["kind"]:
                continue
            common = len(set(info[d]["names"]) & set(im["names"]))
            if best is None or common > best[0]:
                best = (common, d)
        if not best:
            continue
        d = best[1]
        for n in walk(d):
            code = re.search(r"_(mov|sds)_", n).group(1)
            if code != "mov":
                continue
            w = n.split("_mov_", 1)[1]
            ga, k, c = retarget(info[d]["motions"][n], info[d]["names"], im["names"], im["hips"] / info[d]["hips"])
            im["motions"]["%s_mov_%s" % (m, w)] = ga
        im["borrowed"] = d
    # map stand / walk motions retargeted onto the battle skeleton, per map folder the model meets
    import_retarget()   # missing: say so (or fail) once, before any work
    folders = {}
    for m, f in sorted(unit_folders(files, data, rules)):
        folders.setdefault(m, []).append(f)
    done = build_models([(files, out, m, info[m], folders.get(m, []),
                          None if "--all-motions" in argv else map_motions_needed(m, info[m]))
                         for m in sorted(info) if not only or m in only])
    for m in sorted(done):
        _, mlines, size, _ = done[m]
        lines += mlines
        if size is not None:
            im = info[m]
            lines[im["mline"]] = "M\t%s\t%.2f\t%s" % (m, size, "\t".join(str(a) for a in im["army"]))
    with open(os.path.join(out, "units.txt"), "w") as f:
        f.write("# battle models on the map (tools/mods/battle_models/build_battle_models.py)\n")
        for k, m in rules:
            if m in usable and k not in KEEP_MAP:
                f.write("R\t%s\t%s\n" % (k, m))
        # named units with their own map model but no battle model of their own: they keep the
        # map model (Enzo, gallery round 4: Sigrun showed as a generic falcon knight, the raven
        # Nealuchi as a generic raven). Checked first (by animation id), "-" names no model.
        for aid in KEEP_MAP:
            f.write("R\t%s\t-\n" % aid)
        for i, ln in enumerate(lines):
            t = ln.split("\t")
            if t[0] == "M" and t[1] in SIZE_FIX:
                t[2] = "%.2f" % (float(t[2]) * SIZE_FIX[t[1]])
                lines[i] = "\t".join(t)
        lines += ["Z\t%s\t%s\t%.2f" % z for z in PERSON_SIZE if z[0] in usable]
        for m in sorted(usable):
            lines.append("U\t%s\t*\t%s" % (m, PICK.get(m, "bbb")))
            lines += ["U\t%s\t%s\t%s" % (m, k[1], v) for k, v in sorted(PICK.items(), key=str) if k[0] == m and len(k) == 2]
        lines += ["B\tPID_%s\t%s" % (p, w) for w, ps in FIGHT_PERSON.items() for p in ps.split()]
        lines += ["B\t%s\t%s" % b for b in sorted(FIGHT_MODEL.items()) if b[0] in usable]
        lines += ["W\t%s\t%.3f" % w for w in sorted(WEAPON_SIZE.items()) if w[0] in usable]
        lines += ["V\t%s\t%d\t%.2f" % (m, t, z) for (m, t), z in sorted(WEAPON_SIZE_T.items()) if m in usable]
        f.write("\n".join(lines) + "\n")
    print("%d rules, %d models" % (sum(1 for _, m in rules if m in usable), len(usable)))


if __name__ == "__main__":
    main(sys.argv[1:])
