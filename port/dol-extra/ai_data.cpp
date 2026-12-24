/* ai_data.cpp: the enemy AI sequence tables (labels SEQ_*, e.g. SEQ_NOMOVEATTACK100) in host
 * order (docs/port/P3_LATE.md). The AI interpreter (fn_800FB6FC / fn_800FB7A8, the handlers in
 * text_800F*.c / text_800FA0E4.c) reads records of 0x1C bytes natively:
 *   +0 s32 opcode (-2 label, -1 ..., 0x3E9 = end), +4 s32, +8 s32, +0xC s32, +0x10 s32 (label
 *   id / parameter), +0x14 / +0x18 pointers (name strings; relocated, already host order).
 * Left big-endian, every opcode missed its handler and the enemy phase never decided (the AI
 * stepped through the same records forever). A label's records run up to and including the
 * end opcode; labels whose first record is not opcode -2 are left alone (SEQ_ HP threshold
 * records, 8 bytes). */
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "fe9/isbin.h"

namespace {
uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
void seqTable(Fe9IsCtx& c, uint32_t off) {
    /* only sequence tables (first record: opcode -2); other SEQ_ labels are 8-byte byte records
       (the HP thresholds fn_8010C504 reads at +5 / +6) */
    if (off + 0x1C > c.size || be32(c.data + off) != 0xFFFFFFFEu) return;
    for (uint32_t o = off, n = 0; o + 0x1C <= c.size && n < 4096; o += 0x1C, n++) {
        uint32_t h = o >> 1;
        bool done = c.done[h >> 3] >> (h & 7) & 1;   /* record shared with a label converted before */
        uint32_t op = done ? 0 : be32(c.data + o);
        if (done) memcpy(&op, c.data + o, 4);
        fe9_isbin_conv(c, o, "w5 p2");
        if (op == 0x3E9) {
            if (getenv("FE9_TRACE_AI")) fprintf(stderr, "fe9-ai: SEQ table at %x: %u records\n", off, n + 1);
            return;
        }
    }
    if (getenv("FE9_TRACE_AI")) fprintf(stderr, "fe9-ai: SEQ table at %x: no end record\n", off);
}
/* patrol routes (TBL_MAP11_ROUTE1..4, TBL_MAP00_ROUTE*): s16 pairs {x, y}, last pair x < 0;
   fn_800F8C3C (opcode 0xD8) reads them natively */
void routeTable(Fe9IsCtx& c, uint32_t off) {
    for (uint32_t o = off, n = 0; o + 4 <= c.size && n < 256; o += 4, n++) {
        uint32_t h = o >> 1;
        bool done = c.done[h >> 3] >> (h & 7) & 1;
        int16_t x;
        if (done) memcpy(&x, c.data + o, 2);
        else x = (int16_t)((uint16_t)c.data[o] << 8 | c.data[o + 1]);
        fe9_isbin_conv(c, o, "h2");
        if (x < 0) return;
    }
}
const bool gSeqReg = fe9_isbin_register("SEQ_", seqTable);
const bool gRouteReg = fe9_isbin_register("TBL_MAP", routeTable);
}  // namespace
