// Segment 0x8012b488-0x8012c21c of fepor unit text_80127E94 (tools/carve.py).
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


u8 fn_801287C0(void *arg0);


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


static inline void load_8012B488(void *self, void *src) {
    s32 fn_8003F47C(void *);
    void *fn_800C42AC(s32);
    s32 fn_8003F224(void *, s32);
    s32 i;
    *(s32 *)((u8 *)self + 0x38) = fn_8003F47C(src);
    *(void **)((u8 *)self + 0x3C) = fn_800C42AC(*(s32 *)((u8 *)self + 0x38) << 2);
    for (i = 0; i < *(s32 *)((u8 *)self + 0x38); i++) {
        (*(s32 **)((u8 *)self + 0x3C))[i] = fn_8003F224(src, i);
    }
}
void fn_8012B488(s32 arg0) {
    void *fn_8000CAA0(void *, s32);
    void *fn_8005C84C(void *);
    extern u8 lbl_80290C44[];
    extern u8 lbl_802758F8[];
    void *self;

    self = fn_8000CAA0(lbl_80290C44, arg0);
    load_8012B488(self, fn_8005C84C(lbl_802758F8 + 0x21));
    *(s32 *)((u8 *)self + 0x30) = 0;
    *(s32 *)((u8 *)self + 0x34) = 0;
    *((u8 *)self + 0x40) = 0;
    *((u8 *)self + 0x41) = 0;
    *(s32 *)((u8 *)self + 0x48) = 0;
    *(s32 *)((u8 *)self + 0x44) = 0;
}

#pragma use_lmw_stmw on
void fn_8012B554(void *arg0) {
    s32 fn_8000CEE4(s32);
    void fn_8007ADC8(s32);
    void *fn_8007BD30(s32, void *, s32, s32, s32, s32, void *);
    void **fn_8007C3F8(void);
    s32 fn_8007C400(void);

    void **list;
    u8 *p;
    s32 count;
    s32 i;
    void *sel;
    void *item;
    u8 flag;

    if (*(u8 *)((u8 *)arg0 + 0x41) != 0) {
        *(u8 *)((u8 *)arg0 + 0x41) = (*(u8 *)((u8 *)arg0 + 0x41) == 0);
        if (*(u8 *)((u8 *)arg0 + 0x41) != 0) {
            list = fn_8007C3F8();
            count = 0;
            i = count;
            p = (u8 *)list;
            for (; fn_8007C400() > i; ) {
                item = *(void **)p;
                flag = 0;
                if ((s8)*(u8 *)((u8 *)item + 3) == (s8)*(u8 *)((u8 *)item + 5)
                    && (s32)*(u8 *)((u8 *)item + 4) == 0x4C) {
                    flag = 1;
                }
                if (flag != 0) {
                    count += 1;
                }
                p += 0x20;
                i += 1;
            }
            count = fn_8000CEE4(count);
            p = (u8 *)list;
            i = 0;
            for (; fn_8007C400() > i; ) {
                item = *(void **)p;
                flag = 0;
                if ((s8)*(u8 *)((u8 *)item + 3) == (s8)*(u8 *)((u8 *)item + 5)
                    && (s32)*(u8 *)((u8 *)item + 4) == 0x4C) {
                    flag = 1;
                }
                if (flag != 0) {
                    count -= 1;
                    if (count == 0) {
                        sel = *(void **)((u8 *)list + (i << 5));
                        goto found1;
                    }
                }
                p += 0x20;
                i += 1;
            }
            sel = NULL;
        found1:
            *(void **)((u8 *)arg0 + 0x44) = fn_8007BD30(0, sel, 0xCC, 0x128, 0x81, 0, arg0);
            list = fn_8007C3F8();
            count = 0;
            i = count;
            p = (u8 *)list;
            for (; fn_8007C400() > i; ) {
                item = *(void **)p;
                flag = 0;
                if ((s8)*(u8 *)((u8 *)item + 3) == (s8)*(u8 *)((u8 *)item + 5)
                    && (s32)*(u8 *)((u8 *)item + 4) == 0x4C) {
                    flag = 1;
                }
                if (flag != 0) {
                    count += 1;
                }
                p += 0x20;
                i += 1;
            }
            count = fn_8000CEE4(count);
            p = (u8 *)list;
            i = 0;
            for (; fn_8007C400() > i; ) {
                item = *(void **)p;
                flag = 0;
                if ((s8)*(u8 *)((u8 *)item + 3) == (s8)*(u8 *)((u8 *)item + 5)
                    && (s32)*(u8 *)((u8 *)item + 4) == 0x4C) {
                    flag = 1;
                }
                if (flag != 0) {
                    count -= 1;
                    if (count == 0) {
                        sel = *(void **)((u8 *)list + (i << 5));
                        goto found2;
                    }
                }
                p += 0x20;
                i += 1;
            }
            sel = NULL;
        found2:
            *(void **)((u8 *)arg0 + 0x48) = fn_8007BD30(1, sel, 0x194, 0x128, 0x80, 0, arg0);
            *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x44) + 0x42) = 0xFF;
            *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x48) + 0x42) = 0xFF;
        } else {
            fn_8007ADC8(0);
            fn_8007ADC8(1);
            *(void **)((u8 *)arg0 + 0x48) = NULL;
            *(void **)((u8 *)arg0 + 0x44) = NULL;
        }
    }
}

