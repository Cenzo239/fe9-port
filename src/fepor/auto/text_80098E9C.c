// Segment 0x80098e9c-0x80099094 of fepor unit text_80098E9C (tools/carve.py).
// Segment 0x80098e9c-0x8009991c of fepor unit text_80098D30 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_803697DC;
#include "global.h"
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;

extern u8 lbl_80330708[1400];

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

#pragma scheduling reset

typedef struct {
    s32 x, y, z;
} Word3;

static inline void *get_280(void **handle) {
    void *t;

    t = *handle;
    if (t != NULL) {
        return *(void **)((u8 *)t + 0x280);
    }
    return NULL;
}


void fn_80098D30(void *arg0);


void fn_80098DA4(void);


void fn_80098E1C(s32 arg0);


void fn_80098E9C(void *arg0) {
    void *fn_80098140(void);
    u8 fn_8005F9B8(void *, s32);
    void *fn_80055204(void *, s32);
    void *fn_80053C30(void *, void *);
    void fn_800536CC(void *, void *);
    void fn_800536D8(void *, void *);
    void fn_8005366C(void *, s32, s16);
    void fn_800983E0(f32 *, void *);
    void fn_80052FB0(void *, f32 *, f32 *);
    void fn_8005306C(void *);
    s16 fn_80097740(void);
    void *fn_80098094(void);
    void *fn_8009809C(void);
    u8 fn_800537E8(void);
    u8 fn_8004BF80(void *);
    void fn_80184C7C(void *, s32, s32, s32);
    void fn_8000C188(void *);
    void fn_80098670(void);
    f32 posA[3];
    f32 posB[3];
    f32 tmpA[3];
    f32 tmpB[3];
    void *fx;
    void *data;
    void *self;
    u32 *input;
    void *unit;

    self = arg0;
    unit = fn_80098140();
    input = (u32 *)((u8 *)unit + 0x1C);
    if (fn_8005F9B8(input, 2) != 0) {
        fx = fn_80053C30(fn_80055204(*(void **)(*(void **)((u8 *)self + 0x38)), 0), self);
        data = *(void **)((u8 *)fx + 0x30);
        *(f32 *)((u8 *)data + 0x1C) = lbl_803697DC;
        fn_800536CC(fx, *(void **)(*(void **)((u8 *)self + 0x38)));
        fn_800536D8(fx, *(void **)(*(void **)((u8 *)self + 0x3C)));
        data = *(void **)((u8 *)fx + 0x30);
        *(void **)((u8 *)data + 0x40) = fn_80098670;
        data = *(void **)((u8 *)fx + 0x30);
        *(u32 *)((u8 *)data + 0x8) |= 0x200;
        fn_8005366C(fx, 0, *(s16 *)((u8 *)self + 0x46));
        switch (*(u8 *)((u8 *)self + 0x34)) {
        case 1:
            fn_800983E0(tmpA, *(void **)((u8 *)self + 0x38));
            posA[0] = tmpA[0];
            posA[1] = tmpA[1];
            posA[2] = tmpA[2];
            fn_800983E0(tmpB, *(void **)((u8 *)self + 0x3C));
            posB[0] = tmpB[0];
            posB[1] = tmpB[1];
            posB[2] = tmpB[2];
            fn_80052FB0(fx, posA, posB);
            break;
        }
        fn_8005306C(fx);
        *input |= 0x80;
        *(u8 *)((u8 *)self + 0x41) = *(u8 *)((u8 *)self + 0x41) - 1;
        if ((s8)*(u8 *)((u8 *)self + 0x41) > 0) {
            *(s16 *)((u8 *)self + 0x46) = fn_80097740();
            *(void **)((u8 *)self + 0x38) = fn_80098094();
            *(void **)((u8 *)self + 0x3C) = fn_8009809C();
            *(u8 *)((u8 *)self + 0x43) = 0;
        }
    }
    if (fn_8005F9B8(input, 8) != 0) {
        *input |= 0x40;
    }
    if ((*input & 0xC0) != 0 && fn_800537E8() == 0) {
        *input &= 0xFFFFFF3F;
    }
    if (fn_8004BF80(unit) != 0) {
        fn_80184C7C(unit, 8, 8, 0);
        fn_8000C188(self);
    }
}

void fn_80099094(void *arg0);
#pragma use_lmw_stmw on
void fn_8009933C(void *arg0);
#pragma use_lmw_stmw reset
void fn_8009991C(void *arg0);
#pragma optimization_level 3
void fn_80099994(void *arg0);
#pragma optimization_level reset
void fn_80099AD0(void *arg0);
#pragma use_lmw_stmw on
void fn_80099BF8(void *arg0);
#pragma use_lmw_stmw off
void fn_80099CA4(void *arg0);


void fn_80099D2C(void *arg0);


void fn_80099DC4(s32 arg0);


void fn_80099E54(void *arg0);


void fn_80099ED0(void *arg0);


void fn_80099EF4(void *arg0);


void fn_80099F20(void *arg0);


/* Face event-slot units toward each other and play their talk MU blend anims. */
void fn_80099FAC(s32 parent);
#pragma use_lmw_stmw on
void fn_8009A0A4(void *arg0, s16 arg1);

void fn_8009A514(void);


void fn_8009A54C(void);


void fn_8009A584(void);


void fn_8009A5BC(void);
