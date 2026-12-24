/* formats.cpp: big-endian disc file formats turned into host byte order in place, for the
 * game code that reads their header words natively (P3/P6). Each conversion runs once per
 * loaded file: it recognises the big-endian form of the file's magic and leaves a file that
 * is already converted (or relocated) alone. Called from TARGET_PC blocks in the game
 * sources (declarations in fe9/endian.h).
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <mutex>
#include <unordered_set>
#include <vector>

#include "fe9/endian.h"
#include "fe9/isbin.h"

extern "C" {
/* TPL texture palette file (magic 0x0020AF30, relocated by the game to 0x0020AF31): header,
   image table, image and palette headers. Pixel and palette data stay big-endian (GX
   texture formats). Used by both TPL loaders (fn_8006EDE8, fn_8006EEFC). */
void fe9_tpl_to_host(void* file) {
    uint8_t* b = (uint8_t*)file;
    if (!b || fe9_ld32(b) != 0x0020AF30u) return;
    uint32_t n = fe9_ld32(b + 4), tab = fe9_ld32(b + 8);
    *(uint32_t*)b = 0x0020AF30u;
    *(uint32_t*)(b + 4) = n;
    *(uint32_t*)(b + 8) = tab;
    std::unordered_set<uint32_t> done;   /* images may share a header: convert it once */
    for (uint32_t q = 0; q < n; q++) {
        for (uint32_t e = 0; e < 2; e++) {
            uint8_t* ent = b + tab + q * 8 + e * 4;
            uint32_t off = fe9_ld32(ent);
            *(uint32_t*)ent = off;
            if (!off || !done.insert(off).second) continue;
            if (e == 0 && b[off + 0x23] == 0) {          /* image header */
                *(uint16_t*)(b + off) = fe9_ld16(b + off);
                *(uint16_t*)(b + off + 2) = fe9_ld16(b + off + 2);
                for (uint32_t w = 4; w <= 0x1C; w += 4) *(uint32_t*)(b + off + w) = fe9_ld32(b + off + w);
            } else if (e == 1 && b[off + 2] == 0) {      /* palette header */
                *(uint16_t*)(b + off) = fe9_ld16(b + off);
                *(uint32_t*)(b + off + 4) = fe9_ld32(b + off + 4);
                *(uint32_t*)(b + off + 8) = fe9_ld32(b + off + 8);
            }
        }
    }
}

/* Font file (Fonts/system.cms after decompression, loader fn_80104D90): header u16 fields 0x08,
   0x0A, 0x0C, 0x10, 0x12, 0x22, u32 0x14 (glyph cell size) and 0x24 (glyph data offset);
   glyph table from 0x22 to 0x24, 16-byte entries {u16 code, u16 cell, u16 w, u16 h, ...,
   s8 advance at +0x0C} sorted by code. Glyph cells stay as they are (texture data). The
   file has no spare marker, so the converted files are remembered here. */
void fe9_font_to_host(void* file) {
    static void* done[16];
    uint8_t* b = (uint8_t*)file;
    if (!b) return;
    for (void* d : done)
        if (d == file) return;
    for (void*& d : done)
        if (!d) { d = file; break; }
    /* + texture format (0x18) and sheet width / height (0x1E, 0x20: the text renderers
       fn_8000E7FC / fn_80008C24 scale the texture matrix and build the texture object) */
    static const unsigned h16[] = {0x08, 0x0A, 0x0C, 0x10, 0x12, 0x18, 0x1A, 0x1C, 0x1E, 0x20, 0x22};
    for (unsigned o : h16) *(uint16_t*)(b + o) = fe9_ld16(b + o);
    *(uint32_t*)(b + 0x14) = fe9_ld32(b + 0x14);
    *(uint32_t*)(b + 0x24) = fe9_ld32(b + 0x24);
    uint32_t off = *(uint16_t*)(b + 0x22), end = *(uint32_t*)(b + 0x24);
    for (uint32_t e = off; e + 16 <= end; e += 16)
        for (unsigned w = 0; w < 8; w += 2) *(uint16_t*)(b + e + w) = fe9_ld16(b + e + w);
}

