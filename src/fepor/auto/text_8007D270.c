// Segment 0x8007d270-0x8007d638 of fepor unit text_8007C5E4 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* the unit's status bytes 0x1A4/0x1A5 are written byte by byte (console order):
   a 16-bit read of the pair must be big-endian */
#define FE9_BE16(p) fe9_ld16(p)
#else
#define FE9_BE16(p) (*(u16 *)(p))
#endif
typedef struct { u32 unk0; s8 vals[4]; } E2C4Info;
typedef struct { char labels[4][16]; E2C4Info info; } E2C4Labels;
#include "global.h"
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

s32 fn_8007C5E4(void);


void *fn_8007C64C(void);


s32 fn_8007C65C(void);


void *fn_8007C67C(void);


s32 fn_8007C68C(void);


void *fn_8007C6AC(void);


s32 fn_8007C6BC(void);


void *fn_8007C6DC(void);


s32 fn_8007C6EC(void);


void *fn_8007C70C(void);


s32 fn_8007C71C(void);


void *fn_8007C73C(void);


s32 fn_8007C74C(void);


void fn_8007C76C(void *unused, void *parent, void *node);
#pragma global_optimizer off
s32 fn_8007C8F4(void);
#pragma global_optimizer on
extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;
/* Draw the face-debug mouth-flap start/end label at a node's screen position. */
void fn_8007C968(void *unused, void *parent, void *node);


s32 fn_8007CAC4(void);


s32 fn_8007CB08(void);


void fn_8007CB3C(void *text, u8 leftAlign);


void fn_8007CCE8(s32, f32, f32);


void fn_8007CD08(void *text, s32 align, f32 x, f32 y, f32 width);


void fn_8007CF98(s32, f32, f32, f32);


void fn_8007CFB8(void *, s32, f32, f32);


void fn_8007CFD8(s32 *arg0, f32 x, f32 y, f32 w, f32 h);


void fn_8007D004(s32, s32, f32, f32, f32, f32);


void fn_8007D024(s32, s32, f32, f32, f32, f32);


