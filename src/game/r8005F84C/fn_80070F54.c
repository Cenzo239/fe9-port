#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* fn_80070F54: draws a unit-kind marker (three animated layers cycling every 8 frames, then three sprites
   picked from a 2x3 id table). Round 33 clean rewrite (C++ for the virtual GetZ call at vtable 0x6C; the id and
   offset tables are the TU template lbl_8026BB08 copied word by word, the frame counter lbl_80367348 has a lazy
   init guard). Matches with cflags_game. */

#pragma cplusplus on
struct Obj {
    u8 pad0[4];
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual f32 GetZ();
};
typedef struct Info { u8 pad0[0x13]; u8 kind; } Info;
typedef struct Unit { u8 pad0[0x28C]; Info *info; } Unit;

extern "C" {
void fn_8005AC24(void *arg0, s32 x, s32 y, s32 id);
void fn_800717EC(void *arg0, s32 color, s32 alpha, s32 texId, s32 flags, f32 x, f32 y, f32 z);
extern s32 lbl_8026BB08[0x1F];
extern u8 lbl_802F0308[0x48];
extern s32 lbl_80367348;
extern s8 lbl_8036734C;
}

extern "C" void fn_80070F54(Obj *obj, Unit *unit, f32 x, f32 y) {
    Info **pinfo;
    u32 frame;
    s32 iy;
    s32 *tbl;
    s8 row;
    u8 kind;
    s32 ox[9];
    s32 *tmpl;
    s32 col;
    s32 ids[2][3];
    s32 oy[9];

    row = -1;
    col = 0;
    tmpl = lbl_8026BB08;
    ids[0][0] = tmpl[7];
    ids[0][1] = tmpl[8];
    ids[0][2] = tmpl[9];
    ids[1][0] = tmpl[10];
    ids[1][1] = tmpl[11];
    ids[1][2] = tmpl[12];
    if (unit == NULL) {
        return;
    }
    pinfo = &unit->info;
    if (pinfo == NULL) {
        return;
    }
    if (*pinfo != NULL) {
        kind = (*pinfo)->kind;
    } else {
        kind = 0xC;
    }
    switch ((s8)(u8)kind) {
    case 0: row = 0; col = 0; break;
    case 2: row = 0; col = 1; break;
    case 1: row = 0; col = 2; break;
    case 4: row = 1; col = 0; break;
    case 6: row = 1; col = 1; break;
    case 5: row = 1; col = 2; break;
    }
    if (row == -1) {
        return;
    }
    fn_800717EC(obj, 1, 0xFF, 0x39, 0, x, y, obj->GetZ());
    ox[0] = tmpl[13];
    ox[1] = tmpl[14];
    ox[2] = tmpl[15];
    ox[3] = tmpl[16];
    ox[4] = tmpl[17];
    ox[5] = tmpl[18];
    ox[6] = tmpl[19];
    ox[7] = tmpl[20];
    ox[8] = tmpl[21];
    oy[0] = tmpl[22];
    oy[1] = tmpl[23];
    oy[2] = tmpl[24];
    oy[3] = tmpl[25];
    oy[4] = tmpl[26];
    oy[5] = tmpl[27];
    oy[6] = tmpl[28];
    oy[7] = tmpl[29];
    oy[8] = tmpl[30];
    if (!lbl_8036734C) {
        lbl_80367348 = 0;
        lbl_8036734C = 1;
    }
    lbl_80367348++;
    lbl_80367348 %= 24;
    frame = lbl_80367348 / 8;
    fn_800717EC(obj, 1, 0xFF, 0x3A, 0, x + ox[frame], y + oy[frame], obj->GetZ() - 1.0f);
    fn_800717EC(obj, 1, 0xFF, 0x3B, 0, x + ox[frame + 3], y + oy[frame + 3], obj->GetZ() - 1.0f);
    fn_800717EC(obj, 1, 0xFF, 0x3C, 0, x + ox[frame + 6], y + oy[frame + 6], obj->GetZ() - 1.0f);
    tbl = ids[row];
    fn_8005AC24(lbl_802F0308, 15.0f + x, y - 9.0f, tbl[col]);
    fn_8005AC24(lbl_802F0308, 38.0f + x, iy = 30.0f + y, tbl[(col + 1) % 3]);
    fn_8005AC24(lbl_802F0308, x - 7.0f, iy, tbl[(col + 2) % 3]);
}
#pragma use_lmw_stmw reset