/* "pack" archive (system.cmp & co. after LZ10 decompression; registered by fn_8005D9A8, which
   relocates the entry offsets in place right after this, once per load): "pack", u16 count,
   u16, then count entries {u32, u32 name offset, u32 data offset, u32 size}. The member
   files keep their own (big-endian) formats. */
void fe9_pack_to_host(void* pack) {
    uint8_t* b = (uint8_t*)pack;
    if (!b || b[0] != 'p' || b[1] != 'a' || b[2] != 'c' || b[3] != 'k') return;
    uint16_t n = fe9_ld16(b + 4);
    *(uint16_t*)(b + 4) = n;
    *(uint16_t*)(b + 6) = fe9_ld16(b + 6);
    for (uint32_t i = 0; i < n; i++)
        for (uint32_t w = 0; w < 16; w += 4) *(uint32_t*)(b + 8 + i * 16 + w) = fe9_ld32(b + 8 + i * 16 + w);
}
}

/* ---- IS relocatable containers: record fields by label (layout table) ----------------------

   fn_8003F87C turns the container header, the relocation table, the label table and every
   relocated pointer word into host order before the first relocation, then calls this. The
   other record fields are still big-endian. Game code that reads them natively gets a
   converter here: the label's prefix picks a record walker, the walker converts each record
   with a layout string, and words in the relocation table (pointers, already host order) are
   never touched, even when a layout string covers them. Labels without an entry (FE8Data
   tables, messages: their readers use big-endian views) stay as they are.

   Layout string: 'b' byte, 'h' 16-bit, 'w' 32-bit (integer or float), 'p' pointer word
   (skipped), 'x' 4 bytes left alone; a decimal count after a letter repeats it. */
using IsCtx = Fe9IsCtx;
bool fe9_isbin_is_ptr(const IsCtx& c, uint32_t off) {
    uint32_t w = off >> 2;
    return off < c.size && (c.ptrbit[w >> 3] >> (w & 7) & 1);
}
bool fe9_isbin_take(IsCtx& c, uint32_t off) {
    uint32_t h = off >> 1;
    if (c.done[h >> 3] >> (h & 7) & 1) return false;
    c.done[h >> 3] |= (uint8_t)(1u << (h & 7));
    return true;
}
uint32_t fe9_isbin_conv(IsCtx& c, uint32_t off, const char* spec) {
    uint32_t o = off;
    for (const char* s = spec; *s;) {
        char k = *s++;
        uint32_t n = 0;
        while (*s >= '0' && *s <= '9') n = n * 10 + (uint32_t)(*s++ - '0');
        if (!n) n = 1;
        for (; n; n--) {
            switch (k) {
            case 'b': o += 1; break;
            case 'h':
                if (o + 2 <= c.size && !(o & 1) && !fe9_isbin_is_ptr(c, o & ~3u) && fe9_isbin_take(c, o))
                    *(uint16_t*)(c.data + o) = fe9_ld16(c.data + o);
                o += 2;
                break;
            case 'w':
                if (o + 4 <= c.size && !(o & 3) && !fe9_isbin_is_ptr(c, o) && fe9_isbin_take(c, o)) {
                    fe9_isbin_take(c, o + 2);
                    *(uint32_t*)(c.data + o) = fe9_ld32(c.data + o);
                }
                o += 4;
                break;
            case 'p': case 'x': o += 4; break;
            default: break;
            }
        }
    }
    return o - off;
}
uint32_t fe9_isbin_ptr(const IsCtx& c, uint32_t off) {
    if (off + 4 > c.size || !fe9_isbin_is_ptr(c, off)) return ~0u;
    uint32_t v = *(const uint32_t*)(c.data + off);
    return v < c.size ? v : ~0u;
}