void fn_8007D044(s32, s32, f32, f32, f32, f32);
#pragma scheduling on
void fn_8007D064(s32 arg0, s32 arg1, s32 arg2);
#pragma scheduling reset
void fn_8007D0C0(void *arg0);
#pragma use_lmw_stmw on
void fn_8007D270(void *arg0) {
    /* Advance unit-info cursor to next/prev on-screen unit and rebuild its actor/status icons. */
    u8 fn_8001F4CC(void *, u8, u8);
    void *fn_8003A114(void *);
    char *fn_800506E0(void *, s32, void *);
    void fn_8006140C(void *);
    void fn_800616A0(void *);
    void *fn_80061870(void);
    s32 fn_800639B4(void *);
    void fn_8007B990(void *);
    void *fn_8007BA4C(void *, s32);
    void fn_8007DD78(void *);
    void fn_801A7218(void *, void *, s32);
    extern u8 lbl_802CA264[];
    extern u8 lbl_802CA518[];
    extern u8 lbl_80330EAC[];
    void *info;
    void *unit;
    void *listHead;
    void *tmp;
    s32 flags;
    s32 iconSlot;
    s32 animId;
    u8 army;

    info = *(void **)((u8 *)arg0 + 0x30);
    if (*(s32 *)((u8 *)info + 0x20) == 1) {
        do {
            unit = *(void **)((u8 *)info + 0x58);
            tmp = *(void **)((u8 *)unit + 0x184);
            if (tmp != NULL) {
                *(void **)((u8 *)info + 0x58) = tmp;
            } else if (*(u32 *)info & 0x01000000) {
                listHead = *(void **)((u8 *)unit + 0x190);
                army = *(u8 *)((u8 *)listHead + 8);
                switch (army) {
                case 0:
                    tmp = *(void **)(lbl_802CA264 + 0x3C);
                    if (tmp != NULL) {
                        *(void **)((u8 *)info + 0x58) = tmp;
                    } else {
                        *(void **)((u8 *)info + 0x58) = *(void **)listHead;
                    }
                    break;
                case 5:
                    tmp = *(void **)lbl_802CA264;
                    if (tmp != NULL) {
                        *(void **)((u8 *)info + 0x58) = tmp;
                    } else {
                        *(void **)((u8 *)info + 0x58) = *(void **)listHead;
                    }
                    break;
                default:
                    *(void **)((u8 *)info + 0x58) = *(void **)listHead;
                    break;
                }
            } else {
                listHead = *(void **)((u8 *)unit + 0x190);
                *(void **)((u8 *)info + 0x58) = *(void **)listHead;
            }
            unit = *(void **)((u8 *)info + 0x58);
            flags = *(s32 *)((u8 *)unit + 0x1A0);
            if ((flags & 0x40) || (flags & 0x80) || (flags & 0x18) ||
                fn_8001F4CC(lbl_802CA518, *(u8 *)((u8 *)unit + 0x19E), *(u8 *)((u8 *)unit + 0x19F)) == 0) {
                if (!(*(u32 *)info & 0x01000000)) {
                    continue;
                }
            }
            break;
        } while (1);
    } else if (*(s32 *)((u8 *)info + 0x20) == -1) {
        do {
            unit = *(void **)((u8 *)info + 0x58);
            tmp = *(void **)((u8 *)unit + 0x180);
            if (tmp != NULL) {
                *(void **)((u8 *)info + 0x58) = tmp;
            } else if (*(u32 *)info & 0x01000000) {
                listHead = *(void **)((u8 *)unit + 0x190);
                army = *(u8 *)((u8 *)listHead + 8);
                switch (army) {
                case 0:
                    tmp = *(void **)(lbl_802CA264 + 0x40);
                    if (tmp != NULL) {
                        *(void **)((u8 *)info + 0x58) = tmp;
                    } else {
                        *(void **)((u8 *)info + 0x58) = *(void **)((u8 *)listHead + 4);
                    }
                    break;
                case 5:
                    tmp = *(void **)(lbl_802CA264 + 4);
                    if (tmp != NULL) {
                        *(void **)((u8 *)info + 0x58) = tmp;
                    } else {
                        *(void **)((u8 *)info + 0x58) = *(void **)((u8 *)listHead + 4);
                    }
                    break;
                default:
                    *(void **)((u8 *)info + 0x58) = *(void **)((u8 *)listHead + 4);
                    break;
                }
            } else {
                listHead = *(void **)((u8 *)unit + 0x190);
                *(void **)((u8 *)info + 0x58) = *(void **)((u8 *)listHead + 4);
            }
            unit = *(void **)((u8 *)info + 0x58);
            flags = *(s32 *)((u8 *)unit + 0x1A0);
            if ((flags & 0x40) || (flags & 0x80) || (flags & 0x18) ||
                fn_8001F4CC(lbl_802CA518, *(u8 *)((u8 *)unit + 0x19E), *(u8 *)((u8 *)unit + 0x19F)) == 0) {
                if (!(*(u32 *)info & 0x01000000)) {
                    continue;
                }
            }
            break;
        } while (1);
    } else {
        unit = *(void **)((u8 *)info + 0x58);
        *(void **)((u8 *)info + 0x58) = *(void **)((u8 *)unit + 0x194);
    }

    tmp = *(void **)((u8 *)info + 0x5C);
    if (tmp != NULL) {
        fn_8007B990(tmp);
    }
    *(void **)((u8 *)info + 0x5C) = fn_8007BA4C(fn_8003A114(*(void **)((u8 *)info + 0x58)), 0);

    tmp = *(void **)((u8 *)info + 0x60);
    if (tmp != NULL) {
        fn_800616A0(tmp);
    }
    *(void **)((u8 *)info + 0x60) = fn_80061870();
    unit = *(void **)((u8 *)info + 0x58);
    tmp = *(void **)((u8 *)info + 0x60);
    *(void **)((u8 *)tmp + 4) = (u8 *)unit + 0x1C;
    tmp = *(void **)((u8 *)info + 0x60);
    *(u32 *)tmp = *(u32 *)tmp | 0x50028400;
    animId = fn_800639B4(fn_800506E0(*(void **)((u8 *)info + 0x58), 0, unit));
    *(s32 *)((u8 *)*(void **)((u8 *)info + 0x60) + 0x44) = animId;
    fn_8006140C(*(void **)((u8 *)info + 0x60));
    fn_801A7218(lbl_80330EAC, *(void **)((u8 *)info + 0x58), -1);

    unit = *(void **)((u8 *)info + 0x58);
    iconSlot = 0;
    *(s16 *)((u8 *)info + 0x24) = -1;
    *(s16 *)((u8 *)info + 0x26) = -1;
    *(s16 *)((u8 *)info + 0x28) = -1;
    *(s16 *)((u8 *)info + 0x2A) = -1;
    *(s16 *)((u8 *)info + 0x2C) = -1;
    if ((*(u8 *)((u8 *)unit + 0x1A4) >> 5) & 7) {
        iconSlot = 1;
        *(s16 *)((u8 *)info + 0x24) = 0x1B;
        *(s16 *)((u8 *)info + 0x2E) = (*(u8 *)((u8 *)unit + 0x1A4) >> 5) & 7;
    }
    if ((FE9_BE16((u8 *)unit + 0x1A4) >> 7) & 7) {
        tmp = (u8 *)info + (iconSlot * 2);
        iconSlot += 1;
        *(s16 *)((u8 *)tmp + 0x24) = 0x1C;
        *(s16 *)((u8 *)tmp + 0x2E) = (FE9_BE16((u8 *)unit + 0x1A4) >> 7) & 7;
    }
    if ((*(u8 *)((u8 *)unit + 0x1A5) >> 4) & 7) {
        tmp = (u8 *)info + (iconSlot * 2);
        iconSlot += 1;
        *(s16 *)((u8 *)tmp + 0x24) = 0x1D;
        *(s16 *)((u8 *)tmp + 0x2E) = (*(u8 *)((u8 *)unit + 0x1A5) >> 4) & 7;
    }
    if ((*(u8 *)((u8 *)unit + 0x1A4) >> 2) & 7) {
        tmp = (u8 *)info + (iconSlot * 2);
        iconSlot += 1;
        *(s16 *)((u8 *)tmp + 0x24) = 0x1E;
        *(s16 *)((u8 *)tmp + 0x2E) = (*(u8 *)((u8 *)unit + 0x1A4) >> 2) & 7;
    }
    if (*(u8 *)((u8 *)unit + 0x1A5) & 7) {
        tmp = (u8 *)info + (iconSlot * 2);
        *(s16 *)((u8 *)tmp + 0x24) = 0x1F;
        *(s16 *)((u8 *)tmp + 0x2E) = *(u8 *)((u8 *)unit + 0x1A5) & 7;
    }
    fn_8007DD78(info);
    *(s16 *)((u8 *)info + 6) = 7;
}
#pragma use_lmw_stmw reset

void fn_8007D638(void *arg0);


void fn_8007D7E8(void *arg0);


void fn_8007D7F8(void *arg0);


void fn_8007D924(void *arg0);


void fn_8007D988(void *arg0);


void fn_8007DAB4(void *arg0);
#pragma opt_strength_reduction off
void fn_8007DAC4(void *arg0, void *arg1);
#pragma use_lmw_stmw on
void fn_8007DD78(void *arg0);

extern u8 lbl_80330708[1400];
void fn_8007DF6C(void *arg0);


void fn_8007DFE0(void *arg0);


void fn_8007E2C4(void *arg0);
#pragma opt_common_subs off
#pragma use_lmw_stmw on
/* Draw the unit-info name plate (faction label + unit name). */
void fn_8007E764(void *panel);
#pragma use_lmw_stmw on
void fn_8007EAD8(void *arg0);

extern u16 *lbl_803674E0;

#pragma inline

extern f32 lbl_8036A118;
extern f32 lbl_8036A120;
extern f32 lbl_8036A130;
extern f32 lbl_8036A154;

extern f32 lbl_80369768;
extern u16 lbl_80289A60[];

extern u8 lbl_80289B00[16];

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

