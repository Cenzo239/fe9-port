#include "m2c_prelude.h"

extern "C" {
extern u8 lbl_802842A4[];
extern u8 lbl_802842B8[];
extern u8 lbl_803206EC[];
extern void *lbl_80367840;
void fn_800C4588(void *);
void fn_800162B8(void);
void fn_800163F8(void);
void fn_80016180(void);
void fn_80023DC0(void);
}
struct MemBuf {
    void *x0; void *x4; u32 x8; u8 owns; void *vt;
    ~MemBuf() { vt = lbl_802842A4; if (owns) { fn_800C4588(x0); x0 = 0; owns = 0; } }
};
struct MemIn : MemBuf {
    ~MemIn() { vt = lbl_802842B8; }
};
extern "C" void *fn_8017A7D4(MemIn *, void *);
extern "C" void fn_80016628(MemIn *);
extern "C" void fn_800C2930(void *, MemIn *);
extern "C" s32 fn_800B7378(void) {
    fn_800162B8();
    {
    MemIn h;
    fn_8017A7D4(&h, lbl_80367840);
    fn_80016628(&h);
    fn_800C2930(lbl_803206EC, &h);
    fn_800163F8();
    fn_80016180();
    fn_800C4588(lbl_80367840);
    lbl_80367840 = 0;
    }
    return 1;
}
extern "C" s32 fn_800B7410(void) {
    fn_800162B8();
    {
    MemIn h;
    fn_8017A7D4(&h, lbl_80367840);
    fn_80016628(&h);
    fn_800C2930(lbl_803206EC, &h);
    fn_80023DC0();
    fn_800163F8();
    fn_80016180();
    fn_800C4588(lbl_80367840);
    lbl_80367840 = 0;
    }
    return 1;
}

/* in fn_800B7378.cpp */
