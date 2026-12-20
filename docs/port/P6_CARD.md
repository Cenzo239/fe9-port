# P6: memory card saves (CARD) on the host

Status (2026-12-02): **host CARD layer done and unit-tested; save slot headers converted
between the card's big-endian layout and the game's host order (section 6), checked with the
game's own slot CRC code on Enzo's saves; the payload's raw blocks with multi-byte fields
converted too (section 7); not yet exercised by the game's menus** (previous status, 2026-12-01:
(the host boot does not reach the title / save menu yet: it stays in the logo stage, P3_BOOT
blocker 1; the boot path only calls `CARDInit` and `CARDGetSerialNo`, which reports NOCARD
before a mount exactly as the SDK does).)

PORT_PLAN 4.5 option (b): our own CARD over one `.gci` per file. It is the same on-disk
format as Dolphin's "GCI folder" memory cards, so saves move between Dolphin and the port by
copying files, without a card image tool.

## 1. Use

```
FE9_CARD_DIR=DIR      card folder of slot A (default ~/Library/Application Support/FE9Port/card_a)
FE9_CARD_BLOCKS=N     card size in user blocks: 59, 251 (default), 507, 1019, 2043
FE9_CARD=off          no card in either slot (the P3 placeholder behaviour)
FE9_CARD_NO_BACKUP=1  no backup copies
FE9_TRACE_CARD=1      every call with its result, files loaded/written, callbacks
```

* **Import from Dolphin**: copy the `.gci` (Dolphin: Memory Card Manager -> Export, or the
  files of `Dolphin Emulator/GC/USA/Card A/` in GCI-folder mode) into the card folder. Any
  file name ending in `.gci` is accepted and is updated in place when the game saves.
* **Export to Dolphin**: copy the `.gci` from the card folder into Dolphin's GCI folder
  (`GC/USA/Card A/`) or import it in the Memory Card Manager. Files the port creates are
  named as Dolphin names them: `<maker>-<game>-<file name>.gci`, e.g.
  `01-GFEE-FIREEMBLEM8J.gci`.
* Slot B is always empty.

## 2. Format

A `.gci` is the 64-byte card directory entry (`CARDDir`, big-endian, exactly the bytes of the
card's directory block) followed by the file's blocks, `length * 8 KiB`:

| off | size | field | PoR's save file (both test saves) |
|---|---|---|---|
| 0x00 | 4 | game code | `GFEE` |
| 0x04 | 2 | maker | `01` |
| 0x06 | 1 | 0xFF | |
| 0x07 | 1 | banner format (bits 0-1: none / C8 / RGB5A3; bit 2 animation) | 1 or 5 (C8) |
| 0x08 | 32 | file name | `FIREEMBLEM8J` |
| 0x28 | 4 | modification time, seconds since 2000-01-01 (local) | |
| 0x2C | 4 | icon/banner offset in the file (< 512) | 0 |
| 0x30 | 2 | icon formats, 2 bits per frame | 0x0015 (3 C8 frames) |
| 0x32 | 2 | icon speeds, 2 bits per frame | 0x003B |
| 0x34 | 1 | permission (0x04 public, 0x08 no copy, 0x10 no move) | 0x04 / 0x0C |
| 0x35 | 1 | copy counter | 0 |
| 0x36 | 2 | first block (card-specific; ignored on load) | |
| 0x38 | 2 | length in blocks | 19 (0x26000 bytes) |
| 0x3A | 2 | 0xFFFF | |
| 0x3C | 4 | comment offset (two 32-byte strings) | 0x6000 |

A file is loaded when it has a valid header and is exactly `64 + length * 8192` bytes; other
files are skipped with a message, as are a second file with the same game/maker/name, files
beyond 127 and files that do not fit in the card's blocks.

## 3. Implementation (`port/dol-extra/card_dol.cpp`)

The card is held in memory: 127 directory entries (big-endian `CARDDir` bytes), each with
its data and its block chain on a simulated FAT (blocks 5 .. size-1, the first five are the
system blocks), so `CARDFileInfo.iBlock`, `CARDFreeBlocks` and INSSPACE behave as on a real
card. Mount (re)reads the folder; files get file numbers in file-name order.

Semantics are those of the SDK sources in `src/dolphin/card` (they were the reference for
every check):

* **Result code / async**: the control block's result (`CARDGetResultCode`) is NOCARD before
  a mount and after `CARDUnmount`. An accepted `*Async` request returns READY and leaves the
  result BUSY; the work is done at once (host file I/O) and an interrupt posted with
  `fe9_irq_post` (os_dol.cpp) then sets the final result and calls the callback
  `cb(chan, result)`, so the game's callback (`fn_800EB80C`: `result = CARDGetResultCode()`,
  busy flag off) sees the final code. Requests while BUSY return BUSY. Errors the SDK
  detects before card I/O (FATAL_ERROR for bad arguments / alignment, NAMETOOLONG, EXIST,
  NOENT, INSSPACE, NOFILE, NOPERM, LIMIT) return at once without a callback and set the
  result code. Synchronous calls return the final result.