namespace {
bool is_ptr(const IsCtx& c, uint32_t off) { return fe9_isbin_is_ptr(c, off); }
bool take(IsCtx& c, uint32_t off) { return fe9_isbin_take(c, off); }
uint32_t conv(IsCtx& c, uint32_t off, const char* spec) { return fe9_isbin_conv(c, off, spec); }
uint32_t ptr_at(const IsCtx& c, uint32_t off) { return fe9_isbin_ptr(c, off); }

/* RID_* (s/rect.bin, window/Rect*.bin, ending/RectFinale*.bin): image / text layouts drawn by
   fn_80109F88 & co. Header {ptr name, u8 count, u8 mode, u16 ?, f32 time, u8 alpha, u8, u8 kind,
   u8, u32, ptr element[count]}. Elements start with {u8 type, u8 size, u8, u8, vptr slot} and
   are C++ objects over the file data (vtables lbl_8028F5E4 & co. by type). */
void rid_record(IsCtx& c, uint32_t off) {
    static const char* const elem[7] = {
        0,
        "b4 x p x b4 h4 h4",          /* 1 sprite (fn_8010ABC0 / fn_8010A998): TPL path, tex slot,
                                         flags, rect s16 x0 y0 x1 y1, UV u16 u0 v0 u1 v1 */
        "b4 x p p p h5 b8",           /* 2 window (fn_8011DB48, Cfg) */
        "b4 x p h2 b8",               /* 3 text label (fn_8010A53C): message label, s16 x y, flags */
        0,                            /* 4 list: count + 8-byte entries, below */
        "b4 x h4 b16",                /* 5 colour rect (fn_8010A330): s16 rect, 4 RGBA */
        "b4 x p x b4 h4 h4 b16",      /* 6 gradient sprite (fn_8010A704) */
    };
    if (off + 0x14 > c.size || !take(c, off + 4)) return;   /* header once (+4 halfword) */
    uint8_t n = c.data[off + 4];
    conv(c, off + 6, "h w b4 w");
    for (uint32_t i = 0; i < n; i++) {
        uint32_t e = ptr_at(c, off + 0x14 + 4 * i);
        if (e == ~0u || e + 8 > c.size) continue;
        uint8_t t = c.data[e];
        if (t == 4) {
            if (!take(c, e + 8)) continue;
            uint16_t cnt = fe9_ld16(c.data + e + 8);
            *(uint16_t*)(c.data + e + 8) = cnt;
            for (uint32_t j = 0; j < cnt && e + 0x12 + 8 * j <= c.size; j++)
                conv(c, e + 0xA + 8 * j, "h2 b4");   /* {s16, s16, u8 kind, u8, u8, u8} */
        } else if (t < 7 && elem[t]) {
            conv(c, e, elem[t]);
        }
    }
}

/* TUT_DATA (tut_data*.bin): u32 count, then count entries of 0x18 bytes (12 bytes, 3 message
   pointers): fn_8014D698 reads the count natively */
void tut_data(IsCtx& c, uint32_t off) { conv(c, off, "w"); }

struct LabelFormat {
    const char* prefix;   /* label prefix, or the whole label when it ends with '$' */
    Fe9IsWalker walk;
};
std::vector<LabelFormat>& formats() {
    static std::vector<LabelFormat> v = {
        {"RID_", rid_record},
        {"TUT_DATA$", tut_data},
    };
    return v;
}
std::mutex gFormatsMu;
/* labels whose record is one fixed layout (read natively by the game; fields that the game
   reads with its big-endian stream readers fn_8001B84C & co. stay big-endian: 'x' / 'b') */
struct LabelSpec {
    const char* label;   /* whole label */
    const char* spec;
};
const LabelSpec kLabelSpecs[] = {
    {"mapcapacity", "h4"},   /* zmap map.bin, fn_80041514: s16 x4 native, then f32 via fn_8001B84C */
    {"mapextra", "b8 w"},    /* fn_80041514: 8 bytes, s32 native */
    {"mapcapacityB", "h4"},  /* fn_80041514 case 1 (battle-field map) */
    {"mapextraB", "b8 w"},
    {"maplink", "h"},        /* fn_80045604: s16 count, then {s8 x, s8 y, u8 v} triplets */
    {"maplinkAt", "h"},
    {"maplinkAbs", "h"},
    /* '*': the layout repeats up to the next label (or the end of the data) */
    {"uniquepanel", "*h4 p"},       /* fn_80044450: 0xC-byte panels {s16 x4, ptr} */
    {"uniquepanelBase", "*h4 p"},
    {"uniquepanelRoof", "*h4 p"},
    {"panelindex", "*h"},           /* fn_80044450: u16 panel numbers per tile */
    {"panelindexBase", "*h"},
    {"panelindexRoof", "*h"},
};
void gs_model(IsCtx& c, uint32_t h);   /* below: .gs models */
bool label_is(const char* name, const char* pat) {
    size_t n = strlen(pat);
    if (n && pat[n - 1] == '$') return strlen(name) == n - 1 && !strncmp(name, pat, n - 1);
    return !strncmp(name, pat, n);
}
} // namespace

