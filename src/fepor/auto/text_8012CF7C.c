// Segment 0x8012cf7c-0x8012d554 of fepor unit text_8012C3D0 (tools/carve.py).
/* Functions from 0x8012C3D0 to 0x8013275C, found by decomp-toolkit. */
#include "common.h"


#include "global.h"
extern f64 lbl_8036A4F0;
extern f64 lbl_8036A4F8;
#include "unit.h"
#pragma cplusplus on
struct UnitListDrawablePanel {
    u8 pad[0x24];
    s16 offsets[20];
    virtual void *getDrawable(void *, s32);
};
#pragma cplusplus reset

f32 lbl_8036A500 = 300.0f;
f32 lbl_8036A50C = 1.0f;
f32 lbl_8036A510 = 0.0f;
f32 lbl_8036A514 = 288.0f;
f32 lbl_8036A518 = 24.0f;

s32 fn_8012C3D0(void);


s32 fn_8012C3D8(void);


s32 fn_8012C3E0(void);
#pragma cplusplus on
extern "C" void fn_8012C3E8(void *arg0);
#pragma cplusplus reset
char *fn_8012C414(void);


void *fn_8012C460(void);


s32 fn_8012C470(void);


char *fn_8012C4F0(void);


void *fn_8012C53C(void);


s32 fn_8012C54C(void);


char *fn_8012C5CC(void);


void *fn_8012C618(void);


s32 fn_8012C628(void);


char *fn_8012C6A8(void);


void *fn_8012C6F0(void);


s32 fn_8012C700(void);


void fn_8012C788(s32 arg0, s32 arg1);


void fn_8012C7C8(s32 arg0, s32 arg1);


/* Refresh the select-menu help banner text from mode and whether a row is selected. */
void fn_8012C808(void *proc);


void fn_8012C964(s32 arg0);


void fn_8012C9A0(s32 arg0);


s32 fn_8012C9E8(s32 unused, void *arg1);


void fn_8012C9FC(s32 arg0, s32 arg1);


extern u8 lbl_80290E88[16];
void fn_8012CA40(s32 arg0);


void fn_8012CA6C(void *arg0);


void fn_8012CC0C(void *arg0);


void fn_8012CCA4(void *arg0);


