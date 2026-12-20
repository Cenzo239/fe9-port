// MusyX sound data (.proj / .pool / .sdir) -> host byte order, at registration time.
// docs/port/P5_AUDIO.md, "In-game audio"; layouts from the MusyX 2.0 runtime (the open
// MusyX decomp used by GameCube decomp projects, e.g. doldecomp/ttyd libs/musyx,
// include/musyx/synthdata.h, seq.h, stream.h) and checked against PoR's three banks.
//
// MusyX (PoR's compiled C, fepor 0x80243F50..) reads these files with plain loads: u32
// offsets, u16 ids, macro steps as two u32 words decoded with shifts. The files are
// big-endian; the converters below swap every multi-byte field in place, once per buffer,
// before sndPushGroup (fn_80258D94) parses them. Sample data (.samp, DSP-ADPCM) stays
// big-endian: the AX HLE reads ARAM as the DSP does.
//
//  .proj  GROUP_DATA chain (0x28-byte headers: nextOff, id, type, macro/sample/curve/
//         keymap/layer list offsets, then fx.tableOff | song.{normpage, drumpage,
//         midiSetup}); the five id lists are u16 (0x8000|first, last ranges) ending at
//         0xFFFF; SFX groups (type 1): FX_DATA {u16 num, u16, FX_TAB[num] {u16 id, u16 macro,
//         6 bytes}}; song groups (type 0): PAGE[] {u16 macro, 4 bytes} up to index 0xFF,
//         MIDISETUP[] {u16 songId, u16, 16 x 5 bytes} up to songId 0xFFFF.
//  .pool  POOL_DATA {macroOff, curveOff, keymapOff, layerOff}; each section is a MEM_DATA
//         chain {u32 size, u16 id, u16, data} ending at size 0xFFFFFFFF: macros = u32 steps,
//         tables = ADSR (4 x u16; DLS form 0x14 bytes) or curves (bytes), keymaps = 128 x {u16 id, s8, u8, s16 prio, 2 bytes}, layers =
//         {u32 num, LAYER[num] {u16 id, 4 bytes, s16 prio, 4 bytes}}.
//  .sdir  SDIR_DATA[] (0x20 bytes: u16 id, u16 ref_cnt, u32 offset, u32 addr, SAMPLE_HEADER
//         {info, length (compType << 24), loopOffset, loopLength}, u32 extraData) ending at
//         id 0xFFFF; extraData (offset from the sdir) -> SNDADPCMinfo (0x28 bytes: u16, 2
//         bytes, s16 x 2, s16 coefs[16]) for compType 0/4/5 (+ DSPADPCMplusInfo blocks for 1).
//
// A buffer is converted once: the converted buffers are kept with a fingerprint of fields
// MusyX does not write at run time; the same address with other contents (the file was
// loaded again) is converted again. FE9_TRACE_MUSYX=1 logs each conversion.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <set>

#include "fe9/endian.h"

namespace {

inline uint16_t rbe16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }
inline uint32_t rbe32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
inline void sw16(uint8_t* p) { uint16_t v = rbe16(p); memcpy(p, &v, 2); }
inline void sw32(uint8_t* p) { uint32_t v = rbe32(p); memcpy(p, &v, 4); }
inline uint16_t h16(const uint8_t* p) { uint16_t v; memcpy(&v, p, 2); return v; }
inline uint32_t h32(const uint8_t* p) { uint32_t v; memcpy(&v, p, 4); return v; }

bool trace() {
    static const bool t = [] { const char* e = getenv("FE9_TRACE_MUSYX"); return e && *e && *e != '0'; }();
    return t;
}

const uint32_t kMaxFile = 16u << 20;  // sanity bound for offsets

// u16 id list (0x8000|first, last pairs or single ids) up to 0xFFFF, all swapped
void idList(uint8_t* base, uint32_t off, std::set<uint32_t>& done) {
    if (!done.insert(off).second) return;
    uint8_t* p = base + off;
    for (int n = 0; n < 0x10000; n++, p += 2) {
        uint16_t v = rbe16(p);
        sw16(p);
        if (v == 0xFFFF) return;
    }
}

