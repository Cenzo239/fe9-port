#!/usr/bin/env python3
"""Independent reader for Fire Emblem: Path of Radiance (GFEE01) FE8Data.bin.

FE8Data.bin is loaded by fn_8001B134("FE8Data.bin") during start-up. It is NOT
compressed: it is an Intelligent Systems relocatable container (same layout as
RD's FE10Data.cms after LZ10) whose labels name the data tables. The person,
class (job) and item tables are fixed-size records of pointers (to Shift-JIS
strings inside the data block) followed by a byte block. See
docs/formats/fe8data.md for the layout and the game functions it comes from.

This reader is written from the game's C (fn_8001AC18 persons, fn_8001A5E4
jobs, fn_80019FC4 items) and the file itself; it does not use any port code, so
it can be used to check the native M1 build (fe9data_dump).

Python 3.9+, stdlib only.

CLI:
    python3 -I tools/formats/fe8data.py FE8Data.bin                   # summary
    python3 -I tools/formats/fe8data.py FE8Data.bin --table persons   # JSON lines
    python3 -I tools/formats/fe8data.py FE8Data.bin --table classes
    python3 -I tools/formats/fe8data.py FE8Data.bin --table items
    python3 -I tools/formats/fe8data.py FE8Data.bin --table labels

Each record also carries "runtime": the values the loader stores into the
in-memory record (field name -> value, keyed by the runtime offset in hex),
for a direct comparison with a dump of the game's own arrays.

Unknown fields are kept as unk_XX (XX = offset inside the record's byte block).
"""
import argparse
import json
import struct
import sys

HEADER_SIZE = 0x20

STATS8 = ("hp", "str", "mag", "skl", "spd", "lck", "def", "res")
# fn_8001CC48 reads 8 chars of the rank string (the files carry 9).
RANK_TYPES = ("sword", "lance", "axe", "bow", "flame", "thunder", "wind", "rod")
# fn_8001CC48: rank letter -> weapon experience stored in the runtime record
RANK_WEXP = {"S": 0xFB, "A": 0xB5, "B": 0x79, "C": 0x47, "D": 0x1F, "E": 0x01,
             "-": 0x00, "*": 0x00}
# fn_8001CE78: item rank string -> required weapon experience
ITEM_RANK_WEXP = {"S": 0xFB, "A": 0xB5, "B": 0x79, "C": 0x47, "D": 0x1F, "E": 0x01,
                  "N": 0}
# fn_8001EB44: weapon type string -> runtime type (unknown strings -> 0)
WEAPON_TYPE = {"sword": 0, "lance": 1, "axe": 2, "bow": 3, "flame": 4,
               "thunder": 5, "wind": 6, "rod": 7, "knife": 8, "fang": 9,
               "item": 10, "acc": 11}
# fn_8003BA80: affinity string -> runtime id (null/unknown -> 0)
AFFINITY = {"fire": 1, "thunder": 2, "wind": 3, "water": 4, "dark": 5,
            "light": 6, "heaven": 7, "telius": 8}
# fn_8001DA94: category name -> u16 flag (MSFX_FLAG_*; job rec+0x3A, item rec+0xC)
CATEGORY_FLAG = {"mage": 0x0001, "fly": 0x0002, "knight": 0x0004, "armor": 0x0008,
                 "alize": 0x0010, "human": 0x0020, "beast": 0x0040,
                 "dragon": 0x0080, "bird": 0x0100, "final": 0x0200,
                 "hero": 0x0400, "boss": 0x0800, "doorbreak": 0x1000}
# fn_8001DE1C: item attribute name -> u64 flag (item rec+0x38)
ITEM_ATTR_FLAG = {
    "twice": 0x20, "magsw": 0x40, "revatr": 0x80, "fang": 0x30000000200,
    "longfar": 0x400, "poison": 0x800, "sh": 0x1000, "crit0": 0x2000,
    "sealcrit": 0x4000, "skysfxseal": 0x8000, "lycsfxseal": 0x10000,
    "lycdamhalf": 0x20000, "sfxseal": 0x40000, "finalonly": 0x80000,
    "blackonly": 0x100000, "heroonly": 0x200000, "humanonly": 0x400000,
    "beastonly": 0x800000, "knightonly": 0x1000000, "shootonly": 0x2000000,
    "eqA": 0x4000000, "eqB": 0x8000000, "eqC": 0x10000000, "eqD": 0x20000000,
    "eqrevA": 0x40000000, "beastsamul": 0x100000000, "JH": 0x200000000,
    "movtw": 0x400000000, "breath": 0x800000000, "resire": 0x1000000000,
    "weakA": 0x2000000000, "stormsw": 0x4000000000, "flutter": 0x8000000000,
    "infinity": 0x10000000000, "valuable": 0x20000000000,
    "noneart": 0x200000000000}