/* pointer-word maps of the loaded containers, for the game's byte-stream readers
   (fn_8001B894 & co.: a relocated pointer word is host order, other words big-endian) */
namespace {
struct PtrMap {
    uint32_t base, size;
    std::vector<uint8_t> bits;
};
std::vector<PtrMap> gPtrMaps;
std::mutex gPtrMu;
void remember_ptrs(uint32_t base, uint32_t size, const uint8_t* bits, uint32_t n) {
    std::lock_guard<std::mutex> g(gPtrMu);
    for (size_t i = 0; i < gPtrMaps.size();) {   /* a new file over an old one: forget it */
        PtrMap& m = gPtrMaps[i];
        if (m.base < base + size && base < m.base + m.size) {
            gPtrMaps[i] = std::move(gPtrMaps.back());
            gPtrMaps.pop_back();
        } else {
            i++;
        }
    }
    gPtrMaps.push_back({base, size, std::vector<uint8_t>(bits, bits + n)});
}
} // namespace

extern "C" int fe9_isbin_word_is_ptr(const void* p) {
    uintptr_t d = (uintptr_t)p - fe9_win;
    if (d >= 0x100000000ull) return 0;
    uint32_t a = (uint32_t)d;
    std::lock_guard<std::mutex> g(gPtrMu);
    for (const PtrMap& m : gPtrMaps)
        if (a - m.base < m.size) {
            uint32_t w = (a - m.base) >> 2;
            return !((a - m.base) & 3) && (m.bits[w >> 3] >> (w & 7) & 1);
        }
    return 0;
}

bool fe9_isbin_register(const char* pattern, Fe9IsWalker walk) {
    std::lock_guard<std::mutex> g(gFormatsMu);
    formats().push_back({pattern, walk});
    return true;
}

extern "C" void fe9_isbin_to_host(void* file) {
    uint8_t* o = (uint8_t*)file;
    if (!o) return;
    std::lock_guard<std::mutex> g(gFormatsMu);
    uint32_t dsize = *(uint32_t*)(o + 4) & ~3u, nrel = *(uint32_t*)(o + 8);
    uint32_t nlab = *(uint32_t*)(o + 0xC) + *(uint32_t*)(o + 0x10);
    const uint32_t* rel = (const uint32_t*)(o + 0x20 + dsize);
    const uint32_t* lab = rel + nrel;
    const char* names = (const char*)(lab + 2 * nlab);
    uint32_t gsv = dsize >= 0x64 ? fe9_ld32(o + 0x24) : 0;
    /* 0x20031201: older models with the same header layout (etc/curb.gs, the map cursor) */
    bool gs = gsv == 0x20040723u || gsv == 0x20031201u;
    uint32_t words = (dsize + 3) / 4;
    uint8_t* bits = (uint8_t*)calloc((words + 7) / 8 + (2 * words + 7) / 8 + 2, 1);
    if (!bits) return;
    IsCtx c{o + 0x20, dsize, bits, bits + (words + 7) / 8 + 1};
    for (uint32_t i = 0; i < nrel; i++) {
        uint32_t w = (rel[i] & ~3u) >> 2;
        if (w < words) bits[w >> 3] |= (uint8_t)(1u << (w & 7));
    }
    remember_ptrs(fe9_c32(o + 0x20), dsize, bits, (words + 7) / 8);
    if (gs) gs_model(c, 0);
    for (uint32_t i = 0; i < nlab; i++) {
        const char* nm = names + lab[2 * i + 1];
        for (const LabelFormat& f : formats())
            if (label_is(nm, f.prefix)) { f.walk(c, lab[2 * i]); break; }
        for (const LabelSpec& f : kLabelSpecs) {
            if (strcmp(nm, f.label)) continue;
            uint32_t off = lab[2 * i];
            if (f.spec[0] != '*') { conv(c, off, f.spec); break; }
            uint32_t end = dsize;   /* the next label */
            for (uint32_t j = 0; j < nlab; j++)
                if (lab[2 * j] > off && lab[2 * j] < end) end = lab[2 * j];
            for (uint32_t o2 = off, n; o2 < end; o2 += n)
                if (!(n = conv(c, o2, f.spec + 1))) break;
            break;
        }
    }
    free(bits);
}

