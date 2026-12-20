#include "m2c_prelude.h"

/* wip draft (m2c, rewritten in round 32: real GX prototypes, GXTexObj/Mtx locals, the vertex writes as
   GXPosition3f32/GXColor4u8/GXTexCoord2f32-style inlines and the glyph quad as an inline): fn_8014B388.
   Draws an ASCII string with the 8x8 debug font (lbl_80292F60, 128x32 texture, 16 glyphs a row):
   every glyph is drawn four times in black, offset by one pixel left/right/up/down, then once in the given
   colour, giving an outlined text. Right size, 339/500 words differ (instruction scheduling / volatile register
   choice inside the glyph block: the original loads r,g,b in the middle of the fourth quad and keeps the FIFO
   base in r12). Not built; compiles with cflags_game. */

typedef struct GXColor { u8 r, g, b, a; } GXColor;
typedef struct GXTexObj { u32 dummy[8]; } GXTexObj;
typedef f32 Mtx[3][4];

void GXBegin(s32, s32, u16);
void GXInitTexObj(GXTexObj *, void *, u16, u16, s32, s32, s32, u8);
void GXInitTexObjLOD(GXTexObj *, s32, s32, f32, f32, f32, u8, u8, s32);
void GXLoadTexMtxImm(Mtx, u32, s32);
void GXLoadTexObj(GXTexObj *, s32);
void GXSetBlendMode(s32, s32, s32, s32);
void GXSetNumTexGens(u8);
void GXSetTevOp(s32, s32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetTexCoordGen2(s32, s32, s32, u32, u8, u32);
void PSMTXScale(Mtx, f32, f32, f32);
extern u8 lbl_80292F60[0x800];   /* debug font texture */

typedef union { u8 u8; u16 u16; u32 u32; s8 s8; s16 s16; s32 s32; f32 f32; f64 f64; } PPCWGPipe;
volatile PPCWGPipe GXWGFifo : 0xCC008000;
static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}
static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}
static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

/* one 8x8 glyph quad at (x, y, z), texels (s, t) */
static inline void Glyph(f32 x, f32 y, f32 z, u8 r, u8 g, u8 b, u8 a, s32 s, s32 t) {
    f32 x2 = 8.0f + x;
    f32 y2 = 8.0f + y;
    s32 s2 = s + 8;
    s32 t2 = t + 8;
    GXPosition3f32(x, y, z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(s, t);
    GXPosition3f32(x2, y, z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(s2, t);
    GXPosition3f32(x2, y2, z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(s2, t2);
    GXPosition3f32(x, y2, z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(s, t2);
}

void fn_8014B388(GXColor *clr, s8 *str, f32 x, f32 y, f32 z) {
    GXTexObj tex;
    Mtx m;

    GXInitTexObj(&tex, lbl_80292F60, 0x80, 0x20, 0, 0, 0, 0);
    GXInitTexObjLOD(&tex, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&tex, 0);
    PSMTXScale(m, 1.0f / 128, 1.0f / 32, 1.0f);
    GXLoadTexMtxImm(m, 0x1e, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    GXSetNumTexGens(1);
    GXSetTevOp(0, 0);
    GXSetTevOrder(0, 0, 0, 4);
    for (; *str != 0; x += 8.0f, str++) {
        s8 c = *str;
        if (c > 0x20 && c < 0x80) {
            s32 i = c - 0x20;
            u8 a;
            s32 col;
            s32 t;
            t = i / 16;
            col = i & 0xf;
            t *= 8;
            if (t >= 0x20) t -= 0x10; /* odd but real: rows 4+ fold back two rows into the 32-texel-high font */
            GXSetBlendMode(1, 4, 5, 0);
            GXBegin(0x80, 0, 20);
            a = clr->a;
            Glyph(x - 1.0f, y, z, 0, 0, 0, a, col * 8, t);
            Glyph(1.0f + x, y, z, 0, 0, 0, a, col * 8, t);
            Glyph(x, y - 1.0f, z, 0, 0, 0, a, col * 8, t);
            Glyph(x, 1.0f + y, z, 0, 0, 0, a, col * 8, t);
            Glyph(x, y, z, clr->r, clr->g, clr->b, a, col * 8, t);
        }
    }
}
