#include "m2c_prelude.h"

/* fn_800C19E8: convert an 8-bit grayscale buffer into a tiled 8x8 I4 texture
 * in the active texture buffer lbl_80320030[lbl_8036785C], or clear it if src is NULL. */

void DCFlushRange(void *addr, u32 nBytes);
void fn_800062B0(void *dst, s32 val, u32 size);
extern void *lbl_80320030[4];
extern s32 lbl_80367854; /* height */
extern s32 lbl_80367858; /* width */
extern s32 lbl_8036785C; /* active buffer index */
#if TARGET_PC
extern u8 lbl_8031FFD0[]; /* GXTexObj[3] */
void fe9_tex_rewritten(void *obj); /* port/dol-extra/gx_aurora.cpp */
#endif

void fn_800C19E8(u8 *src) {
    u32 *dst;
    s32 y;
    s32 x;
    s32 ty;
    s32 tx;
    u32 word;

    if (src == NULL) {
        fn_800062B0(lbl_80320030[lbl_8036785C], 0, 0x2000);
    } else {
        word = 0;
        dst = (u32 *)lbl_80320030[lbl_8036785C];
        for (y = 0; y < lbl_80367854; y += 8) {
            for (x = 0; x < lbl_80367858; x += 8) {
                for (ty = 0; ty < 8; ty++) {
                    u8 *row = src + x + lbl_80367858 * (y + ty);
                    for (tx = 0; tx < 8; tx++) {
                        word <<= 4;
                        word |= (*row++ >> 4) & 0xF;
                    }
#if TARGET_PC
                    *dst++ = __builtin_bswap32(word); /* texture data: big-endian */
#else
                    *dst++ = word;
#endif
                }
            }
        }
    }
    DCFlushRange(lbl_80320030[lbl_8036785C], 0x2000);
#if TARGET_PC
    fe9_tex_rewritten(lbl_8031FFD0 + lbl_8036785C * 0x20);
#endif
}