void projToHost(uint8_t* b) {
    std::set<uint32_t> done;
    uint32_t o = 0;
    for (int g = 0; g < 4096; g++) {
        uint8_t* h = b + o;
        uint32_t next = rbe32(h);
        sw32(h);
        if (next == 0xFFFFFFFF) break;
        uint16_t type = rbe16(h + 6);
        sw16(h + 4);
        sw16(h + 6);
        for (int i = 0; i < 8; i++) sw32(h + 8 + 4 * i);
        for (int i = 0; i < 5; i++) idList(b, h32(h + 8 + 4 * i), done);
        if (type == 1) {
            uint32_t t = h32(h + 0x1C);
            if (t && done.insert(t).second) {
                uint8_t* fx = b + t;
                uint16_t num = rbe16(fx);
                sw16(fx);
                sw16(fx + 2);
                for (uint32_t i = 0; i < num; i++) {
                    sw16(fx + 4 + 10 * i);
                    sw16(fx + 4 + 10 * i + 2);
                }
            }
        } else {
            for (int k = 0; k < 2; k++) {  // normpage, drumpage: PAGE (6 bytes) up to index 0xFF
                uint32_t t = h32(h + 0x1C + 4 * k);
                if (!t || !done.insert(t).second) continue;
                for (uint8_t* pg = b + t;; pg += 6) {
                    sw16(pg);
                    if (pg[4] == 0xFF) break;
                }
            }
            // MIDISETUP (0x54 bytes) up to songId 0xFFFF; PoR's song group has no end
            // marker: its table runs to the next group header
            uint32_t t = h32(h + 0x24);
            if (t && done.insert(t).second)
                for (uint8_t* ms = b + t; next == 0xFFFFFFFF || ms + 0x54 <= b + next; ms += 0x54) {
                    uint16_t id = rbe16(ms);
                    sw16(ms);
                    if (id == 0xFFFF) break;
                    sw16(ms + 2);
                }
        }
        if (next > kMaxFile) break;
        o = next;
    }
}

void poolToHost(uint8_t* b) {
    uint32_t off[4];
    for (int i = 0; i < 4; i++) {
        off[i] = rbe32(b + 4 * i);
        sw32(b + 4 * i);
    }
    for (int s = 0; s < 4; s++) {
        if (!off[s]) continue;  // section absent (FindAudioResource then walks from offset 0)
        uint8_t* p = b + off[s];
        for (int n = 0; n < 0x10000; n++) {
            uint32_t size = rbe32(p);
            sw32(p);
            if (size == 0xFFFFFFFF || size < 8 || size > kMaxFile) break;
            sw16(p + 4);
            sw16(p + 6);
            uint8_t* d = p + 8;
            switch (s) {
            case 0:  // macro: MSTEP {u32, u32}
                for (uint32_t w = 0; w + 4 <= size - 8; w += 4) sw32(d + w);
                break;
            case 1:  // tables: ADSR (8 bytes: 4 x u16), DLS ADSR (0x14: s32 x 2, u16 x 2, s32 x 2),
                     // anything else a curve (bytes)
                if (size - 8 == 8) {
                    for (int k = 0; k < 8; k += 2) sw16(d + k);
                } else if (size - 8 == 0x14) {
                    sw32(d); sw32(d + 4); sw16(d + 8); sw16(d + 10); sw32(d + 12); sw32(d + 16);
                }
                break;
            case 2:  // keymap: 128 x KEYMAP (8 bytes)
                for (uint32_t k = 0; k + 8 <= size - 8; k += 8) {
                    sw16(d + k);
                    sw16(d + k + 4);
                }
                break;
            case 3: {  // layer: u32 num, LAYER[num] (12 bytes)
                uint32_t num = rbe32(d);
                sw32(d);
                for (uint32_t k = 0; k < num && 4 + 12 * (k + 1) <= size - 8; k++) {
                    sw16(d + 4 + 12 * k);
                    sw16(d + 4 + 12 * k + 6);
                }
                break;
            }
            }
            p += size;
        }
    }
}

