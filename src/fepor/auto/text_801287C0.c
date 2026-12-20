// Segment 0x801287c0-0x80128c3c of fepor unit text_80127E94 (tools/carve.py).
/* Functions from 0x80127E94 to 0x8012C368, found by decomp-toolkit. */
#include "common.h"
typedef struct AiItemEntry { char *name; u32 key; u8 (*fn)(void *, s32); } AiItemEntry;
static inline AiItemEntry *Ai_FindItemEntry(void *unit, u32 key) {
extern AiItemEntry lbl_802909F8[];
u8 fn_80093218(void *, u32);
AiItemEntry *walk;
if(fn_80093218(unit,key)) {
for(walk=lbl_802909F8;walk->key;walk++) {
if(key==walk->key && walk->fn) return walk;
}
}
return 0;
}

extern u8 lbl_80290AA0[0x40];
extern u8 lbl_8032BB58[0x200];
extern u8 lbl_80330708[0x578];

extern s32 lbl_80367A88;

extern const f32 lbl_8036A3C0;
extern const f32 lbl_8036A3C4;
extern f64 lbl_8036A3C8;
extern f64 lbl_8036A418;

#pragma cplusplus on
extern "C" void fn_80127E94(void *arg0);
#pragma cplusplus reset
s32 fn_80127EC0(void);


void fn_80127EF4(void);
#pragma cplusplus on
extern "C" s32 fn_80127F20(void *arg0, void *arg1, void *arg2);
#pragma cplusplus reset

void fn_80127F8C(void **arg0, void *arg1, void *arg2);
#pragma cplusplus on
#pragma cplusplus reset


void fn_80128108(void);


void fn_80128134(void);


void fn_80128160(s32 arg0, s32 arg1, s32 arg2);


void fn_801281E4(s32 arg0, s32 arg1, s32 arg2);


void fn_80128268(s32 arg0,s32 arg1,s32 arg2);


void fn_801282E8(s32 arg0, s32 arg1, s32 arg2);


void fn_8012835C(s32 arg0, s32 arg1, s32 arg2);


void fn_801283D4(void *arg0);


void fn_801285C4(void *arg0);


void fn_80128618(void *arg0);


void fn_80128630(void *arg0);


void fn_801286F8(void *arg0, s32 arg1);


void fn_80128708(void *arg0, s8 arg1);


s32 fn_80128710(void);


u8 fn_80128718(void *arg0, s32 arg1);


s32 fn_801287B8(void);


u8 fn_801287C0(u8 *self)
{
    u8 fn_80105BC0(void *, s32);
    u8 fn_80100130(void *, s32, s16 *, s16 *);
    u8 fn_801001B8(void *, s32, s16 *, s16 *);
    u8 *fn_8001FC40(void *, s8, s8);
    u8 fn_800BE968(s32, s8, s8);
    u8 fn_80100BA4(s16, s16, s8, s8);
    void fn_801014BC(void*, s32, s32, s32, s32, s32, s32, s32);
    void *fn_8002F658(void *, s32);
    void fn_800FB96C(s32, s8, s8, void *, s8, s8, s8, s32, s32);

    extern u8 lbl_802CA518[];
    extern u8 lbl_8032B3C0[];
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_802EF4E0[];

    u8 *path;
    u8 *target;
    u8 *map;
    u8 *ai;
    u8 *ui;
    u32 oldFlags;
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 px;
    s32 py;
    s32 index;
    u8 found;
    u8 outside;
    u8 result;


    if (!fn_80105BC0(self + 0x1BC, 0x5B)) {
        return 0;
    }

    oldFlags = *(u32 *)(self + 0x254);
    *(u32 *)(self + 0x254) |= 0x30000000;

    result = 0;

    if (*(u32 *)(self + 0x254) & 0x20000000) {
        if (fn_80105BC0(self + 0x1BC, 0x5B)) {
            if (!fn_80100130(self, 0x100, &x, &y)) {
                result = 0;
                goto check_alternate;
            }

            path = fn_8001FC40(lbl_802CA518, (s8)x, (s8)y);

            px = (s8)self[0x19E];
            py = (s8)self[0x19F];
            map = lbl_802CA518;

            found = 0;

            while (*path != 0x10) {
                switch (*path) {
                case 1:
                    px--;
                    break;

                case 2:
                    px++;
                    break;

                case 4:
                    py++;
                    break;

                case 8:
                    py--;
                    break;
                }

                outside = 0;

                if ((s16)px < (s8)map[8]) {
                    outside = 1;
                } else if ((s8)map[10] - 1 < (s16)px) {
                    outside = 1;
                } else if ((s16)py < (s8)map[9]) {
                    outside = 1;
                } else if ((s8)map[11] - 1 < (s16)py) {
                    outside = 1;
                }

                if (!outside) {
                    if (fn_800BE968(11, (s8)px, (s8)py)) {
                        x = px;
                        y = py;
                        found = 1;
                        break;
                    }
                }

                path++;
            }

            if (found) {
                ai = lbl_8032B3C0;

                fn_801014BC(
                    self,
                    x,
                    y,
                    1,
                    *(u16 *)(ai + 4),
                    0,
                    0,
                    -1
                );

                if (ai[0x21C]) {
                    ui = lbl_802EF4C8;

                    if (fn_80100BA4(
                        x,
                        y,
                        (s8)ui[13],
                        (s8)ui[14]
                    )) {
                        fn_800FB96C(
                            11,
                            ui[13],
                            ui[14],
                            *(void **)(ui + 4),
                            (s8)x,
                            (s8)y,
                            -1,
                            0,
                            0
                        );
                    }
                }

                result = ai[0x21C];
                goto check_alternate;
            }
        } else {
            if (!fn_80100130(self, 0, &x, &y)) {
                result = 0;
                goto check_alternate;
            }
        }

        target = 0;

        for (index = 0; index < *(s32 *)lbl_802EF4E0; index++) {
            target = fn_8002F658(lbl_802EF4E0, 0);
            break;
        }

        if (!target) {
            result = 0;
            goto check_alternate;
        }

        ai = lbl_8032B3C0;

        fn_801014BC(
            self,
            x,
            y,
            1,
            *(u16 *)(ai + 4),
            0,
            0,
            -1
        );

        if (ai[0x21C]) {
            ui = lbl_802EF4C8;

            if (x == (s8)ui[13] && y == (s8)ui[14]) {
                fn_800FB96C(
                    12,
                    ui[13],
                    ui[14],
                    *(void **)(ui + 4),
                    target[0],
                    target[1],
                    -1,
                    0,
                    0
                );
            }
        }

        result = ai[0x21C];
    }

check_alternate:
    if (result == 0) {
        if (*(u32 *)(self + 0x254) & 0x10000000) {
            if (fn_801001B8(self, 0, &x2, &y2)) {
                ai = lbl_8032B3C0;

                fn_801014BC(
                    self,
                    x2,
                    y2,
                    1,
                    *(u16 *)(ai + 4),
                    0,
                    0,
                    -1
                );

                if (ai[0x21C]) {
                    ui = lbl_802EF4C8;

                    if (x2 == (s8)ui[13] &&
                        y2 == (s8)ui[14]) {
                        s8 tx = ((u8 *)fn_8002F658(lbl_802EF4E0, 0))[0];

                        fn_800FB96C(
                            11,
                            ui[13],
                            ui[14],
                            *(void **)(ui + 4),
                            tx,
                            ((u8 *)fn_8002F658(lbl_802EF4E0, 0))[1],
                            -1,
                            0,
                            0
                        );
                    }
                }
            }
        }
    }

    *(u32 *)(self + 0x254) = oldFlags;

    return lbl_8032B3C0[0x21C];
}

