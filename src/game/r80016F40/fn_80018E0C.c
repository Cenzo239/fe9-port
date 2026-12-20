#include "m2c_prelude.h"

/* fn_80018E0C: switches between game cameras 0 and 1 (unless the camera is
 * locked) and plays the camera rotate sound.
 *
 * The cameras are .bss statics of this unit (dtk: lbl_802CA2C8, three
 * cameras of 0x78 bytes plus 4 unknown bytes; lbl_802CA434, the shot camera,
 * see fn_80018F08). They are defined here as separate objects so that MWCC
 * addresses them off one pooled base (...bss.0) as the original does. */

typedef struct Camera_80018E0C {
    u8 pad[0x78];
} Camera_80018E0C;

typedef struct Camera2_80018E0C {
    Camera_80018E0C c;
    u8 x78[4]; /* unknown, ends lbl_802CA2C8 */
} Camera2_80018E0C;

typedef struct ShotCamera_80018E0C {
    Camera_80018E0C c;
    u8 x78[4];
} ShotCamera_80018E0C;

void fn_801475FC(const char *name, s32 vol);
extern u8 lbl_803671C0;
extern Camera_80018E0C *lbl_803671C4;
extern u8 lbl_803671C8;

static Camera_80018E0C lbl_802CA2C8;  /* camera 0 */
#if TARGET_PC /* cameras 1 and 2 lie inside the object lbl_802CA2C8 (no symbols of their own; the host defines
   the block in C, text_80019558.c, whose constructor sets the vptrs): the game's copies, not TU-private ones */
#define lbl_802CA340 (*(Camera_80018E0C *)((u8 *)&lbl_802CA2C8 + 0x78))
#define lbl_802CA3B8 (*(Camera2_80018E0C *)((u8 *)&lbl_802CA2C8 + 0xF0))
#else
static Camera_80018E0C lbl_802CA340;  /* camera 1 */
static Camera2_80018E0C lbl_802CA3B8; /* camera 2 */
#endif
static ShotCamera_80018E0C lbl_802CA434;

/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_18C "SFX_SYS_CAMERA_ROTATE1"
static void StringPool_80268330(const char **p) {
    *p = "-\000C\000B\000A\000\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o\000E_EC\000E_ScreenShot\000E_MovieRec\000c:\\rec\\m%05d.bmp\000wb\000\000C:\\GCN_FE8_%04d%02d%02d_%02d%02d%02d.bmp\000FIO\203T\201[\203o\202\306\202\314\222\312\220M\202\311\216\270\224s\202\265\202\334\202\265\202\275\000\203z\203X\203g\202\306\203^\201[\203Q\203b\203g\202\314\220\332\221\261\202\360\212m\224F\202\265\202\304\202\255\202\276\202\263\202\242\000FIO\203T\201[\203o\202\252\203z\203X\203g\217\343\202\305\223\256\215\354\202\265\202\304\202\242\202\351\202\251\000\212m\224F\202\265\202\304\202\255\202\276\202\263\202\242\000\203X\203N\203\212\201[\203\223\203V\203\207\203b\203g\202\360\225\333\221\266\202\265\202\334\202\265\202\275\000\203X\203N\203\212\201[\203\223\203V\203\207\203b\203g\202\360\203z\203X\203g\202\326\223]\221\227\202\265\202\304\202\242\202\334\202\267\000\202\265\202\316\202\347\202\255\202\250\221\322\202\277\202\255\202\276\202\263\202\242\000\203t\203@\203C\203\213\223]\221\227\222\206...\000\203z\203X\203g\202\306\202\314\220\332\221\261\202\360\212m\227\247\202\265\202\304\202\242\202\334\202\267";
    *p = S_18C;
}

void fn_80018E0C(void) {
    s32 i;

    if (lbl_803671C0 == 0) {
        i = (lbl_803671C8 + 1) % 2;
        lbl_803671C8 = i;
        switch (i) {
        case 0:
            lbl_803671C4 = &lbl_802CA2C8;
            break;
        case 1:
            lbl_803671C4 = &lbl_802CA340;
            break;
        case 2:
            lbl_803671C4 = &lbl_802CA3B8.c;
            break;
        case 3:
            lbl_803671C4 = &lbl_802CA434.c;
            break;
        }
        fn_801475FC(S_18C, 100);
    }
}