void sdirToHost(uint8_t* b) {
    std::set<uint32_t> extra;
    uint8_t* e = b;
    for (int n = 0; n < 0x10000; n++, e += 0x20) {
        uint16_t id = rbe16(e);
        sw16(e);
        if (id == 0xFFFF) break;
        sw16(e + 2);
        for (int w = 4; w < 0x20; w += 4) sw32(e + w);
        uint32_t x = h32(e + 0x1C);
        uint32_t comp = h32(e + 0x10) >> 24;
        if (!x || x > kMaxFile || !extra.insert(x).second) continue;
        uint8_t* a = b + x;
        if (comp == 0 || comp == 4 || comp == 5 || comp == 1) {
            sw16(a);              // numCoef
            sw16(a + 4);          // loopY0
            sw16(a + 6);          // loopY1
            for (int c = 0; c < 16; c++) sw16(a + 8 + 2 * c);
            if (comp == 1) {      // DSPADPCMplusInfo: one 6-byte block per 14 samples
                uint32_t frames = ((h32(e + 0x10) & 0xFFFFFF) + 13) / 14;
                for (uint32_t k = 0; k < frames; k++) {
                    sw16(a + 0x28 + 6 * k);
                    sw16(a + 0x28 + 6 * k + 2);
                }
            }
        } else if (trace()) {
            fprintf(stderr, "fe9-musyx: sdir id %u: compType %u extra data left as is\n", id, comp);
        }
    }
}

// MusyX song (sequence "arrangement", the arrfile of sndSeqPlay): ARR header {tTab, pTab,
// tmTab, mTrack, info, loopPoint[1 or 16], tsTab} up to tTab (0x18, or 0x58 for songs with
// sections, info & 0x80000000); 64 track offsets; tracks of TENTRY (12 bytes: u32 time, 4
// bytes, u16 pattern, u16 loop index) up to pattern 0xFFFF / 0xFFFE (loop); patterns
// {u32 headerLen, pitchBend, modulation} + note data (u16 time, key, velocity, [u16 length];
// 4-byte entries when key & 0x80 or key | velocity == 0) up to key = velocity = 0xFF;
// mTrack {u32 time, u32 bpm} up to time 0xFFFFFFFF. tmTab / tsTab and the pitch-bend /
// modulation streams are bytes.
void songToHost(uint8_t* s) {
    uint32_t tT = rbe32(s);
    if (tT < 0x18 || tT > 0x58 || (tT & 3)) return;
    for (uint32_t o = 0; o < tT; o += 4) sw32(s + o);
    uint32_t pT = h32(s + 4), mT = h32(s + 12);
    int maxPat = -1;
    std::set<uint32_t> done;
    for (int t = 0; t < 64; t++) {
        sw32(s + tT + 4 * t);
        uint32_t to = h32(s + tT + 4 * t);
        if (!to || to > kMaxFile || !done.insert(to).second) continue;
        for (uint8_t* e = s + to;; e += 12) {
            uint16_t pat = rbe16(e + 8);
            sw32(e);
            sw16(e + 8);
            if (pat == 0xFFFF) break;
            if (pat == 0xFFFE) { sw16(e + 10); break; }
            if (pat > maxPat) maxPat = pat;
        }
    }
    for (int p = 0; p <= maxPat; p++) {
        sw32(s + pT + 4 * p);
        uint32_t po = h32(s + pT + 4 * p);
        if (!po || po > kMaxFile || !done.insert(po).second) continue;
        uint8_t* P = s + po;
        for (int w = 0; w < 12; w += 4) sw32(P + w);
        for (uint8_t* q = P + 12;; ) {
            uint8_t key = q[2], vel = q[3];
            sw16(q);
            if (key == 0xFF && vel == 0xFF) break;
            if ((key & 0x80) || (key | vel) == 0) q += 4;
            else { sw16(q + 4); q += 6; }
        }
    }
    if (mT && mT < kMaxFile)
        for (uint8_t* m = s + mT;; m += 8) {
            uint32_t time = rbe32(m);
            sw32(m);
            if (time == 0xFFFFFFFF) break;
            sw32(m + 4);
        }
}

