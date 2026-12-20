// Segment 0x80131c78-0x801321f4 of fepor unit text_8012C3D0 (tools/carve.py).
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
extern "C" void fn_8012CF7C(void *arg0);
#pragma global_optimizer off
#pragma global_optimizer reset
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


char *fn_80131C78(char *buf, void **pUnit, u32 kind) {
    s32 fn_8003B258(void *);
    s32 fn_8003AFA0(void *);
    s32 fn_8003AF28(void *);
    s32 fn_8003AEB0(void *);
    s32 fn_8003ACF8(void *);
    s32 fn_8003AA40(void *);
    s32 fn_8003A778(void *);
    int sprintf(char *, const char *, ...);
    extern u8 lbl_80275AC0[];
    void *unit;
    u8 *cls;
    s8 val;

    unit = *pUnit;
    cls = *(u8 **)((u8 *)unit + 0x18c);

    switch (kind) {
    case 0:
        return NULL;
    case 1:
        val = fn_8003B258(unit);
        if (val >= (s8)cls[0x4d]) {
            sprintf(buf, (char *)lbl_80275AC0 + 0x41b,
                    (char *)lbl_80275AC0 + 0x423, val,
                    (char *)lbl_80275AC0 + 0x428);
        } else {
            sprintf(buf, (char *)lbl_80275AC0 + 0x33c, val);
        }
        break;
    case 2:
        val = fn_8003AFA0(unit);
        if (val >= (s8)cls[0x4e]) {
            sprintf(buf, (char *)lbl_80275AC0 + 0x41b,
                    (char *)lbl_80275AC0 + 0x423, val,
                    (char *)lbl_80275AC0 + 0x428);
        } else {
            sprintf(buf, (char *)lbl_80275AC0 + 0x33c, val);
        }
        break;
    case 3:
        val = fn_8003AF28(unit);
        if (val >= (s8)cls[0x4f]) {
            sprintf(buf, (char *)lbl_80275AC0 + 0x41b,
                    (char *)lbl_80275AC0 + 0x423, val,
                    (char *)lbl_80275AC0 + 0x428);
        } else {
            sprintf(buf, (char *)lbl_80275AC0 + 0x33c, val);
        }
        break;
    case 4:
        val = fn_8003AEB0(unit);
        if (val >= (s8)cls[0x50]) {
            sprintf(buf, (char *)lbl_80275AC0 + 0x41b,
                    (char *)lbl_80275AC0 + 0x423, val,
                    (char *)lbl_80275AC0 + 0x428);
        } else {
            sprintf(buf, (char *)lbl_80275AC0 + 0x33c, val);
        }
        break;
    case 5:
        val = fn_8003ACF8(unit);
        if (val >= 0x28) {
            sprintf(buf, (char *)lbl_80275AC0 + 0x41b,
                    (char *)lbl_80275AC0 + 0x423, val,
                    (char *)lbl_80275AC0 + 0x428);
        } else {
            sprintf(buf, (char *)lbl_80275AC0 + 0x33c, val);
        }
        break;
    case 6:
        val = fn_8003AA40(unit);
        if (val >= (s8)cls[0x52]) {
            sprintf(buf, (char *)lbl_80275AC0 + 0x41b,
                    (char *)lbl_80275AC0 + 0x423, val,
                    (char *)lbl_80275AC0 + 0x428);
        } else {
            sprintf(buf, (char *)lbl_80275AC0 + 0x33c, val);
        }
        break;
    case 7:
        val = fn_8003A778(unit);
        if (val >= (s8)cls[0x53]) {
            sprintf(buf, (char *)lbl_80275AC0 + 0x41b,
                    (char *)lbl_80275AC0 + 0x423, val,
                    (char *)lbl_80275AC0 + 0x428);
        } else {
            sprintf(buf, (char *)lbl_80275AC0 + 0x33c, val);
        }
        break;
    }
    return buf;
}

s32 fn_80131F70(void *arg0, void *arg1, u32 arg2) {
    s32 fn_8003B258(void *);
    s32 fn_8003AFA0(void *);
    s32 fn_8003AF28(void *);
    s32 fn_8003AEB0(void *);
    s32 fn_8003ACF8(void *);
    s32 fn_8003AA40(void *);
    s32 fn_8003A778(void *);
    void *p;

    p = *(void **)arg1;
    switch (arg2) {
    case 0:
        return -(s32)*(u16 *)((u8 *)*(void **)((u8 *)p + 0x188) + 0x5A);
    case 1:
        return (s8)fn_8003B258(p);
    case 2:
        return (s8)fn_8003AFA0(p);
    case 3:
        return (s8)fn_8003AF28(p);
    case 4:
        return (s8)fn_8003AEB0(p);
    case 5:
        return (s8)fn_8003ACF8(p);
    case 6:
        return (s8)fn_8003AA40(p);
    case 7:
        return (s8)fn_8003A778(p);
    default:
        return 0;
    }
}

void *fn_80132018(s32 arg0, u32 arg1) {
    extern u8 lbl_80275AC0[];
    switch (arg1) {
    case 1:
        return &lbl_80275AC0[0x42B];
    case 2:
        return &lbl_80275AC0[0x43E];
    case 3:
        return &lbl_80275AC0[0x452];
    case 4:
        return &lbl_80275AC0[0x466];
    case 5:
        return &lbl_80275AC0[0x47B];
    case 6:
        return &lbl_80275AC0[0x48F];
    case 7:
        return &lbl_80275AC0[0x4A2];
    case 0:
    default:
        return &lbl_80275AC0[0x247];
    }
}

void fn_801320B8(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom)
{
 switch(index) {
case 0: *left=0; *top=0; *right=0x30; *bottom=20; return;
case 1: *left=0; *top=120; *right=0x30; *bottom=140; return;
case 2: *left=0; *top=140; *right=0x30; *bottom=160; return;
case 3: *left=0; *top=160; *right=0x30; *bottom=180; return;
case 4: *left=0; *top=180; *right=0x30; *bottom=200; return;
case 5: *left=0; *top=200; *right=0x30; *bottom=220; return;
case 6: *left=0; *top=220; *right=0x30; *bottom=240; return;
case 7: *left=0; *top=240; *right=0x30; *bottom=260; return;
}
}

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
