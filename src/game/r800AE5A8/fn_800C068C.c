#include "m2c_prelude.h"

extern u8 lbl_802EF4C8[];
extern u32 lbl_80367110;
extern u8 lbl_80284E78[];
extern u8 lbl_80284AC8[];
extern u8 lbl_8028D4F8[];
extern u8 lbl_80320040[];
extern void *lbl_80367848;
extern void *lbl_8036784C;
void fn_8002846C(void *);
void fn_80127AC4(void);
u8 *fn_8000C0C0(void *);
void fn_8000BF00(void *);
u8 *fn_8000CAA0(void *, void *);
void fn_800142D4(void *);
void *fn_801270A4(void);
void fn_8000C070(void *, s32);
void fn_80018AE4(void);
void fn_800C068C(void) {
    u8 *p;
    fn_8002846C(lbl_802EF4C8);
    fn_80127AC4();
    lbl_80367110 &= ~0x890;
    p = fn_8000C0C0(lbl_80284E78);
    if (lbl_80367848) {
        *(void **)(p + 4) = lbl_80367848;
    } else {
        fn_8000BF00(lbl_80284E78);
    }
    if (lbl_8036784C) {
        u8 *q = fn_8000CAA0(lbl_80284AC8, p);
        *(void **)(q + 4) = lbl_8036784C;
    }
    fn_800142D4(lbl_80320040);
    fn_8000C070(fn_8000CAA0(lbl_8028D4F8, fn_801270A4()), 0);
    fn_80018AE4();
}

extern u8 lbl_80284E30[];
extern char lbl_8026FC78[];
extern u8 lbl_80320080[];
u8 *fn_8000CAF0(void *, void *);
void *fn_8000BCA4(char *);
void fn_8000BD98(char *);
void fn_80018AF4(void);
void fn_800C0750(void) {
    u8 *p;
    lbl_80367110 |= 0x10;
    p = fn_8000C0C0(lbl_80284E78);
    lbl_80367848 = p ? *(void **)(p + 4) : 0;
    if (!p) {
        fn_8000CAF0(lbl_80284E30, fn_8000CAA0(lbl_80284E78, fn_8000BCA4(lbl_8026FC78 + 0x138)));
    }
    p = fn_8000C0C0(lbl_80284AC8);
    lbl_8036784C = p ? *(void **)(p + 4) : 0;
    fn_8000BD98(lbl_8026FC78 + 0xe3);
    fn_800142D4(lbl_80320080);
    fn_80018AF4();
}
