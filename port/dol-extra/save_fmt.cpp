// PoR save file (FIREEMBLEM8J, 19 blocks): GameCube byte order on the card, host order in the
// game's buffer (docs/port/P6_CARD.md, "Save format").
//
// The file holds save slots on 8 KiB boundaries (Dolphin saves: file offsets 0x6000 +
// 0x4000 * k, and 0x20000). A slot starts with 0x40 bytes of text (title, date) and a header
// the save code reads and writes with plain loads / stores:
//
//   0x40 u32 'FE8J' (0x4645384A)   0x44 u32 version 0x20050201   0x48 u32 save counter
//   0x4C s32 slot size (CRC end)   0x50 u32 CRC-32 of [0x70, size) (or 0x12345678: none)
//   0x54 u32                       0x58 u64 play time (native u64 on the host: one 8-byte value)
//   0x60.. bytes (state, ..., kind)
//   0x70  the system record 'SYSF' (inside the CRC range; native stores too): converted with
//         the header, the CRC recomputed for the converted bytes when it matched (swapSys)
//
// The CRC (fn_800EC0A4, reflected CRC-32 0xEDB88320) runs over bytes, so it is the same on
// both sides as long as the payload bytes are. The CARD layer calls these on every transfer of
// the game's own files: a slot header in the transferred range becomes host order on read and
// big-endian (in the card's copy, not in game memory) on write. A slot is recognised by its
// magic and version in either order, so a header is never swapped twice.
//
// Slot payload (sections SYSF, BMST, MDST, UNIP, SOKO, FWEP, ... at 0x70): the serializers
// write multi-byte values through stream primitives that already produce big-endian bytes
// (fn_8017A574 / fn_8017A5C4 / fn_8017A4CC, read back by fn_8017A950 / 9B0 / 860), except for
// raw block copies (fn_8017A430 write, fn_8017A810 read). The raw blocks that hold multi-byte
// fields are converted at their call sites (under TARGET_PC) with fe9_save_raw below:
//   BMST 0x00   8 x u16                          (fn_8014C39C / fn_8014C1B8)
//   BMST 0x3C4  40 x {u8, u8, u16, u32}          (same)
//   bitsets     4 x u32 (BMST 0x74 / 0x84, unit 0x1BC: fn_80105A30 / fn_80105A04)
//   unit 0x1A0  u32 flags                        (fn_8003CA94 / fn_8003C830)
//   "T" 0x200   s32 entry count (64 x 8 bytes before it) (fn_8010FBA8 / fn_8010FB7C)
// Byte-only raw blocks (BMST 0x20 names, BMST 0x504 map name, FWEP 48 x 0x18 bytes, unit
// 0x1AB / 0x1B4 / 0x20C / 0x214 byte arrays) need nothing. Packed C bitfields (unit 0x1A4,
// BMST 0x9C) are copied as bytes: see docs/port/P6_CARD.md.
#include "fe9/host.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

const uint32_t kMagic = 0x4645384A, kVersion = 0x20050201;
const uint32_t kSlotAlign = 0x2000;
const unsigned kWords[] = {0x40, 0x44, 0x48, 0x4C, 0x50, 0x54};