void fn_8012CE34(void *proc);
#pragma cplusplus on
extern "C" void fn_8012CF7C(void *arg0) {
    void fn_8000C070(void*, u32);
    void fn_8000C188(void *);
    void fn_80057E6C(void *);
    void fn_801305F8(void *);
    void fn_801475FC(void *, s32);
    f32 fn_8005A028(s32, f32, f32, f32, f32);
    u8 fn_80166D8C(void *);
    void fn_801673D0(void *);
    void fn_80167190(void *, s32, f32, f32);
    void fn_8016758C(void *, void *, s32, f32, f32);
    extern u8 lbl_80275AC0[];
    extern u8 lbl_80330D68[];
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;
    extern f32 lbl_8036A4E8;

    struct Obj {
        u8 pad[0x4C];
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual s32 v2(s32) = 0;
    };

    long pressed;
    u32 trig;
    u8 col_u;
    s16 xpos;
    s8 col;
    u32 cur;
    u32 text;
    u32 prev;
    s32 sel;
    u8 flag;
    u8 *base;
    u8 idx;
    u8 fr;
    void **table;
    unsigned int a;
    register unsigned long b;
    u32 *pad;
    register Obj *item;
    register void *self;
    u8 *entry;
    u8 *str;

    self = arg0;
    pad = (u32 *)lbl_80367240;
    cur = pad[1];
    prev = pad[2];
    trig = pad[3];
    pressed = cur & (prev ^ cur);

    if (pressed & 0x800) {
        if (fn_80166D8C(lbl_80330D68) == 0) {
            table = *(void ***)((u8 *)self + 0x38);
            col_u = *((u8 *)self + 0x65);
            item = (Obj *)table[*((u8 *)self + 0x63)];
            col = (s8)col_u;
            base = (u8 *)item;
            base += col * 2;
            xpos = *(s16 *)(base + 0x38);
            text = item->v2(col);
            fn_8016758C(lbl_80330D68, self, text, (f32)xpos, lbl_8036A4E8);
            *(s32 *)lbl_80330D68 |= lbl_80368DC4;
        } else {
            fn_801673D0(lbl_80330D68);
        }
    }

    if (trig & 0x04000004) {
        fn_8000C188(self);
        fn_801475FC(lbl_80275AC0 + 0xDB, 0x64);
        fn_801673D0(lbl_80330D68);
        return;
    }

    if (trig & 0x01000001) {
        if ((s8)*((u8 *)self + 0x65) == 0) {
            if (*((u8 *)self + 0x64) == 0) {
                if (*((u8 *)self + 0x63) == 0) {
                    flag = 0;
                } else {
                    *((u8 *)self + 0x63) = *((u8 *)self + 0x63) - 1;
                    if ((s8)*((u8 *)self + 0x62) < 0) {
                        table = *(void ***)((u8 *)self + 0x38);
                        entry = (u8 *)table[*((u8 *)self + 0x63)];
                        *((u8 *)self + 0x65) = entry[0x21] - 1;
                    } else {
                        *((u8 *)self + 0x65) = 0;
                    }
                    goto anim_left;
                }
            } else {
            anim_left:
                *((u8 *)self + 0x64) = *((u8 *)self + 0x64) + 1;
                idx = *((u8 *)self + 0x63);
                fr = *((u8 *)self + 0x64);
                a = (idx + 1) * 0x120;
                b = idx * 0x120;
                *(s16 *)((u8 *)self + 0x68) = (s16)fn_8005A028(2, (f32)a, (f32)b, (16.0f), (f32)fr);
                if (*((u8 *)self + 0x64) == 0x10) {
                    *((u8 *)self + 0x64) = 0;
                    if ((s8)*((u8 *)self + 0x62) < 0) {
                        fn_8000C070(self, 6);
                    } else {
                        fn_8000C070(self, 1);
                    }
                }
                flag = 1;
            }
            if (flag) {
                fn_801475FC(lbl_80275AC0 + 0xFC, 0x64);
                fn_80057E6C(*(void **)((u8 *)self + 0x44));
                fn_8000C070(self, 4);
            }
        } else {
            *((u8 *)self + 0x65) = *((u8 *)self + 0x65) - 1;
            str = lbl_80275AC0 + 0x118;
            fn_801475FC(str, 0x64);
        }
        if (fn_80166D8C(lbl_80330D68) != 0) {
            table = *(void ***)((u8 *)self + 0x38);
            col_u = *((u8 *)self + 0x65);
            item = (Obj *)table[*((u8 *)self + 0x63)];
            col = (s8)col_u;
            base = (u8 *)item;
            base += col * 2;
            register xpos = *(s16 *)(base + 0x38);
            text = item->v2(col);
            fn_80167190(lbl_80330D68, text, (f32)xpos, lbl_8036A4E8);
        }
    } else if (trig & 0x02000002) {
        idx = *((u8 *)self + 0x63);
        table = *(void ***)((u8 *)self + 0x38);
        col_u = *((u8 *)self + 0x65);
        entry = (u8 *)table[idx];
        col = (s8)col_u;
        if (col == (s32)(entry[0x21] - 1)) {
            if (*((u8 *)self + 0x64) == 0) {
                if (idx == (s32)(*((u8 *)self + 0x6D) - 1)) {
                    flag = 0;
                } else {
                    *((u8 *)self + 0x63) = idx + 1;
                    *((u8 *)self + 0x65) = 0;
                    goto anim_right;
                }
            } else {
            anim_right:
                *((u8 *)self + 0x64) = *((u8 *)self + 0x64) + 1;
                idx = *((u8 *)self + 0x63);
                fr = *((u8 *)self + 0x64);
                a = (idx - 1) * 0x120;
                b = idx * 0x120;
                *(s16 *)((u8 *)self + 0x68) = (s16)fn_8005A028(2, (f32)a, (f32)b, (16.0f), (f32)fr);
                if (*((u8 *)self + 0x64) == 0x10) {
                    *((u8 *)self + 0x64) = 0;
                    if ((s8)*((u8 *)self + 0x62) < 0) {
                        fn_8000C070(self, 6);
                    } else {
                        fn_8000C070(self, 1);
                    }
                }
                flag = 1;
            }
            if (flag) {
                fn_801475FC(lbl_80275AC0 + 0xFC, 0x64);
                fn_80057E6C(*(void **)((u8 *)self + 0x48));
                fn_8000C070(self, 5);
            }
        } else {
            *((u8 *)self + 0x65) = col + 1;
            str = lbl_80275AC0 + 0x118;
            fn_801475FC(str, 0x64);
        }
        if (fn_80166D8C(lbl_80330D68) != 0) {
            table = *(void ***)((u8 *)self + 0x38);
            col_u = *((u8 *)self + 0x65);
            item = (Obj *)table[*((u8 *)self + 0x63)];
            col = (s8)col_u;
            base = (u8 *)item;
            base += col * 2;
            register xpos = *(s16 *)(base + 0x38);
            text = item->v2(col);
            fn_80167190(lbl_80330D68, text, (f32)xpos, lbl_8036A4E8);
        }
    } else if (pressed & 0x100) {
        sel = (s8)*((u8 *)self + 0x65) + *((u8 *)self + 0x63) * 0xA;
        if ((s32)*((u8 *)self + 0x66) == sel) {
#pragma global_optimizer off
            *((u8 *)self + 0x67) *= -1;
#pragma global_optimizer reset
        } else {
            *((u8 *)self + 0x66) = (u8)sel;
            *((u8 *)self + 0x67) = 1;
        }
        fn_801305F8(self);
        fn_801475FC(lbl_80275AC0 + 0x134, 0x64);
    } else if (pressed & 0x200) {
        if (fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else {
            fn_8000C070(self, 0);
        }
    }
}
#pragma cplusplus reset

s32 fn_8012D554(void);


void fn_8012D55C(void *proc);


void fn_8012D6A4(void *arg0);


s32 fn_8012DC74(void *arg0);


s32 fn_8012DD94(void *arg0);


void fn_8012DED8(void *arg0);


void fn_8012DF40(void *arg0);
#pragma use_lmw_stmw on
void fn_8012DFA8(void *arg0);
#pragma global_optimizer off
void fn_8012EF04(void *arg0);


void fn_8012EF5C(void *arg0, void *arg1, s32 arg2);
#pragma cplusplus on
#pragma cplusplus reset


void fn_8012F154(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y);
#pragma cplusplus on
#pragma cplusplus reset
#pragma global_optimizer on
s32 fn_8012F26C(void);


/* Draw a translucent fill for the unit-list body at (x, y), height = rowCount*24. */
void fn_8012F274(void *panel, void *tex, f32 x, f32 y);
#pragma cplusplus on
extern "C" void fn_8012F360(void *arg0);
#pragma cplusplus reset

void fn_8012F5A8(s32 unused0, s32 unused1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5);
#pragma use_lmw_stmw on
void fn_8012F5CC(void *arg0);
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8012FA3C(void *arg0);
#pragma cplusplus reset

/* Draw the unit-list panel frame and scrolled body at (x, y). */
void fn_8012FE1C(void *panel, void *tex, f32 x, f32 y);
#pragma use_lmw_stmw on
void fn_8012FF60(void *arg0);
#pragma use_lmw_stmw reset

void fn_801302C0(void);
#pragma cplusplus reset
#pragma use_lmw_stmw on
void fn_801302F4(void *arg0);
#pragma cplusplus on
extern "C" void fn_801305F8(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

s32 fn_80130858(void);


void fn_80130860(void);


void fn_80130890(void);


void fn_801308C0(void);


void fn_801308F0(void);


void fn_80130920(void);


void fn_80130950(void *unused, void *arg1, f32 farg0, f32 farg1);


s32 fn_80130A40(void *arg0, void *arg1, s32 arg2);


void *fn_80130AE4(void *unused, s32 arg1);


void fn_80130B10(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


void *fn_80130B68(void *buf, void *entry, s32 kind);


s32 fn_80130C54(s32 unused, void *arg1, s32 arg2);


void *fn_80130CB0(void *unused, s32 arg1);


void fn_80130CDC(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


void fn_80130D34(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y);


char *fn_80130E4C(char *buf, void **pUnit, u32 kind);


extern u16 jumptable_802911EC[];
s32 fn_80131020(void *menu, void *entry, u32 col);


void *fn_801310F4(s32 arg0, u32 arg1);


void fn_801311A4(s32 unused,s32 index,s32 *left,s32 *top,s32 *right,s32 *bottom);


void *fn_80131308(void *arg0, void **arg1, s32 arg2);


extern s32 fn_8010424C(void*);
s32 fn_80131464(s32 unused, void **arg1, s32 arg2);


void *fn_801314DC(void *unused, s32 arg1);


void fn_80131524(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


void *fn_801315B0(void *arg0,void *arg1,s32 index);


s32 fn_80131714(void *arg0, u8 *arg1, u32 arg2);


void *fn_801317B0(s32 arg0, s32 arg1);


/* Return the atlas UV rect for select-menu icon index. */
void fn_80131854(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_8013196C(void *arg0,void *arg1,s32 arg2);


s32 fn_80131AA8(s32 arg0, void *arg1, s32 arg2);


void *fn_80131B24(s32 arg0, s32 arg1);


/* Write the atlas left/top/right/bottom for select-menu combat icon index 0-4. */
void fn_80131B9C(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


char *fn_80131C78(char *buf, void **pUnit, u32 kind);


s32 fn_80131F70(void *arg0, void *arg1, u32 arg2);


void *fn_80132018(s32 arg0, u32 arg1);


void fn_801320B8(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_801321F4(void *arg0,void **arg1,s32 arg2);


s32 fn_8013236C(s32 unused, void **arg1, s32 arg2);


void *fn_80132414(s32 arg0, s32 arg1);


/* Write the atlas left/top/right/bottom for select-menu stat icon index 0-5. */
void fn_801324A0(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_801325A8(s32 unused, void **arg1, s32 arg2);
#pragma peephole off
s32 fn_80132624(s32 unused, void **arg1, s32 arg2);
#pragma peephole reset
void *fn_80132688(void *unused, s32 arg1);


void fn_801326D0(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


extern f32 lbl_8036A500;
extern f32 lbl_8036A50C;
extern f32 lbl_8036A510;
extern f64 lbl_8036A4F0;
extern f64 lbl_8036A4F8;
extern u8 lbl_80275AC0[];
extern u32 jumptable_8029137C[];
extern u8 lbl_80275AC0[];