* **Access rules** (`__CARDAccess/IsWritable/IsReadable`): files of other game codes are
  invisible to `CARDOpen`/`CARDDelete`, readable through `CARDFastOpen`/`CARDGetStatus` when
  public (0x04), writable only with the global/company bits. The disc ID is read live from
  0x80000000 (`DVDGetCurrentDiskID`) at each check, as the SDK does: PoR's save code itself
  rewrites the disc ID there to delete/recreate its file under another game code
  (`fn_800EB884`).
* `CARDProbeEx`: memory size in Mbit (251 blocks: 16, 59 blocks: 4), sector size 8192
  (the game refuses any other). `CARDRead*`: offset and length multiples of 512;
  `CARDWrite*`: of 8192; both within the file (LIMIT). Read/write leave
  `fileInfo->offset/iBlock` after the transfer as the SDK. Writes set the modification time.
* `CARDGetStatus` / `CARDSetStatus[Async]`: banner / icon / comment fields and the
  computed offsets (`offsetBanner`, `offsetIcon[8]`, `offsetIconTlut`, `offsetData`, SDK
  `UpdateIconOffsets`), the SDK's iconAddr < 512 and comment-within-8 KiB checks.
  `CARDGet/SetAttributes[Async]` (permission byte, SDK mask 0x1C). `CARDRename[Async]`,
  `CARDDelete[Async]`, `CARDFastDelete[Async]`, `CARDCreate[Async]` (new entry: permission
  0x04, no icon/comment, icon speed "fast", zero-filled blocks), `CARDFormat[Async]`
  (all files moved to the backups), `CARDCheck[Ex][Async]` (READY: there is no
  directory/FAT to repair), `CARDGetSerialNo` (stable per card folder: the game only uses it
  as a random seed), `CARDGetEncoding` (ANSI), `CARDGetMemSize/SectorSize/CurrentMode`,
  `CARDGetXferredBytes`, `CARDCancel`, `CARDSet/GetFastMode`. The detach callback is
  never called (the card is never pulled).
* **Game-memory structs**: `CARDStat` (0x6C) and `CARDFileInfo` (0x14) are in game memory
  but read by natively compiled code, so their fields are host order; only directory entries
  are big-endian. Pointer arguments go through `fe9_wptr` (truncated 32-bit game pointers,
  e.g. the file name `(u32)lbl_802725D8 + 0x70`), callbacks through `fe9_wii2fn` when they
  arrive as 32-bit values.
* **Disk writes**: the whole `.gci` is rewritten (temp file + `rename`, so a crash never
  leaves a half-written file) on Create, Write, SetStatus, SetAttributes and Rename; Delete
  removes it.
* **Backups** (`<card dir>_backups/`): at the first mount of a session the folder's `.gci`
  files are copied to `<date-time>-mount/` unless identical to the newest such copy; a file
  the game deletes or formats away is moved to `<date-time>-delete/` first. PoR saves by
  CARDDelete + CARDCreate + CARDWrite, so the previous save is always recoverable from
  there. The newest 60 backup folders are kept.