# fn_8001E7C0: item kind byte (rec+0x14) from the IID; everything else 0x0C
ITEM_KIND = {
    "IID_LIVE": 0x81, "IID_RELIVE": 0x81, "IID_RECOVER": 0x81,
    "IID_REBLOW": 0x81, "IID_RESERVE": 0x81, "IID_VULNERARY": 0x81,
    "IID_ELIXIR": 0x81, "IID_REST": 0x83, "IID_DETOXDRUG": 0x83,
    "IID_SLEEP": 0x84, "IID_BERSERK": 0x84, "IID_SILENCE": 0x84,
    "IID_WARP": 0x85, "IID_RESCUE": 0x85, "IID_UNLOCK": 0x85,
    "IID_TREASUREKEY": 0x85, "IID_DOORKEY": 0x85, "IID_ROBBERSKEY": 0x85,
    "IID_MINE": 0x85, "IID_HAMMERNE": 0x86, "IID_MSHIELD": 0x87,
    "IID_TORCH": 0x87, "IID_HOLYWATER": 0x87, "IID_JACKLIGHT": 0x87}
SKILL_SIZE = 0x28          # SkillData record size (fn_80019DF0)
SKILL_LOOKUP_MAX = 0x62    # fn_80105DAC searches the first 98 skills


class Container:
    """IS relocatable container (all integers big-endian).

      0x00 u32 file_size
      0x04 u32 data_size        data = file[0x20 : 0x20 + data_size]
      0x08 u32 pointer_count
      0x0C u32 label_count
      0x10 u32 label2_count     (0 here)
      0x14 u8[12] zero
      0x20 data
      ...  u32 pointer_offsets[pointer_count]   data offsets of pointer fields
      ...  {u32 data_offset, u32 name_offset}[label_count + label2_count]
      ...  char names[]
    """

    def __init__(self, raw):
        if len(raw) < HEADER_SIZE:
            raise ValueError("file too small")
        (self.file_size, self.data_size, self.pointer_count,
         self.label_count, self.label2_count) = struct.unpack_from(">5I", raw, 0)
        if self.file_size != len(raw):
            raise ValueError("header file_size 0x%x != real size 0x%x"
                             % (self.file_size, len(raw)))
        self.data = raw[HEADER_SIZE:HEADER_SIZE + self.data_size]
        p = HEADER_SIZE + self.data_size
        self.pointers = struct.unpack_from(">%dI" % self.pointer_count, raw, p)
        self.pointer_set = frozenset(self.pointers)
        p += 4 * self.pointer_count
        nlab = self.label_count + self.label2_count
        names = p + 8 * nlab
        self.labels = {}
        self.label_list = []
        for i in range(nlab):
            off, noff = struct.unpack_from(">2I", raw, p + 8 * i)
            end = raw.index(b"\0", names + noff)
            name = raw[names + noff:end].decode("ascii")
            self.labels[name] = off
            self.label_list.append((off, name))

    def u8(self, o):
        return self.data[o]

    def u16(self, o):
        return struct.unpack_from(">H", self.data, o)[0]

    def u32(self, o):
        return struct.unpack_from(">I", self.data, o)[0]

    def cstr(self, o):
        end = self.data.index(b"\0", o)
        return self.data[o:end].decode("shift_jis", "replace")

    def str_at(self, o):
        """String the pointer field at data offset o points to (None if null)."""
        v = self.u32(o)
        if o not in self.pointer_set:
            if v:
                raise ValueError("field 0x%x = 0x%x is not relocated" % (o, v))
            return None
        return self.cstr(v)

    def table(self, label):
        """(count, first record offset) of a table that starts with a u32 count."""
        base = self.labels[label]
        return self.u32(base), base + 4