uint32_t rbe32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
uint32_t h32(const uint8_t* p) { uint32_t v; memcpy(&v, p, 4); return v; }
void swapWords(uint8_t* h) {
    for (unsigned o : kWords) {
        uint8_t* p = h + o;
        uint8_t t = p[0]; p[0] = p[3]; p[3] = t;
        t = p[1]; p[1] = p[2]; p[2] = t;
    }
    /* 0x58: the 64-bit play time, stored by the slot writer as a native u64 (fn_801E1540 copies
       BMST +0x58); converted as one 8-byte value (as two words the halves came out swapped on the
       card); fn_801E3A60 reads it as a u64 on the host too */
    for (int i = 0; i < 4; i++) { uint8_t t = h[0x58 + i]; h[0x58 + i] = h[0x5F - i]; h[0x5F - i] = t; }
}
uint32_t crc32(const uint8_t* p, uint32_t n) {   /* fn_800EC0A4: reflected CRC-32 */
    static uint32_t tab[256];
    if (!tab[1])
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t c = i;
            for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1)));
            tab[i] = c;
        }
    uint32_t c = 0xFFFFFFFFu;
    while (n--) c = tab[(c ^ *p++) & 0xFF] ^ (c >> 8);
    return ~c;
}
/* the system record at 0x70 (lbl_80331FB8, 0x48 bytes), copied with native stores by the slot
   writer fn_801E3CA8 and read the same way (fn_801E2620, fn_801DF960): u32 'SYSF', u32 version,
   u64 card serial, u16, 30 bytes, 4 x u32, 8 bytes. A record already in the wanted order stays: up to
   0.5.0 a deleted file's slot went to the card with this record in host order (see convert). */
void swapSys(uint8_t* h, bool toHost) {
    if ((toHost ? h32(h + 0x70) : rbe32(h + 0x70)) == 0x53595346 && (toHost ? h32(h + 0x74) : rbe32(h + 0x74)) == kVersion) return;
    auto rev = [](uint8_t* p, int n) {
        for (int i = 0; i < n / 2; i++) { uint8_t t = p[i]; p[i] = p[n - 1 - i]; p[n - 1 - i] = t; }
    };
    rev(h + 0x70, 4);
    rev(h + 0x74, 4);
    rev(h + 0x78, 8);
    rev(h + 0x80, 2);
    for (int i = 0; i < 4; i++) rev(h + 0xA0 + 4 * i, 4);
}
bool trace() {
    static const bool t = [] { const char* e = getenv("FE9_TRACE_CARD"); return e && *e && *e != '0'; }();
    return t;
}

// data: the transferred bytes, which are file bytes [offset, offset + length)
void convert(uint8_t* data, uint32_t offset, uint32_t length, bool toHost) {
    /* block 0 (banner, palette, 3 icons, palette: 0x1C00 bytes) ends with its CRC-32 stored
       twice as u32 at 0x1C00 / 0x1C04 with native stores (fn_800EA8F4 writes it, fn_800E378C's
       check compares it natively and rewrites block 0 on a mismatch): big-endian on the card */
    if (offset <= 0x1C00 && offset + length >= 0x1C08) {
        uint8_t* c = data + (0x1C00 - offset);
        if (memcmp(c, c + 4, 4) == 0)
            for (int k = 0; k < 8; k += 4) {
                uint8_t* p = c + k;
                uint8_t t = p[0]; p[0] = p[3]; p[3] = t;
                t = p[1]; p[1] = p[2]; p[2] = t;
            }
        if (trace()) fprintf(stderr, "fe9-card: block 0 CRC -> %s\n", toHost ? "host order" : "big-endian");
    }
    uint32_t first = (offset + kSlotAlign - 1) / kSlotAlign * kSlotAlign;
    for (uint32_t s = first; s + 0x70 <= offset + length; s += kSlotAlign) {
        uint8_t* h = data + (s - offset);
        bool be = rbe32(h + 0x40) == kMagic && rbe32(h + 0x44) == kVersion;
        bool host = h32(h + 0x40) == kMagic && h32(h + 0x44) == kVersion;
        if (toHost ? !be : !host) continue;
        /* the system record lies inside the CRC range [0x70, size): when the stored CRC matches,
           it is recomputed for the converted bytes (so the game's check and Dolphin's both pass);
           a CRC that did not match stays wrong; 0x12345678 = no CRC */
        uint32_t size = toHost ? rbe32(h + 0x4C) : h32(h + 0x4C);
        uint32_t crc = toHost ? rbe32(h + 0x50) : h32(h + 0x50);
        bool whole = size >= 0xB8 && size <= 0x6000 && s + size <= offset + length;
        bool crcOk = whole && crc != 0x12345678u && crc32(h + 0x70, size - 0x70) == crc;
        swapWords(h);
        /* also when only the slot's first 0x2000 bytes are written: deleting a file (fn_801E11AC) frees a
           slot that way, and the game takes the system record (game cleared, clear data) at its next
           start from the newest slot, freed ones too (fn_801E2620) */
        if (s + 0xB8 <= offset + length) swapSys(h, toHost);
        if (crcOk) {
            uint32_t c = crc32(h + 0x70, size - 0x70);
            if (!toHost) c = __builtin_bswap32(c);   /* the header is big-endian now */
            memcpy(h + 0x50, &c, 4);
        }
        if (trace())
            fprintf(stderr, "fe9-card: save slot at file offset 0x%05X: header -> %s (size 0x%X, CRC %08X)\n", s,
                    toHost ? "host order" : "big-endian", toHost ? h32(h + 0x4C) : rbe32(h + 0x4C),
                    toHost ? h32(h + 0x50) : rbe32(h + 0x50));
    }
}

}  // namespace