/* ---- 3D models (formats as in RD: RD docs/formats/graphics.md sections 3-5, RD port
   port/rvl-extra/fmt_gs.cpp; PoR's files carry the version stamps 0x20040723 and 0x20031201) ---------- */
namespace {
void sw32(uint8_t* p) { uint32_t v = fe9_ld32(p); __builtin_memcpy(p, &v, 4); }
void sw16(uint8_t* p) { uint8_t t = p[0]; p[0] = p[1]; p[1] = t; }
void sw32s(uint8_t* p, int n) { for (int i = 0; i < n; i++) sw32(p + 4 * i); }
void sw16s(uint8_t* p, int n) { for (int i = 0; i < n; i++) sw16(p + 2 * i); }

/* .gs model inside its IS container (fn_8006CCBC: fn_8003F87C, then the game relocates the
   envelope block at +0x48 and scales the material colours): header (0x64), envelope header,
   materials (0x20) with texture layers (0x1C), groups (0x24), meshes (0x20, three linked lists
   from +0x3C/+0x40/+0x44). Pointer words are host order already (relocation table); vertex
   arrays, display lists and matrix palettes stay big-endian (GX reads them as on the console);
   the envelope batches too (CPU skinning reads them big-endian, fn_8006D378). */
void gs_model(IsCtx& c, uint32_t h) {
    if (h + 0x64 > c.size || !take(c, h + 4)) return;
    uint8_t* b = c.data;
    uint16_t nMat = fe9_ld16(b + h + 0x54), nGrp = fe9_ld16(b + h + 0x56);
    uint32_t mats = ptr_at(c, h + 0x34), grps = ptr_at(c, h + 0x38), env = ptr_at(c, h + 0x48);
    uint32_t lists[3] = {ptr_at(c, h + 0x3C), ptr_at(c, h + 0x40), ptr_at(c, h + 0x44)};
    *(uint32_t*)(b + h + 4) = fe9_ld32(b + h + 4);   /* (taken above: the version word) */
    conv(c, h, "w3 w6 w10 h8 x w");
    if (env != ~0u) conv(c, env, "w2 h2");
    for (uint32_t i = 0; i < nMat && mats != ~0u; i++) {
        uint32_t m = mats + 0x20 * i;
        if (m + 0x20 > c.size) break;
        uint8_t nLay = b[m + 6];
        uint32_t lay = ptr_at(c, m + 0x14);
        conv(c, m, "w h b14 w3");
        for (uint32_t j = 0; j < nLay && lay != ~0u && lay + 0x1C * (j + 1) <= c.size; j++)
            conv(c, lay + 0x1C * j, "h b2 h b2 w5");
    }
    for (uint32_t i = 0; i < nGrp && grps != ~0u && grps + 0x24 * (i + 1) <= c.size; i++)
        conv(c, grps + 0x24 * i, "w7 h2 w");
    for (uint32_t l : lists)
        for (uint32_t m = l, n = 0; m != ~0u && m + 0x20 <= c.size && n < 100000; n++) {
            uint32_t next = ptr_at(c, m + 4);
            if (!take(c, m + 8)) break;   /* seen (lists may share meshes) */
            *(uint16_t*)(b + m + 8) = fe9_ld16(b + m + 8);
            conv(c, m, "w2 b2 h3 w4");
            m = next;
        }
}
} // namespace