#pragma use_lmw_stmw on
void fn_8012B7DC(void *arg0) {
    void fn_80007124(void *);
    void fn_80007698(u8);
    void fn_800076AC(u8, u8, u8, u8);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007858(f32, f32);
    void fn_80007870(f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8000C188(void *);
    s32 fn_8000CEE4(s32);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void fn_80024398(void *, void *, s32);
    void fn_8007ADC8(s32);
    void *fn_8007BD30(s32, void *, s32, s32, s32, s32, void *);
    void **fn_8007C3F8(void);
    s32 fn_8007C400(void);
    void fn_80109EEC(void *);
    void sprintf(void *, void *, ...);
    extern char lbl_802758F8[];
    extern s32 lbl_80367240;
    extern s32 lbl_80367A88;
    extern s32 lbl_80367A9C;

    char buf[0x40];
    void **list;
    u8 *p;
    s32 count;
    s32 i;
    void *sel;
    void *item;
    u8 flag;
    s32 n;
    s32 idx;
    s32 *table;
    s16 y;
    void *cam;
    void *pad;
    u8 *stick;
    s32 buttons;
    s32 prev;
    s32 held;
    f32 scale;
    f32 t;

    scale = (1.0f);
    pad = (void *)lbl_80367240;
    /* only the speed depends on button 0x10; the camera always follows the sticks (the
       draft moved it only while the button was held) */
    if (*(s32 *)((u8 *)pad + 4) & 0x10) {
        scale = (0.1f);
    }
    {
        f32 f488 = (0.125f);
        f32 f48C = (5000.0f);
        f32 f490 = (0.2f);
        f32 f494 = (0.0625f);
        f64 conv_s;
        f64 conv_u;
        stick = *(u8 **)pad;
        cam = (void *)lbl_80367A88;
        t = *(f32 *)((u8 *)cam + 0x40);
        *(f32 *)((u8 *)cam + 0x40) = t - (scale * (f32)(s8)stick[2] * f488);
        pad = (void *)lbl_80367240;
        cam = (void *)lbl_80367A88;
        stick = *(u8 **)pad;
        t = *(f32 *)((u8 *)cam + 0x44);
        *(f32 *)((u8 *)cam + 0x44) = t + (scale * (f32)(s8)stick[3] * f488);
        pad = (void *)lbl_80367240;
        cam = (void *)lbl_80367A88;
        stick = *(u8 **)pad;
        t = *(f32 *)((u8 *)cam + 0x54);
        *(f32 *)((u8 *)cam + 0x54) = t - ((scale * (f32)stick[6]) / f48C);
        pad = (void *)lbl_80367240;
        cam = (void *)lbl_80367A88;
        stick = *(u8 **)pad;
        t = *(f32 *)((u8 *)cam + 0x54);
        *(f32 *)((u8 *)cam + 0x54) = t + ((scale * (f32)stick[7]) / f48C);
        cam = (void *)lbl_80367A88;
        if (*(f32 *)((u8 *)cam + 0x54) < f490) {
            *(f32 *)((u8 *)cam + 0x54) = f490;
        }
        cam = (void *)lbl_80367A88;
        *(f32 *)((u8 *)cam + 0x58) = *(f32 *)((u8 *)cam + 0x54);
        pad = (void *)lbl_80367240;
        cam = (void *)lbl_80367A88;
        stick = *(u8 **)pad;
        *(f32 *)((u8 *)cam + 0x5C) = (*(f32 *)((u8 *)cam + 0x5C)) + (scale * (f32)(s8)stick[4] * f494);
        (void)conv_s;
        (void)conv_u;
    }

    pad = (void *)lbl_80367240;
    buttons = *(s32 *)((u8 *)pad + 4);
    prev = *(s32 *)((u8 *)pad + 8);
    if (buttons & (prev ^ buttons) & 0x1000) {
        cam = (void *)lbl_80367A88;
        *(f32 *)((u8 *)cam + 0x48) = (0.0f);
        cam = (void *)lbl_80367A88;
        *(f32 *)((u8 *)cam + 0x44) = (0.0f);
        cam = (void *)lbl_80367A88;
        *(f32 *)((u8 *)cam + 0x40) = (0.0f);
        cam = (void *)lbl_80367A88;
        *(f32 *)((u8 *)cam + 0x58) = (1.0f);
        cam = (void *)lbl_80367A88;
        *(f32 *)((u8 *)cam + 0x54) = (1.0f);
        cam = (void *)lbl_80367A88;
        *(f32 *)((u8 *)cam + 0x5C) = (0.0f);
        fn_80109EEC((void *)lbl_80367A88);
    }

    *(s16 *)((u8 *)arg0 + 0x4C) = *(s16 *)((u8 *)arg0 + 0x4C) - 1;
    if (*(s16 *)((u8 *)arg0 + 0x4C) < 0) {
        *(s16 *)((u8 *)arg0 + 0x4C) = 0;
    }
    if (*(s32 *)((u8 *)(void *)lbl_80367240 + 4) & 0x10) {
        *(s16 *)((u8 *)arg0 + 0x4C) = 0xFF;
    }

    if (*(s16 *)((u8 *)arg0 + 0x4C) != 0) {
        fn_8000A258();
        fn_80009D74((0.0f), (0.0f), (0.0f), (1.0f));
        fn_8000A174(0, 0x13);
        fn_8000A248();
        cam = (void *)lbl_80367A88;
        sprintf(buf, lbl_802758F8 + 0x2C,
                    (s32)*(f32 *)((u8 *)cam + 0x40),
                    (s32)*(f32 *)((u8 *)cam + 0x44));
        fn_80007898(7);
        fn_80007698((u8)*(s16 *)((u8 *)arg0 + 0x4C));
        fn_80007858((16.0f), (16.0f));
        fn_80007124(buf);
        fn_80007884();
        cam = (void *)lbl_80367A88;
        sprintf(buf, lbl_802758F8 + 0x39,
                    (s32)((100.0f) * *(f32 *)((u8 *)cam + 0x54)));
        fn_80007898(7);
        fn_80007698((u8)*(s16 *)((u8 *)arg0 + 0x4C));
        fn_80007858((16.0f), (40.0f));
        fn_80007124(buf);
        fn_80007884();
        sprintf(buf, lbl_802758F8 + 0x45,
                    (s32)*(f32 *)((u8 *)((void *)lbl_80367A88) + 0x5C));
        fn_80007898(7);
        fn_80007698((u8)*(s16 *)((u8 *)arg0 + 0x4C));
        fn_80007858((16.0f), (64.0f));
        fn_80007124(buf);
        fn_80007884();
        fn_8000A258();
        fn_80009D74((0.0f), (0.0f), (10.0f), (1.0f));
        fn_8000A174(0, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((16.0f), (16.0f), (144.0f), (72.0f));
        fn_800076AC(0, 0, 0, (u8)*(s16 *)((u8 *)arg0 + 0x4C));
        fn_80007884();
    }

    pad = (void *)lbl_80367240;
    held = *(s32 *)((u8 *)pad + 0xC);
    if (held & 9) {
        *(s32 *)((u8 *)arg0 + 0x34) =
            *(s32 *)((u8 *)arg0 + 0x30) + (*(s32 *)((u8 *)arg0 + 0x38) - 1);
        *(s32 *)((u8 *)arg0 + 0x34) %=
            *(s32 *)((u8 *)arg0 + 0x38);
        fn_8000C188(arg0);
    } else if (held & 6) {
        *(s32 *)((u8 *)arg0 + 0x34) = *(s32 *)((u8 *)arg0 + 0x30) + 1;
        *(s32 *)((u8 *)arg0 + 0x34) %=
            *(s32 *)((u8 *)arg0 + 0x38);
        fn_8000C188(arg0);
    } else {
        buttons = *(s32 *)((u8 *)pad + 4);
        if ((u32)(buttons & 0x210) == 0x210U) {
            *(s32 *)((u8 *)arg0 + 0x34) = 0x270F;
            fn_8000C188(arg0);
        } else {
            prev = *(s32 *)((u8 *)pad + 8);
            if (buttons & (prev ^ buttons) & 0x400) {
                *(u8 *)((u8 *)arg0 + 0x40) =
                    *(u8 *)((u8 *)arg0 + 0x40) + 1;
            }
            pad = (void *)lbl_80367240;
            buttons = *(s32 *)((u8 *)pad + 4);
            prev = *(s32 *)((u8 *)pad + 8);
            if (buttons & (prev ^ buttons) & 0x800) {
                *(u8 *)((u8 *)arg0 + 0x41) =
                    (*(u8 *)((u8 *)arg0 + 0x41) == 0);
                if (*(u8 *)((u8 *)arg0 + 0x41) != 0) {
                    list = fn_8007C3F8();
                    count = 0;
                    i = count;
                    p = (u8 *)list;
                    for (; fn_8007C400() > i; ) {
                        item = *(void **)p;
                        flag = 0;
                        if ((s8)*(u8 *)((u8 *)item + 3) == (s8)*(u8 *)((u8 *)item + 5)
                            && (s32)*(u8 *)((u8 *)item + 4) == 0x4C) {
                            flag = 1;
                        }
                        if (flag != 0) {
                            count += 1;
                        }
                        p += 0x20;
                        i += 1;
                    }
                    count = fn_8000CEE4(count);
                    p = (u8 *)list;
                    i = 0;
                    for (; fn_8007C400() > i; ) {
                        item = *(void **)p;
                        flag = 0;
                        if ((s8)*(u8 *)((u8 *)item + 3) == (s8)*(u8 *)((u8 *)item + 5)
                            && (s32)*(u8 *)((u8 *)item + 4) == 0x4C) {
                            flag = 1;
                        }
                        if (flag != 0) {
                            count -= 1;
                            if (count == 0) {
                                sel = *(void **)((u8 *)list + (i << 5));
                                goto found1;
                            }
                        }
                        p += 0x20;
                        i += 1;
                    }
                    sel = NULL;
                found1:
                    *(void **)((u8 *)arg0 + 0x44) =
                        fn_8007BD30(0, sel, 0xCC, 0x128, 0x81, 0, arg0);
                    list = fn_8007C3F8();
                    count = 0;
                    i = count;
                    p = (u8 *)list;
                    for (; fn_8007C400() > i; ) {
                        item = *(void **)p;
                        flag = 0;
                        if ((s8)*(u8 *)((u8 *)item + 3) == (s8)*(u8 *)((u8 *)item + 5)
                            && (s32)*(u8 *)((u8 *)item + 4) == 0x4C) {
                            flag = 1;
                        }
                        if (flag != 0) {
                            count += 1;
                        }
                        p += 0x20;
                        i += 1;
                    }
                    count = fn_8000CEE4(count);
                    p = (u8 *)list;
                    i = 0;
                    for (; fn_8007C400() > i; ) {
                        item = *(void **)p;
                        flag = 0;
                        if ((s8)*(u8 *)((u8 *)item + 3) == (s8)*(u8 *)((u8 *)item + 5)
                            && (s32)*(u8 *)((u8 *)item + 4) == 0x4C) {
                            flag = 1;
                        }
                        if (flag != 0) {
                            count -= 1;
                            if (count == 0) {
                                sel = *(void **)((u8 *)list + (i << 5));
                                goto found2;
                            }
                        }
                        p += 0x20;
                        i += 1;
                    }
                    sel = NULL;
                found2:
                    *(void **)((u8 *)arg0 + 0x48) =
                        fn_8007BD30(1, sel, 0x194, 0x128, 0x80, 0, arg0);
                    *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x44) + 0x42) = 0xFF;
                    *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x48) + 0x42) = 0xFF;
                } else {
                    fn_8007ADC8(0);
                    fn_8007ADC8(1);
                    *(void **)((u8 *)arg0 + 0x48) = NULL;
                    *(void **)((u8 *)arg0 + 0x44) = NULL;
                }
            }
            pad = (void *)lbl_80367240;
            buttons = *(s32 *)((u8 *)pad + 4);
            prev = *(s32 *)((u8 *)pad + 8);
            if (buttons & (prev ^ buttons) & 0x100) {
                fn_80024398(&lbl_80367A9C, arg0, 0);
                return;
            }
        }
    }

    if (!(*(u8 *)((u8 *)arg0 + 0x40) & 1)) {
        fn_8000A258();
        fn_80009D74((0.0f), (0.0f), (0.0f), (1.0f));
        fn_8000A174(0, 0x13);
        fn_8000A248();
        i = 0;
        y = 0x10;
        do {
            n = *(s32 *)((u8 *)arg0 + 0x38);
            table = *(s32 **)((u8 *)arg0 + 0x3C);
            idx = (*(s32 *)((u8 *)arg0 + 0x30) - 8 + i + n) % n;
            fn_8001003C(0x168, y, (u8)(i == 8), 0, 1, (1.0f),
                        (0.0f), lbl_802758F8 + 0x4C, idx + 1, n, table[idx] + 4);
            i += 1;
            y += 0x18;
        } while (i < 0x12);
        fn_8001003C(0xE0, 0x140, 1, 0, 1, (1.0f), (0.0f), lbl_802758F8 + 0x5A);
        fn_8001003C(0xE0, 0x158, 1, 0, 1, (1.0f), (0.0f), lbl_802758F8 + 0x64);
        fn_8001003C(0xE0, 0x170, 1, 0, 1, (1.0f), (0.0f), lbl_802758F8 + 0x6E);
        fn_8001003C(0xE0, 0x188, 1, 0, 1, (1.0f), (0.0f), lbl_802758F8 + 0x7E);
        fn_8001003C(0xC8, 0x1A0, 1, 0, 1, (1.0f), (0.0f), lbl_802758F8 + 0x90);
        fn_8001003C(0x50, 0x140, 1, 0, 1, (1.0f), (0.0f), lbl_802758F8 + 0xA4);
        fn_8001003C(0x38, 0x158, 1, 0, 1, (1.0f), (0.0f), lbl_802758F8 + 0xAE);
        fn_8001003C(0x38, 0x170, 1, 0, 1, (1.0f), (0.0f), lbl_802758F8 + 0xC0);
        fn_8001003C(0x50, 0x188, 1, 0, 1, (1.0f), (0.0f), lbl_802758F8 + 0xD1);
        fn_8001003C(0x38, 0x1A0, 1, 0, 1, (1.0f), (0.0f), lbl_802758F8 + 0xDD);
        fn_8000A258();
        fn_80009D74((0.0f), (0.0f), (10.0f), (1.0f));
        fn_8000A174(0, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((352.0f), (0.0f), (608.0f), (480.0f));
        fn_800076AC(0, 0, 0, 0xB4);
        fn_80007870((8.0f));
        fn_80007884();
    }
}

void fn_8012C21C(void *arg0);


void fn_8012C2CC(void *arg0);


void fn_8012C330(void *arg0);
#include "common.h"
#include "structs.h"

extern s32 lbl_80367A88;