def load(path):
    with open(path, "rb") as f:
        return Container(f.read())


def _s8(v):
    return v - 256 if v >= 0x80 else v


def _stats(raw, signed=False):
    return {k: (_s8(v) if signed else v) for k, v in zip(STATS8, raw)}


def _ranks(s):
    """8 weapon ranks as the loader stores them (runtime weapon exp)."""
    out = {}
    if s is None:
        return out
    for t, c in zip(RANK_TYPES, s):
        if c in RANK_WEXP:
            out[t] = c
    return out


def _wexp(s):
    """fn_8001CC48: runtime u8[8] weapon exp (unknown letters leave 0)."""
    if s is None:
        return None  # the game would read through a null pointer
    return [RANK_WEXP.get(c, 0) for c in s[:8]]


def skill_names(c):
    """SkillData: u32 count + 0x28-byte records whose first field is the SID."""
    n, p = c.table("SkillData")
    return [c.str_at(p + SKILL_SIZE * i) for i in range(n)]


def _skill_bits(c, names):
    """fn_80105DAC: set bit <skill index> in a u32[4] bitset per SID name."""
    if not hasattr(c, "_sidx"):
        c._sidx = {}
        for i, s in enumerate(skill_names(c)[:SKILL_LOOKUP_MAX]):
            c._sidx.setdefault(s, i)
    words = [0, 0, 0, 0]
    for s in names:
        if s is not None and s in c._sidx:
            i = c._sidx[s]
            words[i >> 5] |= 1 << (i & 31)
    return words


def _bits_names(c, words):
    sk = skill_names(c)
    return [sk[i] for i in range(128) if words[i >> 5] >> (i & 31) & 1]


def _flags(table, names):
    v = 0
    for s in names:
        if s is not None:
            v |= table.get(s, 0)
    return v


# --------------------------------------------------------------------------
# PersonData (fn_8001AC18): 0x54-byte records, runtime 0x64 bytes

PERSON_SIZE = 0x54
PERSON_PTRS = 12


def parse_persons(c):
    n, p = c.table("PersonData")
    out = []
    for i in range(n):
        f = [c.str_at(p + 4 * k) for k in range(PERSON_PTRS)]
        b = c.data[p + 0x30:p + 0x30 + 33]
        rec = {
            "index": i + 1,                 # runtime id (rec+0x18)
            "offset": p,
            "pid": f[0],
            "name_msg": f[1],               # MPID_*
            "help_msg": f[2],               # ptr 2 (rec+0x8): null in all 340 records
            "face": f[3],                   # FID_*
            "job": f[4],                    # JID_* default class
            "affinity": f[5],
            "weapon_ranks_str": f[6],
            "weapon_ranks": _ranks(f[6]),
            "skills": [s for s in f[7:10]],  # SID_* x3 (null = none)
            "anims": [f[10], f[11]],        # AID_* (rec+0x5C, rec+0x60)
            "id": (b[0] << 8) | b[1],       # u16, rec+0x5A
            "u16_02": (b[2] << 8) | b[3],   # u16, rec+0x58; 0 -> rand(366) at load
            "unk_04": b[4],                 # rec+0x56
            "unk_05": b[5],                 # rec+0x55; 0 -> 30 at load
            "level": b[6],                  # rec+0x1A
            "con": _s8(b[7]),               # rec+0x1B, added to class value (guess)
            "weight": _s8(b[8]),            # rec+0x1C, added to class value (guess)
            "bases": _stats(b[9:17], signed=True),   # rec+0x1D, added to class bases
            "growths": _stats(b[17:25]),    # rec+0x25
            "unk_19": list(b[25:33]),       # rec+0x2D..0x34
        }
        aff = AFFINITY.get(f[5], 0) if f[5] else 0
        rt = {
            "00_pid": f[0], "04_name_msg": f[1], "08_help_msg": f[2],
            "0c_face": f[3], "10_job": f[4],
            "18_index": i + 1,
            "1a_bytes": list(b[6:33]),
            "35_wexp": _wexp(f[6]),
            "40_skill_bits": _skill_bits(c, f[7:10]),
            "54_affinity": aff,
            "55_unk": b[5] if b[5] else 30,
            "56_unk": b[4],
            "58_u16": ((b[2] << 8) | b[3]) or "rand(366)",
            "5a_id": (b[0] << 8) | b[1],
            "5c_anim": f[10], "60_anim": f[11],
        }
        rec["runtime"] = rt
        out.append(rec)
        p += PERSON_SIZE
    return out