/* `.g` node hierarchy (RD graphics.md 3): header {flags, strtab_off, node_count, nodes_off}
   and 0xF4-byte nodes, all 32-bit fields. Called from fn_80065F48 before the game relocates
   the file (nodes_off is 0x10 in the file, an address after the relocation). */
extern "C" void fe9_g_to_host(void* g) {
    uint8_t* h = (uint8_t*)g;
    if (!h || fe9_ld32(h + 0x0C) != 0x10) return;
    uint32_t n = fe9_ld32(h + 8);
    sw32s(h, 4);
    sw32s(h + 0x10, (int)(n * (0xF4 / 4)));
    /* node +0xEC: two halfwords (s16 index written by fn_80065F48, u16 rotation order read
       by fn_80062920 / fn_800656C8), not one word */
    for (uint32_t i = 0; i < n; i++) {
        uint8_t* w = h + 0x10 + 0xF4 * i + 0xEC;
        sw32(w);
        sw16(w);
        sw16(w + 2);
    }
}

/* `.ga` sub-blocks (fixed slots at header+0: 0 node visibility, 1..7 curve sets, 8 particle
   emitters; RD's convertBlock types 0, 6..0xF and 0xD): {u16 n, u16, u32 self, u16 off[n]}
   and key sets {u16 n, u16 node | interp, {u16 frame, s16 value}[n]}. */