// fingerprints over fields MusyX does not write at run time
uint64_t fpProj(const uint8_t* b) { uint64_t f = 0; memcpy(&f, b + 8, 8); return f ^ (uint64_t)h32(b + 0x10) << 7; }
uint64_t fpPool(const uint8_t* b) { uint64_t f = 0; memcpy(&f, b, 8); return f ^ (uint64_t)h32(b + 8) << 3 ^ (uint64_t)h32(b + 12) << 11; }
uint64_t fpSdir(const uint8_t* b) { uint64_t f = 0; memcpy(&f, b + 0xC, 8); return f ^ (uint64_t)h32(b + 0x14) << 5 ^ (uint64_t)h32(b + 0x1C) << 13; }

std::mutex gLock;
std::map<uintptr_t, uint64_t> gDone[3];

void once(int kind, uint8_t* b) {
    if (!b) return;
    static uint64_t (*const fp[3])(const uint8_t*) = {fpProj, fpPool, fpSdir};
    static void (*const conv[3])(uint8_t*) = {projToHost, poolToHost, sdirToHost};
    static const char* const name[3] = {"proj", "pool", "sdir"};
    std::lock_guard<std::mutex> l(gLock);
    auto it = gDone[kind].find((uintptr_t)b);
    if (it != gDone[kind].end() && it->second == fp[kind](b)) return;
    conv[kind](b);
    gDone[kind][(uintptr_t)b] = fp[kind](b);
    if (trace()) fprintf(stderr, "fe9-musyx: %s at %08x -> host order\n", name[kind], fe9_c32(b));
}

uint8_t* norm(uintptr_t v) {
    if (!v) return nullptr;
    // a 32-bit game address, zero- or sign-extended (s32 parameters, m2c drafts), or a full
    // host pointer
    uint32_t hi = (uint32_t)(v >> 32);
    if (hi == 0 || hi == 0xFFFFFFFFu) return (uint8_t*)fe9_p32((uint32_t)v);
    return (uint8_t*)v;
}

}  // namespace

// fn_80258D94 (sndPushGroup) under TARGET_PC: the three buffers it is about to parse.
// Arguments as integers: the game passes the sdir / pool as s32 window addresses.
extern "C" void fe9_snd_test_arm(void);
extern "C" void fe9_musyx_group_to_host(uintptr_t proj, uintptr_t sdir, uintptr_t pool) {
    if (trace()) fprintf(stderr, "fe9-musyx: push group proj %lx sdir %lx pool %lx\n", (unsigned long)proj, (unsigned long)sdir, (unsigned long)pool);
    once(0, norm(proj));
    once(1, norm(pool));
    once(2, norm(sdir));
    fe9_snd_test_arm();
}

// fn_800B2928 under TARGET_PC: the game's song library (Sound/gcfesnd.slib, right after
// loading): entries {u32 length, 0x1C bytes 0xFF, MusyX song} up to length 0xFFFFFFFF.
extern "C" void fe9_musyx_slib_to_host(uintptr_t slib) {
    uint8_t* b = norm(slib);
    if (!b) return;
    int n = 0;
    for (uint8_t* e = b; n < 4096; n++) {
        uint32_t len = rbe32(e);
        sw32(e);
        if (len == 0xFFFFFFFF || len < 0x20 || len > kMaxFile) break;
        songToHost(e + 0x20);
        e += len;
    }
    if (trace()) fprintf(stderr, "fe9-musyx: song library at %08x: %d songs -> host order\n", fe9_c32(b), n);
}

