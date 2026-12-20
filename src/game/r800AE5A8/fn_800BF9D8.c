#include "m2c_prelude.h"

static void pool_(const char **p) {
*p = /* +0x000 */ "-";
*p = /* +0x002 */ "C";
*p = /* +0x004 */ "B";
*p = /* +0x006 */ "A";
*p = /* +0x008 */ "\x82""\xc8""\x82""\xb5""";
*p = /* +0x00D */ "\x83""v\x83""\x8c""\x83""C\x83""\x84""\x81""[";
*p = /* +0x018 */ "\x82""b\x82""o";
*p = /* +0x01D */ "Terminate";
*p = /* +0x027 */ "Skip";
*p = /* +0x02C */ "Opened";
*p = /* +0x033 */ "Mine";
*p = /* +0x038 */ "Fragile";
*p = /* +0x040 */ "Unused";
*p = /* +0x047 */ "Torch";
*p = /* +0x04D */ "Shooter";
*p = /* +0x055 */ "Unused2";
*p = /* +0x05D */ "Pit";
*p = /* +0x061 */ "Rock";
*p = /* +0x066 */ "Tmp";
*p = /* +0x06A */ "DoorOpened";
*p = /* +0x075 */ "RoofOpened";
*p = /* +0x080 */ "TBoxOpened";
*p = /* +0x08B */ "VillageVisited";
*p = /* +0x09A */ "VillageDestroyed";
*p = /* +0x0AB */ "FalledPit";
*p = /* +0x0B5 */ "FalledRock";
*p = /* +0x0C0 */ "Animated";
*p = /* +0x0C9 */ "Hide";
*p = /* +0x0CE */ "E_EventCancelFadeOut";
*p = /* +0x0E3 */ "E_Event";
*p = /* +0x0EB */ "E_EventCaller";
*p = /* +0x0F9 */ "gf_gameover";
*p = /* +0x105 */ "gf_complete";
*p = /* +0x111 */ "E_BMapPlph";
*p = /* +0x11C */ "gf_canceled";
}
typedef struct Unit { u8 pad[0x188]; void *x188; u8 pad2[0x30]; u8 x1bc[4]; } Unit;
u8 fn_800BDD08(void *, const char *);
void fn_800BDC68(void *, const char *);
u8 fn_80105BC0(void *, s32);
void *fn_800A8704(void *);
void *fn_8000D354(void *);
void fn_8011D908(void *, void *);
extern u8 lbl_80330708[];
extern u8 lbl_80330EAC[];
static inline u8 G(u8 *g) { if (!(*(u32 *)(g + 0xcac) & 0x1000)) return 0; return 1;}
static inline Unit *U(u8 *g) { return *(Unit **)(g + 0x280); }
s32 fn_800BF9D8(void *proc) {
    Unit *u;
    void *r;
    u8 *t;
if (!G(lbl_80330EAC)) return 0;
    u = U(lbl_80330EAC);
    if (fn_80105BC0(u->x1bc, 0x54)) {
        t = lbl_80330708 + 0xb4;
        if (fn_800BDD08(t, "gf_triA")) return 0;
        fn_800BDC68(t, "gf_triA");
    }
    if (fn_80105BC0(u->x1bc, 0x55)) {
        t = lbl_80330708 + 0xb4;
        if (fn_800BDD08(t, "gf_triB")) return 0;
        fn_800BDC68(t, "gf_triB");
    }
    r = fn_800A8704(u->x188);
    if (fn_8000D354(r) == 0) return 0;
    fn_8011D908(r, proc);
    return 1;
}
