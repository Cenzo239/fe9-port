#include "m2c_prelude.h"

#if TARGET_PC
/* unit list links are 32-bit game pointers (x1a0 sat at 0x1A4 and the lists were read 8 bytes wide) */
struct Unit;
typedef ptr32<Unit> UnitP;
#else
struct Unit;
typedef Unit *UnitP;
#endif
struct Unit { u8 pad[0x184]; UnitP x184; u8 pad2[0x18]; u32 x1a0; };
struct List { UnitP head; UnitP x4; UnitP x8; UnitP xc; u8 pad[0x54]; };
struct Cnt { s32 count; u8 pad[0x20]; };
struct Glob { u8 pad[0x56]; s8 x56; u8 pad2[0x20]; };
struct Self { u8 pad[0x40]; void *x40; };
extern "C" {
extern List lbl_802CA264;
extern Cnt lbl_802EF4E0;
extern Glob lbl_80330708;
extern s16 lbl_80366E88;
extern u8 lbl_803671C0;
extern u32 lbl_80367110;
extern char lbl_80274508[];
extern u8 lbl_8032FF08[];
extern u8 lbl_802CA518[];
void fn_8011ACFC(void);
void fn_8003D60C(Unit *, s32);
s32 fn_80015680(List *);
void fn_800A8400(void);
void fn_8002297C(void *);
void fn_80161F7C(void);
void fn_8003F670(void *);
void fn_80018AE4(void);
void fn_80140304(Self *, s32);
void fn_801481CC(const char *, s32);
void fn_80148980(void *, s32);
void fn_80018B04(void);
}
static inline s32 Free(void) { s32 c = lbl_802EF4E0.count; return c - fn_80015680(&lbl_802CA264); }
static inline s16 Free16(void) { s32 c = lbl_802EF4E0.count; return c - fn_80015680(&lbl_802CA264); }
#if TARGET_PC /* the host TU wraps the file in extern "C": templates need C++ linkage */
extern "C++" {
#endif
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
#if TARGET_PC
}
#endif
extern "C" void fn_8011A184(Self *self) {
    Unit *u; Unit *n; Unit *n1; Unit *u1;
    for (u1 = lbl_802CA264.xc; u1 != 0; u1 = n1) { n1 = u1->x184; u1->x1a0 &= ~0x800; }
    fn_8011ACFC();
    for (u = lbl_802CA264.head; u != 0; u = n) {
        n = u->x184;
        if (u->x1a0 & 0x10000DC) {
            u->x1a0 &= ~0x10000DC;
            fn_8003D60C(u, 5);
        }
    }
    { s32 c = lbl_802EF4E0.count; lbl_80330708.x56 = Max((s16)(c - fn_80015680(&lbl_802CA264)), lbl_80366E88); }
    fn_800A8400();
    fn_8002297C(lbl_802CA518);
    fn_80161F7C();
    fn_8003F670(self->x40);
    while (lbl_803671C0) fn_80018AE4();
    if (self) fn_80140304(self, 0);
    if (!(lbl_80367110 & 0x10)) {
        fn_801481CC(lbl_80274508 + 0x2e9, 0xfa);
        fn_80148980(lbl_8032FF08, 0x1f4);
    }
    fn_80018B04();
}