# --------------------------------------------------------------------------
# JobData (fn_8001A5E4): 0x64-byte records, runtime 0x64 bytes

JOB_SIZE = 0x64
JOB_PTRS = 15


def parse_classes(c):
    n, p = c.table("JobData")
    out = []
    for i in range(n):
        f = [c.str_at(p + 4 * k) for k in range(JOB_PTRS)]
        b = c.data[p + 0x3C:p + 0x3C + 40]
        skills = [s for s in f[6:11]]
        rec = {
            "index": i + 1,                 # runtime id (rec+0x38)
            "offset": p,
            "jid": f[0],
            "name_msg": f[1],               # MJID_*
            "help_msg": f[2],               # MH_J_*
            "counterpart": f[3],            # promotion (tier 1) / base class (tier 2)
            "natural_weapon": f[4],          # IID_* laguz claw/breath, rec+0x14
            "weapon_ranks_str": f[5],
            "weapon_ranks": _ranks(f[5]),
            "skills": skills,               # SID_* x5 (null = none)
            "categories": [f[11], f[12], f[13]],   # SFXC-like names (human, knight, ...)
            "anim": f[14],                  # AID_*, rec+0x18
            "con": b[0],                    # rec+0x3C (guess)
            "weight": b[1],                 # rec+0x3D (guess)
            "move": b[2],                   # rec+0x3E
            "unk_03": b[3],                 # rec+0x3F
            "skill_capacity": b[4],         # rec+0x40 (20 tier 1, 25 tier 2; guess)
            "unk_05": b[5], "unk_06": b[6], "unk_07": b[7],
            "bases": _stats(b[8:16], signed=True),   # lck (b[13]) is not loaded
            "caps": _stats(b[16:24]),                # lck (b[21]) is not loaded
            "growths": _stats(b[24:32]),
            "unk_20": [_s8(x) for x in b[32:40]],    # +-5 values (guess: growth mods)
        }
        female = f[0] is not None and "/F" in f[0]
        bits = _skill_bits(c, skills)
        # fn_80105BC0(set, 3) == 0 -> fn_80105D4C(set, 0x44)
        if not bits[0] & (1 << 3):
            bits[0x44 >> 5] |= 1 << (0x44 & 31)
        if female:
            bits = [a | b for a, b in zip(bits, _skill_bits(c, ["SID_FEMALE"]))]
        rt = {
            "00_jid": f[0], "04_name_msg": f[1], "08_help_msg": f[2],
            "0c_counterpart": f[3], "14_natural_weapon": f[4], "18_anim": f[14],
            "1c_skill_bits": bits,
            "1c_skill_names": _bits_names(c, bits),
            "2c_wexp": _wexp(f[5]), "34_ranks_ptr": f[5],
            "38_index": i + 1,
            "3a_category_flags": _flags(CATEGORY_FLAG, f[11:14]),
            "3c_bytes": list(b[0:13]),
            "4a_bytes": list(b[14:21]),
            "52_bytes": list(b[22:40]),
        }
        rec["female"] = female
        rec["runtime"] = rt
        out.append(rec)
        p += JOB_SIZE
    return out


# --------------------------------------------------------------------------
# ItemData (fn_80019FC4): 0x60-byte records, runtime 0x48 bytes

ITEM_SIZE = 0x60
ITEM_PTRS = 16