// dir: the file's 64-byte card directory entry (big-endian CARDDir)
extern "C" int fe9_save_is_game_file(const uint8_t* dir) {
    return memcmp(dir, "GFEE", 4) == 0 && memcmp(dir + 4, "01", 2) == 0;
}
extern "C" void fe9_save_to_host(uint8_t* data, uint32_t offset, uint32_t length) { convert(data, offset, length, true); }
extern "C" void fe9_save_to_card(uint8_t* data, uint32_t offset, uint32_t length) { convert(data, offset, length, false); }

#ifndef FE9_NO_SAVE_SELFTEST   // fe9_card_test: without the game there is nothing to run it on
// ---------------------------------------------------------------------------------------------
// FE9_SAVE_SELFTEST=FILE.gci: in fe9_host, once the game is up (armed with the audio test hooks
// at the first sndPushGroup, posted as an interrupt on the game CPU), run the game's own slot
// code on a Dolphin save: header conversion as on a card read, the game's slot check
// fn_801E4268 (magic, CRC-32 via fn_800EC1F8 / fn_800EC0A4) on every slot, the game's slot
// finisher fn_801E4194 (version, CRC recomputed and stored), conversion back as on a card
// write, and a byte compare with the file.
#include <pthread.h>
#include <unistd.h>
#include <vector>

#include "fe9/endian.h"

extern "C" void fe9_irq_post(void (*fn)(void*), void* arg);
extern "C" int32_t fn_801E4268(void* slot);
extern "C" int32_t fn_801E4194(void* slot);
extern "C" void fn_8014C1B8(void* state, void* stream);   // BMST read
extern "C" void fn_8014C39C(void* state, int32_t stream);  // BMST write
extern "C" void fn_8010FB7C(int32_t block, int32_t stream);  // "T" read
extern "C" void fn_8010FBA8(int32_t block, int32_t stream);  // "T" write

