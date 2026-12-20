#include <dolphin/gx.h>
#include <dolphin/os.h>

/* fn_800C1E24: allocates the three 128x128 frame textures (0x2000 bytes each, see
   fn_800C1360 / fn_800C14D0) with their texture objects, then calls fn_800C1BDC. */

void *MemAlloc(u32 size, const char *name, s32 flags);
void fn_800C1BDC(void);
extern GXTexObj lbl_8031FFD0[3];
extern void *lbl_80320030[3];
extern s32 lbl_80367850;
extern s32 lbl_80367854;
extern s32 lbl_80367858;
extern s32 lbl_8036785C;

/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_53 ""
static void StringPool_8026FDC0(const char **p) {
    *p = "-\000C\000B\000A\000\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o\000E_MapSightChanged\000E_UnitSightChanged\000E_VerticalVision";
    *p = S_53;
}

void fn_800C1E24(void) {
    s32 i;

    lbl_80367850 = 0x4000;
    lbl_80367854 = 0x80;
    lbl_80367858 = 0x80;
    lbl_8036785C = 0;
    for (i = 0; i < 3; i++) {
        lbl_80320030[i] = MemAlloc(0x2000, S_53, 0);
        GXInitTexObj(&lbl_8031FFD0[i], lbl_80320030[i], 0x80, 0x80, GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&lbl_8031FFD0[i], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        DCFlushRange(lbl_80320030[i], 0x2000);
    }
    fn_800C1BDC();
}