def parse_items(c):
    n, p = c.table("ItemData")
    out = []
    for i in range(n):
        f = [c.str_at(p + 4 * k) for k in range(ITEM_PTRS)]
        b = c.data[p + 0x40:p + 0x40 + 30]
        rec = {
            "index": i + 1,                 # runtime id (rec+0xE)
            "offset": p,
            "iid": f[0],
            "name_msg": f[1],               # MIID_*
            "help_msg": f[2],               # MH_I_*
            "type": f[3],                   # weapon type string (rec+0x12)
            "type2": f[4],                  # (rec+0x13)
            "rank": f[5],                   # required rank letter (rec+0x16)
            "attributes": f[6:12],          # attribute names x6 (fn_8001DE1C)
            "effective": [f[12], f[13]],    # category names (fn_8001DA94, rec+0xC)
            "effect": f[14],                # EID_* (rec+0x40)
            "effect2": f[15],                # EID_*_WP, rec+0x44 (5 items)
            "price_per_use": (b[0] << 8) | b[1],    # rec+0x10
            "uses": b[2],                   # rec+0x18
            "might": b[3],                  # rec+0x19
            "hit": b[4],                    # rec+0x1A
            "weight": b[5],                 # rec+0x1B
            "crit": b[6],                   # rec+0x1C
            "range_min": b[7],              # rec+0x1D
            "range_max": b[8],              # rec+0x1E
            "unk_09": b[9],                 # rec+0x15 (sort/icon number? guess)
            "wexp": b[10],                  # rec+0x17 (weapon exp per use; guess)
            "stat_bonus": dict(zip(STATS8 + ("mov", "con"),
                                   [_s8(x) for x in b[11:21]])),  # rec+0x1F
            "unk_15": [_s8(x) for x in b[21:29]],   # rec+0x2A, +-5 (guess: growth mods)
            "unk_1d": b[29],                # rec+0x29
        }
        rt = {
            "00_iid": f[0], "04_name_msg": f[1], "08_help_msg": f[2],
            "0c_effective_flags": _flags(CATEGORY_FLAG, f[12:14]),
            "0e_index": i + 1,
            "10_price": (b[0] << 8) | b[1],
            "12_type": WEAPON_TYPE.get(f[3], 0) if f[3] else None,
            "13_type2": WEAPON_TYPE.get(f[4], 0) if f[4] else None,
            "14_kind": ITEM_KIND.get(f[0], 0x0C),
            "15_unk": b[9],
            "16_rank_wexp": ITEM_RANK_WEXP.get(f[5], 0) if f[5] else 0,
            "17_wexp": b[10],
            "18_bytes": list(b[2:9]),
            "1f_bytes": list(b[11:21]),
            "29_unk": b[29],
            "2a_bytes": list(b[21:29]),
            "38_attr_flags": _flags(ITEM_ATTR_FLAG, f[6:12]),
            "40_effect": f[14], "44_effect2": f[15],
        }
        rec["runtime"] = rt
        out.append(rec)
        p += ITEM_SIZE
    return out


def parse_head(c):
    """DatabaseHead: two strings (update date, updater) printed at load."""
    o = c.labels["DatabaseHead"]
    return {"date": c.str_at(o + 4), "author": c.str_at(o + 8)}


TABLES = {"persons": parse_persons, "classes": parse_classes,
          "items": parse_items}


def check(c):
    """Consistency checks: each table ends where the next label starts."""
    problems = []
    for label, size in (("PersonData", PERSON_SIZE), ("JobData", JOB_SIZE),
                        ("ItemData", ITEM_SIZE)):
        n, p = c.table(label)
        end = p + n * size
        nxt = min((o for o, _ in c.label_list if o >= end), default=None)
        if nxt != end:
            problems.append("%s ends at 0x%x, next label at %s"
                            % (label, end, hex(nxt) if nxt is not None else None))
    return problems


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("file")
    ap.add_argument("--table", choices=sorted(TABLES) + ["labels", "head"])
    ap.add_argument("--no-runtime", action="store_true",
                    help="omit the per-record 'runtime' view")
    a = ap.parse_args(argv)
    c = load(a.file)
    if a.table is None:
        print("file_size=0x%x data_size=0x%x pointers=%d labels=%d"
              % (c.file_size, c.data_size, c.pointer_count, c.label_count))
        for name, fn in sorted(TABLES.items()):
            print("%-8s %d records" % (name, len(fn(c))))
        for msg in check(c):
            print("WARNING:", msg)
        return 0
    if a.table == "labels":
        for off, name in c.label_list:
            print(json.dumps({"offset": off, "label": name}))
        return 0
    if a.table == "head":
        print(json.dumps(parse_head(c), ensure_ascii=False))
        return 0
    for rec in TABLES[a.table](c):
        if a.no_runtime:
            rec.pop("runtime", None)
        print(json.dumps(rec, ensure_ascii=False))
    return 0


if __name__ == "__main__":
    sys.exit(main())