namespace {
alignas(32) uint8_t gSelfBuf[0x26000];   // host global: its window alias is a game address
std::vector<uint8_t> gSelfFile;

// stream object as the serializers see it: 32-bit start, 32-bit cursor, size, ...
alignas(32) uint32_t gInStream[8], gOutStream[8];
alignas(32) uint8_t gState[0x600], gOut[0x1000];
uint32_t be16at(const uint8_t* p) { return (uint32_t)p[0] << 8 | p[1]; }

// a section's raw-block conversion, through the game's own reader and writer: read the section
// bytes of a Dolphin save into a scratch object, write it back, compare; then print the
// converted fields for a plausibility check (counts and ids in range, cumulative values rising)
size_t sectionTrip(const char* name, const uint8_t* data, size_t len, void (*rd)(const uint8_t*), void (*wr)()) {
    memset(gState, 0, sizeof gState);
    memset(gOut, 0, sizeof gOut);   // fn_8017A480 (string) copies up to the NUL only
    gInStream[0] = gInStream[1] = fe9_c32(data);
    gOutStream[0] = gOutStream[1] = fe9_c32(gOut);
    rd(data);
    // cursors are 32-bit game addresses: count against the window aliases of the buffers
    size_t used = gInStream[1] - fe9_c32(data);
    wr();
    size_t out = gOutStream[1] - fe9_c32(gOut);
    bool same = used == len && out == len && memcmp(gOut, data, len) == 0;
    fprintf(stderr, "fe9-save:   %s: %zu bytes read (section %zu), %zu written, %s\n", name, used, len, out,
            same ? "identical" : "DIFFERENT");
    if (!same)
        for (size_t i = 0, shown = 0; i < len && shown < 6; i++)
            if (gOut[i] != data[i]) {
                fprintf(stderr, "fe9-save:     +0x%03zX: file %02X, written %02X\n", i, data[i], gOut[i]);
                shown++;
            }
    return same;
}

void payloadCheck(uint8_t* slot) {
    uint8_t* p = slot + 0x70;
    size_t n = h32(slot + 0x4C) - 0x70;
    auto find = [&](const char* tag, size_t from) -> long {
        for (size_t i = from; i + 4 <= n; i++)
            if (memcmp(p + i, tag, 4) == 0) return (long)i;
        return -1;
    };
    long bm = find("BMST", 0), md = find("MDST", 0), fw = find("FWEP", 0);
    if (bm < 0 || md < 0) return;
    const uint8_t* sec = p + bm + 4;
    bool ok = sectionTrip("BMST", sec, md - bm - 4,
        [](const uint8_t*) {
            fn_8014C1B8(gState, gInStream);
            // the reader leaves the cursor bytes 0x52/0x53; the game turns them into the floats
            // at 0x524/0x528 the writer takes (fn_8014CBD8), as here
            float x = (float)(int8_t)gState[0x52], y = (float)(int8_t)gState[0x53];
            memcpy(gState + 0x524, &x, 4);
            memcpy(gState + 0x528, &y, 4);
        },
        [] { fn_8014C39C(gState, (int32_t)fe9_c32(gOutStream)); });
    // sanity of the converted fields (host order now)
    uint16_t h[8];
    memcpy(h, gState, 16);
    int recs = 0, mono = 1, small = 1;
    uint32_t prev = 0;
    for (int i = 0; i < 40; i++) {
        const uint8_t* r = gState + 0x3C4 + 8 * i;
        uint16_t c; uint32_t v;
        memcpy(&c, r + 2, 2); memcpy(&v, r + 4, 4);
        if (!r[0] && !c && !v) continue;
        recs++;
        if (v < prev) mono = 0;
        if (c > 999 || r[0] > 0x40) small = 0;
        prev = v;
        // the record's bytes in the file are big-endian: the host value must match them
    }
    uint32_t bits[4];
    memcpy(bits, gState + 0x74, 16);
    fprintf(stderr, "fe9-save:   BMST fields: u16[8] %u %u %u %u %u %u %u %u; %d records (ids <= 0x40, counts < 1000: %s; "
            "values rising: %s); bitset 0x74 popcount %d\n", h[0], h[1], h[2], h[3], h[4], h[5], h[6], h[7], recs,
            small ? "yes" : "NO", mono ? "yes" : "no", __builtin_popcount(bits[0]) + __builtin_popcount(bits[1]) +
            __builtin_popcount(bits[2]) + __builtin_popcount(bits[3]));
    if (fw >= 0 && (size_t)fw + 4 + 0x480 + 4 + 0x204 <= n) {
        const uint8_t* t = p + fw + 4 + 0x480 + 4;   // FWEP block, then the next tag and "T"
        ok &= sectionTrip("T", t, 0x204,
            [](const uint8_t*) { fn_8010FB7C((int32_t)fe9_c32(gState), (int32_t)fe9_c32(gInStream)); },
            [] { fn_8010FBA8((int32_t)fe9_c32(gState), (int32_t)fe9_c32(gOutStream)); });
        uint32_t cnt;
        memcpy(&cnt, gState + 0x200, 4);
        fprintf(stderr, "fe9-save:   T fields: count %u (<= 64: %s)\n", cnt, cnt <= 64 ? "yes" : "NO");
    }
    fprintf(stderr, "fe9-save:   payload raw blocks %s\n", ok ? "OK" : "FAILED");
}

void selfTest(void*) {
    size_t n = gSelfFile.size() - 64;
    if (n > sizeof gSelfBuf) n = sizeof gSelfBuf;
    memcpy(gSelfBuf, gSelfFile.data() + 64, n);
    fe9_save_to_host(gSelfBuf, 0, (uint32_t)n);
    if (n >= 0x1C08)   /* block 0 CRC as the game checks it (fn_800E378C): native u32 at 0x1C00 */
        fprintf(stderr, "fe9-save: selftest block 0 CRC %08X, stored %08X: %s\n", crc32(gSelfBuf, 0x1C00), h32(gSelfBuf + 0x1C00),
                crc32(gSelfBuf, 0x1C00) == h32(gSelfBuf + 0x1C00) ? "OK" : "MISMATCH (the game rewrites block 0)");
    int slots = 0, pass = 0;
    for (size_t s = 0; s + 0x70 <= n; s += kSlotAlign) {
        uint8_t* b = gSelfBuf + s;
        if (h32(b + 0x40) != kMagic || h32(b + 0x44) != kVersion) continue;
        slots++;
        void* slot = fe9_p32(fe9_c32(b));
        int32_t ok = fn_801E4268(slot);
        uint32_t before = h32(b + 0x50);
        int32_t fin = b[0x60] == 1 ? -1 : fn_801E4194(slot);   // a flagged slot keeps its CRC word
        fprintf(stderr, "fe9-save: selftest slot @0x%05zX size 0x%X CRC %08X: fn_801E4268 -> %d%s, fn_801E4194 -> %d (CRC %08X%s)\n",
                s, h32(b + 0x4C), before, ok, b[0x60] == 1 ? " (flagged slot)" : "", fin, h32(b + 0x50),
                fin < 0 ? "" : h32(b + 0x50) == before ? ", same" : ", DIFFERENT");
        pass += ok == 1;
        if (b[0x60] != 1 && ok == 1) payloadCheck(b);
    }
    fe9_save_to_card(gSelfBuf, 0, (uint32_t)n);
    bool same = memcmp(gSelfBuf, gSelfFile.data() + 64, n) == 0;
    fprintf(stderr, "fe9-save: selftest %s: %d of %d slots pass the game's CRC check; round trip %s\n",
            pass >= slots - 1 && slots > 0 && same ? "OK" : "FAILED", pass, slots,
            same ? "byte-identical" : "DIFFERS");
}
}  // namespace