// The game's cue tables, Sound/gcfesnd.bin: an IS container (labels ENVTable, REVTable,
// SFXTable), converted through the per-label container hook (fe9/isbin.h, called by fn_8003F87C
// after it has put the header, relocations and pointer words in host order):
//   cue records from data offset 0 (walked by fn_80146F0C, registered by name; not labelled):
//     {ptr name; u8 next, flags, vol, pan; u32 id (song: group << 16 | song << 8 | list index;
//     stream / SFX id)}, 20-byte form (flags & 4 == 0): 4 bytes, s16 +0x10, u16 +0x12; up to
//     next == 0;
//   ENVTable {u32 n; n x {ptr name, ptr cue, 8 bytes}} (fn_80145F58), REVTable {u32 n; n x
//     {ptr name, 4 bytes}} (fn_80145EBC), SFXTable {u32 n; n x {s32 id, ptr name}} (sorted,
//     fn_80146B10).
#include "fe9/isbin.h"
namespace {
void cueRecords(Fe9IsCtx& c) {
    for (uint32_t o = 0, n = 0; o + 12 <= c.size && n < 100000; n++) {
        uint8_t next = c.data[o + 4];
        if (next == 0) break;
        fe9_isbin_conv(c, o, next >= 0x14 && !(c.data[o + 5] & 4) ? "p b4 w b4 h2" : "p b4 w");
        o += next;
    }
}
void envTable(Fe9IsCtx& c, uint32_t off) {
    cueRecords(c);   // the records precede the tables; converted with the first table
    fe9_isbin_conv(c, off, "w");
}
void revTable(Fe9IsCtx& c, uint32_t off) { fe9_isbin_conv(c, off, "w"); }
void sfxTable(Fe9IsCtx& c, uint32_t off) {
    fe9_isbin_conv(c, off, "w");
    uint32_t n;
    memcpy(&n, c.data + off, 4);
    for (uint32_t i = 0; i < n && off + 4 + 8 * (i + 1) <= c.size; i++) fe9_isbin_conv(c, off + 4 + 8 * i, "w p");
    if (trace()) fprintf(stderr, "fe9-musyx: cue tables (gcfesnd.bin): SFXTable %u entries -> host order\n", n);
}
const bool gEnvReg = fe9_isbin_register("ENVTable$", envTable);
const bool gRevReg = fe9_isbin_register("REVTable$", revTable);
const bool gSfxReg = fe9_isbin_register("SFXTable$", sfxTable);
}  // namespace

// fn_800AFF28 (BGM stream start) under TARGET_PC: the 0x100-byte .stm header the streamer
// read from the disc (big-endian): {u8 format (2 = DSP-ADPCM), u8, u16 rate, u32 channels,
// u32 x 6 (sizes, loop points)}, then one standard DSP-ADPCM channel header per channel at
// 0x40 and 0xA0 (u32 samples, nibbles, rate; u16 loop flag, format; u32 loop start, end,
// current; s16 coefs[16]; u16 gain, ps, yn1, yn2, loop ps, loop yn1, loop yn2). Converted once:
// a header still in disc order has a known sample rate in bytes 2..3.
extern "C" void fe9_stm_header_to_host(uintptr_t hdr) {
    uint8_t* b = norm(hdr);
    if (!b) return;
    uint16_t rate = rbe16(b + 2);
    if (rate != 32000 && rate != 48000 && rate != 44100 && rate != 22050 && rate != 16000) return;
    sw16(b + 2);
    for (int o = 4; o < 0x20; o += 4) sw32(b + o);
    for (int ch = 0; ch < 2; ch++) {
        uint8_t* c = b + 0x40 + 0x60 * ch;
        for (int o = 0; o < 0x0C; o += 4) sw32(c + o);
        sw16(c + 0x0C); sw16(c + 0x0E);
        for (int o = 0x10; o < 0x1C; o += 4) sw32(c + o);
        for (int o = 0x1C; o < 0x4A; o += 2) sw16(c + o);
    }
    if (trace()) fprintf(stderr, "fe9-musyx: stream header at %08x (rate %u) -> host order\n", fe9_c32(b), rate);
}