u8 fn_80128C3C(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
u8 fn_80128D98(void *arg0, s32 arg1);
#pragma cplusplus off
u8 fn_80129104(void *arg0);

u8 fn_8012923C(void *arg0);


void fn_80129374(void);


void fn_801293C0(void);


void fn_8012942C(s32 arg0, s32 arg1);


void fn_80129464(void *arg0);


void fn_8012955C(void);


void fn_80129588(s32 arg0, u32 arg1);


void fn_801295DC(void *arg0);


void fn_8012961C(void *arg0);


void fn_80129708(s32 arg0, u32 arg1);


void fn_8012975C(void *arg0);


void fn_8012979C(void *arg0);


void fn_80129888(void *arg0, void *arg1);


void fn_801298FC(void *arg0);
#pragma use_lmw_stmw on
/* Fade each listed model from transparent to opaque over 60 frames, then clear the process. */
void fn_80129984(void *proc);
#pragma use_lmw_stmw off
void fn_80129A48(void *arg0);


void fn_80129A84(void *arg0, void *arg1);


void fn_80129AF8(void *arg0);
#pragma use_lmw_stmw on
/* Fade each listed model from opaque to transparent over 60 frames, then clear the process. */
void fn_80129B80(void *proc);
#pragma use_lmw_stmw off
void fn_80129C44(void *arg0);
#pragma use_lmw_stmw on
void fn_80129CA8(s32 arg0, s32 arg1, u8 arg2, s32 arg3, s32 arg4, u32 arg5);

void fn_80129F68(void *arg0);
#pragma use_lmw_stmw on
void fn_80129FA4(void *arg0);
#pragma use_lmw_stmw reset
void fn_8012A240(void *);


void fn_8012A260(void *arg0);


void fn_8012A45C(void *arg0);


void fn_8012A4CC(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8012A530(void *arg0);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

s32 fn_8012AA68(void *arg0);


void fn_8012AA90(s32 arg0,s32 arg1,void *arg2);


/* Fade the map object at +0x30 out if visible, else in; collect linked objs into the fade process. */
void fn_8012ABAC(void *proc);


/* Spawn map effect and SE at the tile stored in the process userdata. */
void fn_8012AC88(void *proc);


void fn_8012AD80(void);
#pragma use_lmw_stmw on
void fn_8012ADAC(s32 arg0, s32 arg1, u32 arg2);
#pragma use_lmw_stmw reset
void fn_8012AEC4(void *arg0);


void fn_8012AF4C(void *arg0);


void fn_8012B230(void *arg0);


void fn_8012B394(void);


void fn_8012B3C0(s32 arg0, s32 arg1, s32 arg2);


extern u8 lbl_80290A40[16];
void fn_8012B42C(s32 arg0);


void fn_8012B458(void *arg0);


void fn_8012B488(s32 arg0);
#pragma use_lmw_stmw on
void fn_8012B554(void *arg0);
#pragma use_lmw_stmw on
void fn_8012B7DC(void *arg0);


void fn_8012C21C(void *arg0);


void fn_8012C2CC(void *arg0);


void fn_8012C330(void *arg0);
#include "common.h"
#include "structs.h"

extern s32 lbl_80367A88;