extern "C" void fe9_save_selftest_arm(void) {
    static bool armed = false;
    const char* f = getenv("FE9_SAVE_SELFTEST");
    if (armed || !f || !*f) return;
    armed = true;
    FILE* fp = fopen(f, "rb");
    if (!fp) {
        fprintf(stderr, "fe9-save: selftest: cannot open %s\n", f);
        return;
    }
    uint8_t tmp[65536];
    size_t r;
    while ((r = fread(tmp, 1, sizeof tmp, fp)) > 0) gSelfFile.insert(gSelfFile.end(), tmp, tmp + r);
    fclose(fp);
    if (gSelfFile.size() < 64 + 0x2000) return;
    fe9_irq_post(selfTest, nullptr);
}

// ---- raw payload blocks (see the header comment) ----
namespace {
void bs16(uint8_t* p) { uint8_t t = p[0]; p[0] = p[1]; p[1] = t; }
void bs32(uint8_t* p) { uint8_t t = p[0]; p[0] = p[3]; p[3] = t; t = p[1]; p[1] = p[2]; p[2] = t; }
}
// kind: 0 = BMST 0x00 (8 x u16), 1 = BMST 0x3C4 records, 2 = bitset (4 x u32), 3 = one u32,
// 4 = "T" block (u32 at 0x200). The swap is its own inverse: the same call converts game memory
// after a raw read and the stream copy after a raw write.
extern "C" void fe9_save_raw(void* block, int kind) {
    uint8_t* p = (uint8_t*)block;
    switch (kind) {
    case 0: for (int i = 0; i < 8; i++) bs16(p + 2 * i); break;
    case 1: for (int i = 0; i < 40; i++) { bs16(p + 8 * i + 2); bs32(p + 8 * i + 4); } break;
    case 2: for (int i = 0; i < 4; i++) bs32(p + 4 * i); break;
    case 3: bs32(p); break;
    case 4: bs32(p + 0x200); break;
    }
}
// the last `size` bytes a raw write put into the save stream (its 32-bit cursor word at +4)
extern "C" uint8_t* fe9_save_stream_tail(const void* stream, uint32_t size) {
    uint32_t cur;
    memcpy(&cur, (const uint8_t*)stream + 4, 4);
    return (uint8_t*)fe9_p32(cur) - size;
}