namespace {
void ga_block(int slot, uint8_t* b, uint32_t room) {
    if (slot == 8) {   /* particles: see ga_particles (needs the file base) */
        return;
    }
    uint16_t n = fe9_ld16(b);
    if (8 + 2u * n > room) return;
    /* a key set ends before the next one starts (the room of the last set is the block's);
       sets that would run into the next are not this layout: left alone (bmap01 unit .ga
       slot 0 has sets 6 bytes apart with larger counts: converting them swapped the
       halfwords of the model that follows the file) */
    std::vector<uint16_t> offs;
    for (int i = 0; i < n; i++) {
        uint16_t o = fe9_ld16(b + 8 + 2 * i);
        if (o != 0xFFFF) offs.push_back(o);
    }
    std::sort(offs.begin(), offs.end());
    sw16s(b, 2);
    std::unordered_set<uint16_t> done;
    for (int i = 0; i < n; i++) {
        uint16_t off = fe9_ld16(b + 8 + 2 * i);
        sw16(b + 8 + 2 * i);
        if (off == 0xFFFF || off + 4u > room || !done.insert(off).second) continue;
        uint8_t* k = b + off;
        uint16_t cnt = fe9_ld16(k);
        uint32_t end = room;
        auto nx = std::upper_bound(offs.begin(), offs.end(), off);
        if (nx != offs.end()) end = *nx;
        if (getenv("FE9_TRACE_GA")) fprintf(stderr, "fe9-ga:     set %d off %x cnt %u end %x\n", i, off, cnt, end);
        if (slot == 0) {
            /* slot 0 = animation event keys {u16 frame, u16 n, u16 id[n]} (fn_800651FC copies
               the ids of the keys between two frames; the map battle waits for event 2 = the
               hit, port-late): left big-endian, no event ever fired and the attack looped */
            uint16_t ne = fe9_ld16(k + 2);
            if (off + 4u + 2u * ne > end) continue;
            sw16s(k, 2 + ne);
            continue;
        }
        if (off + 4u + 4u * cnt > end) continue;
        sw16s(k, 2);
        sw16s(k + 4, 2 * cnt);
    }
}
/* `.ga` slot 8: the particle groups of GParticle.cpp (fn_80150FEC relocates, fn_801506AC
   animates; struct layouts in text_801506AC.c). Header {u32 0x12345678, u16 flags (bit 0 =
   relocated), u16 groups}, groups of 0x34 bytes: a name offset, 14 halfwords (flags, colour
   index, sizes, scale, entry count at +0x1E), then offsets from the file start of the entries (0xC: 6 x s16),
   records (8: 4 x u16, one per entry), curves (12: u16 type, u8 shift, 3 bytes, u16 count, u32
   first key) and keys (4: s16 frame, s16 value). Left big-endian, the magic check failed on the
   host and no effect ever showed its particles (class change sparkles, spell effects). */
void ga_particles(uint8_t* h, uint8_t* b, uint32_t fileEnd) {
    if (fe9_ld32(b) != 0x12345678u) return;
    uint16_t flags = fe9_ld16(b + 4), n = fe9_ld16(b + 6);
    if (flags & 1) return;   /* already relocated by the game: not ours to touch */
    if ((uint64_t)(b - h) + 8 + 0x34ull * n > fileEnd) return;
    std::unordered_set<uint32_t> done;   /* tables shared between groups convert once */
    auto inFile = [&](uint32_t off, uint64_t len) { return off && off + len <= fileEnd; };
    sw32(b);
    sw16s(b + 4, 2);
    for (uint16_t g = 0; g < n; g++) {
        uint8_t* gr = b + 8 + 0x34 * g;
        sw32(gr);          /* name offset (relocated by fn_80150FEC like the tables) */
        sw16s(gr + 4, 14);
        sw32s(gr + 0x20, 5);
        uint16_t cnt = *(uint16_t*)(gr + 0x1E);
        uint32_t ent = *(uint32_t*)(gr + 0x20), rec = *(uint32_t*)(gr + 0x24);
        uint32_t cur = *(uint32_t*)(gr + 0x28), key = *(uint32_t*)(gr + 0x2C);
        if (inFile(ent, 0xCull * cnt) && done.insert(ent).second) sw16s(h + ent, 6 * cnt);
        uint32_t nCur = 0, nKey = 0;
        if (inFile(rec, 8ull * cnt)) {
            bool first = done.insert(rec).second;
            for (uint16_t i = 0; i < cnt; i++) {
                uint8_t* r = h + rec + 8 * i;
                if (first) sw16s(r, 4);
                uint32_t e = (uint32_t)*(uint16_t*)(r + 4) + *(uint16_t*)(r + 6);
                if (e > nCur) nCur = e;
            }
        }
        if (inFile(cur, 12ull * nCur)) {
            bool first = done.insert(cur).second;
            for (uint32_t i = 0; i < nCur; i++) {
                uint8_t* c = h + cur + 12 * i;
                if (first) { sw16(c); sw16(c + 6); sw32(c + 8); }
                uint32_t e = *(uint32_t*)(c + 8) + *(uint16_t*)(c + 6);
                if (e > nKey) nKey = e;
            }
        }
        if (inFile(key, 4ull * nKey) && done.insert(key).second) sw16s(h + key, 2 * nKey);
    }
}
} // namespace

/* `.ga` animation (RD graphics.md 5): to host order and relocated in one step; replaces the
   game's relocation fn_80063A14 on the host. Header words, tracks (16 B), curves (12 B:
   {u16 id, u8 shift, u8, u16, u16 n, u32 first key}), s16 keys {frame, value} (flags 0x10) or
   32-bit packed keys (0x20); offsets become window addresses; the sub-block table (+0, 9
   slots) is relocated with each block's +4 = block + 8 (not the particle slot), as fn_80063A14
   does. */