## 4. Test: `port/tools/card_test.cpp` (`fe9_card_test`)

```
cmake -S port -B build/port-card -G Ninja [-DFE9_SANITIZE=ON]
ninja -C build/port-card fe9_card_test
build/port-card/fe9_card_test build/port-card/work ../saves/*.gci
```

Standalone (stubs for `fe9_irq_post` with a manual interrupt queue, `DVDGetCurrentDiskID`),
254 checks, all passing under ASan/UBSan:

1. Synthetic file: probe (slot A 16 Mbit / 8 KiB, slot B NOCARD), NOCARD before mount,
   async mount / check (READY returned, BUSY until the interrupt, callback sees its result
   via `CARDGetResultCode`), create (EXIST, NAMETOOLONG, INSSPACE, non-sector size), write
   (alignment, LIMIT), read back sync and async (offset/iBlock advance), status with banner,
   icons and comment (offsets as the SDK computes them, comment crossing a block rejected),
   attributes, the `.gci` on disk byte by byte (Dolphin name, big-endian header, data),
   unmount + remount from the folder, rename, async delete, fast delete, free blocks/files,
   deleted files kept in the backups, BUSY for a request during a pending one, the live disc
   ID (another game code's file: invisible to open, readable when public, NOPERM on delete),
   format.
2. Each Dolphin export given: header fields printed; loaded as the only file of a fresh
   card; `CARDOpen` by its name; every `CARDGetStatus` field equal to the header;
   `CARDRead` and `CARDReadAsync` of all 19 blocks equal to the file; writing the same blocks
   back leaves the file byte-identical except for the modification time, updated in place
   (the imported file name is kept).

Enzo's two saves (`../saves/*.gci`, not in the repository) both pass. They share the file
name `FIREEMBLEM8J`, so only one of them can be on a card at a time (the second is skipped
with a message, as a card cannot hold two files of one name). A scratch card for in-game
tests is `build/port-card/game_card/` (one of them copied in; not committed).

## 5. Open issues

1. **In-game test pending**: needs the boot to reach the title screen and the save menu
   (P3_BOOT blocker 1). Then: `FE9_CARD_DIR=build/port-card/game_card FE9_TRACE_CARD=1`,
   `FE9_PAD_SCRIPT` to Continue / Load, compare with Dolphin.
2. **Save contents are big-endian**: done for the slot headers (section 6) and the payload
   (section 7), except packed C bitfields (unit 0x1A4, BMST 0x9C; section 7). Not yet
   checked through the game's full load / save path (needs the menus).
3. `CARDCheck` never repairs anything and mount never reports BROKEN/ENCODING (a folder has
   no directory/FAT checksums); the game's "format the card?" path is therefore unreachable
   unless the folder is unreadable (IOERROR).
4. Host file I/O is synchronous inside the call; fine for 152 KiB saves.

## 6. Save format: slot headers (`port/dol-extra/save_fmt.cpp`)

PoR's file (19 blocks) holds save slots on 8 KiB boundaries of the file data (Enzo's saves:
0x2000, 0x6000, .. 0x16000 (0x4000 each), 0x1A000 and 0x20000 (0x6000)). Each slot: 0x40 bytes
of text (title, date), a header, the payload from 0x70:

| off | field | |
|---|---|---|
| 0x40 | u32 `FE8J` 0x4645384A | magic |
| 0x44 | u32 0x20050201 | version (`fn_801E4194` writes it) |
| 0x48 | u32 | save counter (`save_slot_size`, newest slot wins) |
| 0x4C | s32 | slot size, end of the CRC range |
| 0x50 | u32 | CRC-32 (reflected, 0xEDB88320; `fn_800EC1F8` table, `fn_800EC0A4`) of [0x70, size); 0x12345678 = none |
| 0x54 | u32 | |
| 0x58 | u32 x 2 | 64-bit play time; `fn_801E38E0` reads it as two s32 halves, so it is converted as two words |
| 0x60.. | bytes | state (1 = flagged: no CRC check), .., 0x62 kind |