// ---- FE9_DUMP_UNITS=1 (pad_dol.cpp, checked at every PADRead on the game thread, printed when the
// set of units changed): the unit table the save loader
// fills (lbl_802B14E4, 0x9F x 0x280, fn_80016628 / fn_8003C830): person and class ids, the bytes
// 0x199..0x19F (level, experience, ...), and the five item slots (item id + uses), to check a
// loaded save by its decoded data ----
extern "C" int32_t fn_80037BD0(int32_t unit, uint8_t slot);
extern "C" void fe9_dump_units(void) {
    auto rd = [](uint32_t a) { uint32_t v; memcpy(&v, fe9_p32(a), 4); return v; };
    auto str = [](uint32_t a) { return a >= 0x80000000u && a < FE9_MEM1_HI ? (const char*)fe9_p32(a) : "-"; };
    static uint32_t lastSum = ~0u;
    uint32_t sum = 0;
    for (int i = 0; i < 0x9F; i++) sum = sum * 31 + rd(0x802B14E4u + 0x280u * i + 0x188);
    if (sum == lastSum) return;
    lastSum = sum;
    int n = 0;
    for (int i = 0; i < 0x9F; i++) {
        uint32_t u = 0x802B14E4u + 0x280u * i;
        uint32_t person = rd(u + 0x188), job = rd(u + 0x18C);
        if (!person) continue;
        n++;
        const uint8_t* b = (const uint8_t*)fe9_p32(u);
        fprintf(stderr, "fe9-units: %3d %-14s %-14s b199..19f", i, str(rd(person)), job ? str(rd(job)) : "-");
        for (int k = 0x199; k <= 0x19F; k++) fprintf(stderr, " %3u", b[k]);
        fprintf(stderr, " items");
        for (int k = 0; k < 5; k++) {
            uint32_t slot = (uint32_t)fn_80037BD0((int32_t)u, (uint8_t)k);
            if (!slot) continue;
            uint32_t item = rd(slot);
            const uint8_t* sb = (const uint8_t*)fe9_p32(slot);
            if (item)   /* +4 uses, +5 flags / forge index; the item's maximum uses (record +0x18) */
                fprintf(stderr, " %s(%u/%u,%02x)", str(rd(item)), sb[4], ((const uint8_t*)fe9_p32(item))[0x18], sb[5]);
        }
        fprintf(stderr, "\n");
    }
    fprintf(stderr, "fe9-units: %d units\n", n);
}
#endif
