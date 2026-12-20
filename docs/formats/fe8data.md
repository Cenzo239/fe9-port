# FE8Data.bin (PoR main database)

Reader: `tools/formats/fe8data.py` (stdlib Python, written from the game's C and the file,
independent of the port code). It is the reference for the native M1 dump
(`fe9data_dump --table persons|classes|items`, see `docs/PORT_PLAN.md` section 7).

```
python3 -I tools/formats/fe8data.py <files>/FE8Data.bin                  # summary + checks
python3 -I tools/formats/fe8data.py <files>/FE8Data.bin --table persons  # JSON lines
python3 -I tools/formats/fe8data.py <files>/FE8Data.bin --table classes [--no-runtime]
python3 -I tools/formats/fe8data.py <files>/FE8Data.bin --table items
python3 -I tools/formats/fe8data.py <files>/FE8Data.bin --table labels|head
```

Every record has the file view (named fields) and a `runtime` view: what the loader writes
into the in-memory record, keyed `<runtime offset>_<name>`, so a dump of the game's arrays
can be compared field by field.

GFEE01 counts: **340 persons, 115 classes (jobs), 189 items**, 98 skills; file 0x23D2C
bytes, data 0x1CBD4, 6686 relocations, 112 labels. `DatabaseHead` holds the build stamp
(`2005/06/29 10:11:21` plus the author's name).

## Loading (fn_8001B134)

`fn_8001B134(path)` calls `fn_8003FCCC` for `FE8Data.bin`, `FE8Anim.bin` and
`FE8Effect.bin` (DVD read, relocation, label registration). `fn_8000D2BC(name)` then looks a
label up across the loaded files (`AnimData` and `EffectData` come from the other two files).
Order and handlers (strings at `lbl_80268510`):

| label | handler | runtime |
|---|---|---|
| `DatabaseHead` | printed (date, author) | - |
| `SkillData` | pointer kept | `lbl_803671E8` = label+4, records 0x28 (`fn_80019DF0(i)`) |
| `PersonData` | `fn_8001AC18` | `lbl_803671D4[lbl_803671D0]`, 0x64 bytes each |
| `JobData` | `fn_8001A5E4` | `lbl_803671DC[lbl_803671D8]`, 0x64 bytes each |
| `ItemData` | `fn_80019FC4` | `lbl_803671E4[lbl_803671E0]`, 0x48 bytes each |
| `AnimData` (FE8Anim) | inline | 0x14-byte runtime records |
| `RelianceData` | `fn_8003B844` | pointer kept |
| `DivineData`, `TerrainData` | pointer kept (+`fn_8005B820`) | |
| `EffectData` (FE8Effect) | inline | 0xC-byte runtime records |
| `ChapterData` | `fn_8017A7D4` / `fn_8017A950` | |
| `GroupData`, `KiznaData` | `fn_8000D354` / `fn_801B8798` | |

Each table loader also registers the record under its ID string (`fn_8000D3EC(id, rec)`).

## Container

No compression (no LZ10/Yaz0 header). Same IS relocatable container as RD's data files;
all integers big-endian:

| off | type | field |
|---|---|---|
| 0x00 | u32 | file size (must equal the real size) |
| 0x04 | u32 | data size; data = file[0x20 : 0x20+size] |
| 0x08 | u32 | relocation count |
| 0x0C | u32 | label count |
| 0x10 | u32 | second label count (0) |
| 0x14 | u8[12] | zero |
| 0x20 | | data |
| | u32[n] | relocations: data offsets of u32 fields holding data-relative pointers |
| | {u32 data_off, u32 name_off}[labels] | label table |
| | char[] | label names, name_off relative to the start |

Every string field in the tables is a relocated pointer to a NUL-terminated Shift-JIS string
in the data block; a null pointer is 0 and not in the relocation list (the reader rejects a
non-zero field that is not relocated). Labels: `PersonData`, `JobData`, `ItemData`,
`SkillData`, the 98 `SID_*` skill records, `DatabaseHead`, `DivineData`, `TerrainData`,
`RelianceData`, `BattleTerrData`, `BattleSkyData`, `ChapterData`, `GroupData`, `KiznaData`,
`GameData`.

The game reads every field with byte loads (`(p[0]<<24)+...`), so the loaders work on
unaligned data; the records here are 4-aligned anyway. Each table starts with a u32 count;
the records follow and the loader advances `p = (p + bytes + 3) & ~3`. In GFEE01 every
table ends exactly where the next label starts (the reader checks this).

## PersonData: 0x54 bytes (fn_8001AC18)

12 pointers, 33 bytes, 3 bytes padding. Runtime id = index+1 (rec+0x18).

| file | field | runtime | notes |
|---|---|---|---|
| 0x00 | pid | 0x00 | `PID_*` |
| 0x04 | name_msg | 0x04 | `MPID_*` |
| 0x08 | help_msg | 0x08 | null in all 340 records |
| 0x0C | face | 0x0C | `FID_*` |
| 0x10 | job | 0x10 | `JID_*` default class |
| 0x14 | affinity | 0x54 u8 | `fn_8003BA80`: fire 1, thunder 2, wind 3, water 4, dark 5, light 6, heaven 7, telius 8, else 0 |
| 0x18 | weapon ranks | 0x35 u8[8] | 9-char string, `fn_8001CC48` converts 8 chars: S 0xFB, A 0xB5, B 0x79, C 0x47, D 0x1F, E 1, `-`/`*` 0 (other chars leave the byte) |
| 0x1C-0x24 | skills x3 | 0x40 u32[4] | `fn_80105DAC`: bit = index in SkillData (first 0x62 searched) |
| 0x28 | anim 1 | 0x5C | `AID_*` |
| 0x2C | anim 2 | 0x60 | `AID_*` |
| 0x30 | u16 id | 0x5A | 1..338, not unique (325 distinct) |
| 0x32 | u16 | 0x58 | 0 is replaced by `fn_8000CEE4(0x16E)` (RNG 0..365) at load |
| 0x34 | u8 | 0x56 | mostly 0 (16, 5, 10 for a few) |
| 0x35 | u8 | 0x55 | 0 is replaced by 30; 30 in every record |
| 0x36 | level | 0x1A | |
| 0x37 | s8 con | 0x1B | name is a guess (Soren -3) |
| 0x38 | s8 weight | 0x1C | name is a guess |
| 0x39 | s8[8] bases | 0x1D | hp str mag skl spd lck def res, added to the class bases |
| 0x41 | u8[8] growths | 0x25 | same order (Ike 75/50/20/50/55/35/40/40) |
| 0x49 | u8[8] unk_19 | 0x2D | percent-like values 0..99, meaning unknown |

The runtime keeps bytes 0x36..0x50 as one block at rec+0x1A..0x34.

## JobData: 0x64 bytes (fn_8001A5E4)

15 pointers, 40 bytes, 0 padding (`(p+0x2B)&~3`). Runtime id = index+1 (rec+0x38).

| file | field | runtime | notes |
|---|---|---|---|
| 0x00 | jid | 0x00 | `JID_*`; a name containing `/F` (`strstr`, `fn_80234198`) adds `SID_FEMALE` |
| 0x04 | name_msg | 0x04 | `MJID_*` |
| 0x08 | help_msg | 0x08 | `MH_J_*` |
| 0x0C | counterpart | 0x0C | promotion for tier 1, base class for tier 2 (null in 5) |
| 0x10 | natural_weapon | 0x14 | `IID_*NAIL` / `IID_*BREATH` for laguz, else null |
| 0x14 | weapon ranks | 0x2C u8[8], 0x34 ptr | as for persons; the string pointer is kept too |
| 0x18-0x28 | skills x5 | 0x1C u32[4] | bitset; then if bit 3 (`SID_TWICE`) is clear, bit 0x44 (`SID_TACKLE`) is set (`fn_80105BC0`/`fn_80105D4C`) |
| 0x2C-0x34 | categories x3 | 0x3A u16 | `fn_8001DA94`: mage 1, fly 2, knight 4, armor 8, alize 0x10, human 0x20, beast 0x40, dragon 0x80, bird 0x100, final 0x200, hero 0x400, boss 0x800, doorbreak 0x1000 |
| 0x38 | anim | 0x18 | `AID_*` |
| 0x3C | con (guess) | 0x3C | |
| 0x3D | weight (guess) | 0x3D | |
| 0x3E | move | 0x3E | |
| 0x3F | unk_03 | 0x3F | 1..4 |
| 0x40 | skill capacity (guess) | 0x40 | 15/20/25/40, 0 |
| 0x41-0x43 | unk_05..07 | 0x41-0x43 | |
| 0x44 | s8[8] bases | 0x44-0x48, 0x4A-0x4B | lck (0x49 in file) is **not** copied; it is 0 in every class |
| 0x4C | u8[8] caps | 0x4C-0x50, 0x52-0x53 | lck (0x51) not copied; 40 in every class |
| 0x54 | u8[8] growths | 0x54 | |
| 0x5C | s8[8] unk_20 | 0x5C | +-5 values per stat (e.g. Myrmidon -5/0/0/+5/0/+5/-5/0); guess: growth modifiers |

## ItemData: 0x60 bytes (fn_80019FC4)

16 pointers, 30 bytes, 2 bytes padding. Runtime record 0x48 bytes, id = index+1 (rec+0xE).

| file | field | runtime | notes |
|---|---|---|---|
| 0x00 | iid | 0x00 | `IID_*`; also `fn_8001E7C0(iid)` -> rec+0x14 (0x81 heal, 0x83 rest/antitoxin, 0x84 status staves, 0x85 warp/rescue/unlock/keys/mine, 0x86 hammerne, 0x87 torch/holy water/m-shield, else 0x0C) |
| 0x04 | name_msg | 0x04 | `MIID_*` |
| 0x08 | help_msg | 0x08 | `MH_I_*` |
| 0x0C | type | 0x12 u8 | `fn_8001EB44`: sword 0, lance 1, axe 2, bow 3, flame 4, thunder 5, wind 6, rod 7, knife 8, fang 9, item 10, acc 11, anything else 0 |
| 0x10 | type2 | 0x13 u8 | same map; differs from type for 6 items |
| 0x14 | rank | 0x16 u8 | `fn_8001CE78`: S 0xFB, A 0xB5, B 0x79, C 0x47, D 0x1F, E 1, N/null 0 |
| 0x18-0x2C | attributes x6 | 0x38 u64 | `fn_8001DE1C` flag table (in the reader, `ITEM_ATTR_FLAG`); `absolutehit` and `areaattack` appear in the file but set no flag |
| 0x30-0x34 | effective x2 | 0x0C u16 | category flags as for classes |
| 0x38 | effect | 0x40 | `EID_*` |
| 0x3C | effect2 | 0x44 | `EID_*_WP`, 5 items |
| 0x40 | u16 price per use | 0x10 | Iron Sword 10 x 46 uses |
| 0x42 | uses | 0x18 | |
| 0x43 | might | 0x19 | |
| 0x44 | hit | 0x1A | |
| 0x45 | weight | 0x1B | |
| 0x46 | crit | 0x1C | |
| 0x47 | range min | 0x1D | |
| 0x48 | range max | 0x1E | |
| 0x49 | unk_09 | 0x15 | nearly unique per item (sort order or icon, guess) |
| 0x4A | wexp (guess) | 0x17 | 0..3 |
| 0x4B | s8[10] stat bonus | 0x1F | hp str mag skl spd lck def res mov con (Ragnell def +5, stat boosters) |
| 0x55 | s8[8] unk_15 | 0x2A | +-5 values like the class block (guess: growth modifiers) |
| 0x5D | unk_1d | 0x29 | 0..8, mostly 4 |

Example (short): Ragnell = sword/sword, rank N, uses 20, Mt 18, Hit 80, Wt 20, Crt 5,
range 1-2, def +5, attributes heroonly/sealcrit/infinity/stormsw/valuable/weakA.

## SkillData

u32 count (98) + 0x28-byte records whose first field is the `SID_*` string; each record also
has its own `SID_*` label. Only the name lookup is used by the three loaders above; the rest
of the record is not decoded here.

## Open points

* Names marked "guess" (person con/weight, class con/weight/skill capacity, item wexp,
  the +-5 blocks) come from the values, not from code that reads them.
* `unk_19` (persons), `unk_03`/`unk_05..07` (classes), `unk_09`/`unk_1d` (items) are
  carried through unchanged.
* FE8Anim.bin (`AnimData`, 0x14-byte records: 2 pointers, 8 bytes, u32) and FE8Effect.bin (`EffectData`, 0xC-byte records: pointer, 4 bytes, pointer) are loaded
  by the same function but are not covered by the reader yet.
