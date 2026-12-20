#include "m2c_prelude.h"
extern const f32 lbl_80369C7C;

/* Strings that precede this function's literals in the original TU string pool (@stringBase0);
   pool_ only exists to keep the pool offsets and goes away once the neighbours join this file. */
static void pool_(const char **p) {
    *p = /* +0x000 */ "-";
    *p = /* +0x002 */ "C";
    *p = /* +0x004 */ "B";
    *p = /* +0x006 */ "A";
    *p = /* +0x008 */ "\x82""\xc8""\x82""\xb5""";
    *p = /* +0x00D */ "\x83""v\x83""\x8c""\x83""C\x83""\x84""\x81""[";
    *p = /* +0x018 */ "\x82""b\x82""o";
    *p = /* +0x01D */ "E_PhaseChange";
}
typedef struct Obj30 { u16 x0; u8 pad[0x1a]; f32 x1c; u8 pad2[0x24]; void *x44; } Obj30;
typedef struct Anim { u8 pad[0x30]; Obj30 *x30; } Anim;
typedef struct { u8 pad[0x30]; s32 x30; s32 x34; f32 x38; f32 x3c; u8 pad2[4]; s32 x44; s32 x48; Anim *x4c; } Self;
u8 *fn_8014D8FC(void *);
s8 fn_80146C94(const char *);
void fn_8014832C(u8, const char *, s32, s32);
Anim *fn_80053C30(const char *, void *);
void fn_80053658(Anim *, s32, void *);
void *fn_80059208(void *, void *);
void fn_800AE904(void);
void fn_800AEA74(void *);
extern u8 lbl_80330708[];
extern u8 lbl_8032FF08[];
void fn_800AE694(Self *s) {
    u8 *t;
    const char *name;
    const char *eid;
    s32 i;
    t = fn_8014D8FC(lbl_80330708);
    s->x30 = 0;
    s->x34 = 0;
    s->x38 = lbl_80369C7C;
    s->x3c = lbl_80369C7C;
    s->x44 = 0xf;
    s->x48 = 0x1e;
    name = 0;
    if (fn_80146C94("BGM_MAP_WIN1") == -1) {
        switch (lbl_80330708[0x11]) {
        case 0:
            if ((s32)t[0x3c] <= 0x12 || (s32)t[0x3c] >= 0x32) name = "BGM_PHASE_PL1";
            else name = "BGM_PHASE_PL2";
            break;
        case 1:
            if ((s32)t[0x3c] <= 0x12 || (s32)t[0x3c] >= 0x32) name = "BGM_PHASE_CP1";
            else name = "BGM_PHASE_CP2";
            break;
        case 2:
            name = "BGM_PHASE_3GUN1";
            break;
        case 3:
            name = "BGM_PHASE_4GUN1";
            break;
        }
        if (name != 0) {
            for (i = 1; i < 4; i++) {
                if (!(lbl_8032FF08[(u8)i * 0x30 + 0xc] & 1)) {
                    fn_8014832C(i, name, 100, 1);
                    break;
                }
            }
        }
    }
    switch (lbl_80330708[0x11]) {
    case 0: eid = "EID_PHASEPLAYER"; break;
    case 1: eid = "EID_PHASEENEMY"; break;
    case 2: eid = "EID_PHASEOTHER"; break;
    case 3: eid = "EID_PHASEPARTNER"; break;
    default: eid = 0; break;
    }
    s->x4c = fn_80053C30(eid, s);
    s->x4c->x30->x1c = lbl_80369C7C;
    s->x4c->x30->x0 = 99;
    fn_80053658(s->x4c, 0, s);
    s->x4c->x30->x44 = fn_800AE904;
    fn_80059208(fn_800AEA74, s);
}