extern "C" void fe9_ga_to_host(void* anim) {
    uint8_t* h = (uint8_t*)anim;
    if (!h || fe9_ld32(h + 0x20) != 0x30) return;   /* tracks at 0x30 in every file */
    uint32_t base = fe9_c32(h);
    uint32_t flags = fe9_ld32(h + 0x0C), nTracks = fe9_ld32(h + 0x1C);
    uint32_t tracks = fe9_ld32(h + 0x20), curves = fe9_ld32(h + 0x24), keys = fe9_ld32(h + 0x2C);
    uint32_t sub = fe9_ld32(h + 0x00);
    /* the file's extent from the game's file cache (lbl_802F04E0: 0x400 entries of 0x7C bytes,
       +0x38 data, +0x3C size): key sets of the last sub-block were swapped past the end of the
       file into the next heap block header (free-list corruption, crash in fn_800C53B0) */
    uint32_t fileEnd = 0x10000000;
    {
        const uint8_t* fc = (const uint8_t*)fe9_p32(0x802F04E0u);
        for (int i = 0; i < 0x400; i++)
            if (*(const uint32_t*)(fc + 0x7C * i + 0x38) == base) {
                uint32_t sz = *(const uint32_t*)(fc + 0x7C * i + 0x3C);
                if (sz) fileEnd = sz;
                break;
            }
    }
    sw32s(h, 12);
    uint32_t* w = (uint32_t*)h;
    for (int o : {0, 1, 8, 9, 10, 11})
        if (w[o]) w[o] += base;
    uint32_t nCurves = 0, nKeys = 0;
    for (uint32_t i = 0; i < nTracks; i++) {
        uint8_t* t = h + tracks + 16 * i;
        sw32s(t, 4);
        uint32_t* tw = (uint32_t*)t;
        if (tw[2] + tw[3] > nCurves) nCurves = tw[2] + tw[3];
    }
    if (flags & 0x30) {
        for (uint32_t i = 0; i < nCurves && curves; i++) {
            uint8_t* c = h + curves + 12 * i;
            sw16(c);
            sw16s(c + 4, 2);
            sw32(c + 8);
            uint32_t k = *(uint32_t*)(c + 8) + *(uint16_t*)(c + 6);
            if (k > nKeys) nKeys = k;
        }
        for (uint32_t i = 0; i < nKeys && keys; i++) {
            if (flags & 0x10) sw16s(h + keys + 4 * i, 2);
            else sw32(h + keys + 4 * i);
        }
    } else {   /* float curves (20 B) and keys (16 B) */
        for (uint32_t i = 0; i < nCurves && curves; i++) {
            uint8_t* c = h + curves + 20 * i;
            sw32s(c, 5);
            uint32_t k = *(uint32_t*)(c + 12) + *(uint32_t*)(c + 4);
            if (k > nKeys) nKeys = k;
        }
        for (uint32_t i = 0; i < nKeys && keys; i++) sw32s(h + keys + 16 * i, 4);
    }
    if (getenv("FE9_TRACE_GA"))
        fprintf(stderr, "fe9-ga: %08x flags %x tracks %u@%x curves %u@%x keys %u@%x sub %x end %x\n", base, flags, nTracks, tracks,
                nCurves, curves, nKeys, keys, sub, fileEnd);
    if (sub) {
        uint32_t* t = (uint32_t*)(h + sub);
        /* room per block: up to the next block / the sub-block table / the end of the data */
        for (int k = 0; k < 9; k++) {
            uint32_t off = fe9_ld32(&t[k]);
            t[k] = off ? off + base : 0;
            if (!off) continue;
            uint32_t room = off < fileEnd ? fileEnd - off : 0;
            if (room > 0x10000) room = 0x10000;
            for (int j = 0; j < 9; j++) {
                uint32_t o2 = j < k ? t[j] - (t[j] ? base : 0) : fe9_ld32(&t[j]);
                if (o2 > off && o2 - off < room) room = o2 - off;
            }
            if (sub > off && sub - off < room) room = sub - off;
            if (getenv("FE9_TRACE_GA")) fprintf(stderr, "fe9-ga:   block %d at %x room %x n %u\n", k, off, room, fe9_ld16(h + off));
            ga_block(k, h + off, room);
            if (k == 8) ga_particles(h, h + off, fileEnd);
            if (k != 8) *(uint32_t*)(h + off + 4) = off + base + 8;
        }
    }
}