The CARD layer (`readCommon` / `writeCommon`) calls `fe9_save_to_host` / `fe9_save_to_card`
for files of game GFEE / maker 01: every slot header inside the transferred range (found by
magic + version in the source byte order, so never swapped twice) becomes host order in the
game buffer on read and big-endian in the card's copy on write (game memory is not touched
on write). The CRC runs over bytes and is unaffected.

Checks:

* `fe9_card_test` (part 2, per real save): the data read through `CARDRead` equals the file
  with the slot headers converted; every slot's header read natively gives magic, version,
  size and a CRC equal to the CRC-32 of its payload (both saves: 8 and 6 slots, all OK; one
  flagged slot each). 272 checks pass.
* **In the host build with the game's code**: `FE9_SAVE_SELFTEST=../saves/X.gci fe9_host ...`
  runs the game's slot check `fn_801E4268` and slot finisher `fn_801E4194` (version + CRC
  recomputed with `fn_800EC1F8` / `fn_800EC0A4`) on each slot after the read conversion,
  converts back as a card write and compares: both saves: **all slots pass the game's CRC
  check, the recomputed CRCs equal the stored ones, round trip byte-identical**.

The payload is handled at the serializers (section 7). The 24 slot checkers now pass the
CRC table to `fn_800EC1F8` (they called it without arguments; MWCC passes it in r3).

## 7. Save format: payload

The payload (sections `SYSF`, `BMST`, `MDST`, `UNIP`, `SOKO`, `FWEP`, ... at 0x70) is
written by ~25 serializers through a stream object (32-bit start and cursor words). Its
multi-byte primitives already produce big-endian bytes (`fn_8017A574` u32, `fn_8017A5C4` u16,
`fn_8017A4CC` u64; readers `fn_8017A950` / `fn_8017A9B0` / `fn_8017A860`), so on the host they
read and write the console layout. What remains are the raw block copies (`fn_8017A430` write,
`fn_8017A810` read, `fn_8017A480` string), checked one by one (all call sites):

| block | size | contents (from the code that uses it) | host |
|---|---|---|---|
| BMST 0x00 (`fn_8014C39C` / `fn_8014C1B8`) | 0x10 | 8 x u16 (`fn_8014D698` clears them as s16) | swapped |
| BMST 0x20 | 0x30 | names (Shift-JIS / ASCII bytes) | as is |
| BMST 0x3C4 | 0x140 | 40 x {u8, u8, u16, u32} (`fn_8014D698` clears them so) | swapped |
| BMST 0x504 | 0x18 | map name (string) | as is |
| bitsets (`fn_80105A30` / `fn_80105A04`): BMST 0x74, 0x84, unit 0x1BC | 0x10 | 4 x u32, bit n in word n / 32 (`fn_80105D4C`) | swapped |
| unit 0x1A0 (`fn_8003CA94` / `fn_8003C830`) | 4 | u32 flags (~110 u32 accesses) | swapped |
| unit 0x1A4 (`fn_80104160` / `fn_80104134`) | 4 | packed C bitfields (u16 and u8 views, `fn_80104410`) | as is (open) |
| unit 0x1AB, 0x1B4, 0x20C (`fn_8001D044`), 0x214 | 8, 8, 8, 0xA | byte arrays (cleared byte-wise; 0x20C = weapon ranks) | as is |
| BMST 0x9C (`fn_80199B88` / `fn_80199A60`) | 4 | u8 bitfields (`fn_801998B0`) | as is (open) |
| FWEP (`fn_800C2980` / `fn_800C2930`) | 0x480 | 48 x 0x18 bytes (ids, RGBA bytes; one 4-byte copy of the colour, order-preserving) | as is |
| "T" (`fn_8010FBA8` / `fn_8010FB7C`) | 0x204 | 64 x 8 bytes, u32 count at 0x200 | count swapped |
| SOKO entries (`fn_801CA814`), 1-byte copies (`fn_80025DCC`) | | bytes | as is |

The conversion is a call to `fe9_save_raw(block, kind)` (`save_fmt.cpp`) right after each
raw read (on the game object) and each raw write (on the bytes just written to the stream,
`fe9_save_stream_tail`), all under `TARGET_PC`.

Check (`FE9_SAVE_SELFTEST=FILE.gci`, extended): for every slot that passes the CRC check,
the game's own BMST reader and writer (`fn_8014C1B8` / `fn_8014C39C`) and "T" reader and
writer (`fn_8010FB7C` / `fn_8010FBA8`) run on the slot's section bytes; the written bytes are
compared with the file, and the converted fields are checked for range (record ids and
counts, cumulative values non-decreasing, "T" count <= 64). Both of Enzo's saves: **every
checked section reads and writes back byte-identical, all fields in range** (12 of 14 slots;
the 2 flagged slots are skipped). Values are not recorded here (the saves are private).

Open:

1. **Packed bitfields** (unit 0x1A4, BMST 0x9C): MWCC allocates C bitfields from the most
   significant bit, clang on the host from the least; the code also reads 0x1A4 as a u16 and
   0x1A5 as a u8. A Dolphin save's bytes arrive as they are, which matches the code's explicit
   shift-and-mask reads but not its C bitfield accesses. Needs a port-wide rule for bitfields
   (a P3 question), then the matching save conversion.
2. The unit (`UNIP`) and the other sections are not run through the game's code in the
   selftest (their readers need more game state); the unit fields above are converted from the
   code review only.
3. The full load / save through the menus (needs the boot to reach them).

## 8. Loading a Dolphin save in the game (2026-12-02)

Path: title -> Start -> file menu "Restart Chapter" -> slot list -> a slot -> load, driven with
`FE9_INPUT_SIM` (P7) on a scratch `FE9_CARD_DIR` holding a **copy** of a save (the game deletes
a slot it considers corrupted). `FE9_DUMP_UNITS=1` prints the unit table (persons, classes,
item slots) whenever it changes, to check what was decoded.

Fixed on the way:

* **System record `SYSF`** at slot +0x70 (`lbl_80331FB8`, 0x48 bytes: u32 magic, u32 version,
  u64 card serial, u16, 30 bytes, 4 x u32, 8 bytes) is copied with native stores by the slot
  writer `fn_801E3CA8` and the readers (`fn_801E2620`, `fn_801DF960`): a Dolphin save was
  reported "corrupted" and deleted. It lies inside the CRC range, so `save_fmt.cpp` converts it
  with the header and recomputes the CRC for the converted bytes when the stored one matched
  (both directions; a CRC that was wrong stays wrong). The selftest round trip stays
  byte-identical.
* **Play time** (`fn_801E3A60`): the 64-bit header word was passed as four 32-bit halves to the
  host `__div2i(s64, s64)`: always 0.
* `text_800C96F8.c` (String class) did not compile on the host (one K&R definition): 15 stubs.
* List insert / erase helpers (`fn_8013FCE0`, `fn_8013FC68`, `fn_80144E34`): MWCC struct-return
  ABI (hidden result pointer, Iter by address) vs. C++ struct returns on arm64: shifted
  arguments, null list in the base menu setup `fn_8016A1BC`.
* Item slots +4 (uses) / +5 (flags, forge index) are one big-endian u16 in the stream but u8
  fields for the game: stored byte-wise (`fn_8001C15C` / `fn_8001C21C`).

Result (Enzo's saves): the slot list shows the slots, a slot loads (chapter script, map data,
base window graphics, shop data, the base BGM stream starts), and the unit table holds the
save's party with sane persons, classes, levels and items. It stops at the base screen fade-in
with an Aurora fatal "indexed XF load from unmapped array 24" (a display list loads a light
object by index from an array that was never set), right after the unit model packs load:
model rendering (P4).

Open: saving from the game (not reachable yet); the slot rows show no chapter title (not
compared with Dolphin yet).
