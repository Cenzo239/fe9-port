// Cut from fepor-decomp unit auto__text_80098D30.c (tools/cut_fepor.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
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


void fn_80098E9C(void *arg0);


void fn_80099094(void *arg0);
#pragma push
#pragma use_lmw_stmw on
void fn_8009933C(void *self);
#pragma pop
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
void fn_8009A0A4(void *arg0, s16 arg1) {
    s32 fn_800970C8(s16);
    s32 fn_800971F8(s16);
    void fn_800983E0(void *, void *);
    u8 fn_80096C18(void);
    void fn_80147548(void *, void *, s32);
    void fn_80048E08(void *, void *, void *, s32);
    void **fn_800984FC(void **);
    void fn_80184C7C(void *, s32, s32, s32);
    void fn_80184BE8(void *, s32, s32, s32);
    void fn_80184688(void *, s32, s32, void *);
    void fn_8018CFA4(s32, s32, s32, s32, void *);
    void fn_80025624(s32, s32);
    void fn_8017E2BC(void);
    void *fn_80095934(void *, s32, s32);
    void *fn_80053C30(void *, void *);
    void fn_800536B0(void *, f32, f32, f32);
    void fn_800536CC(void *, void *);
    void fn_800536D8(void *, void *);
    void fn_8005306C(void *);
    extern u8 lbl_8026D230[];
    extern s32 lbl_80367240;
    extern s32 lbl_803697D8;
    Word3 pos;
    Word3 sp78;
    Word3 sp6C;
    Word3 sp60;
    Word3 sp54;
    Word3 sp48;
    Word3 sp3C;
    Word3 sp30;
    Word3 sp24;
    Word3 sp18;
    Word3 spC;
    s32 sp8;
    s32 kind;
    s32 flags;
    void *tmp;
    void *created;
    void **pp;
    s32 mode;
    u8 item;

    kind = fn_800970C8(arg1);
    flags = fn_800971F8(arg1);
    fn_800983E0(&sp78, M2C_FIELD(arg0, void **, 0x3C));
    mode = M2C_FIELD(arg0, u8 *, 0x34);
    pos = sp78;
    switch (mode) {
    case 1:
        if (fn_80096C18() != 0) {
            sp6C = pos;
            fn_80147548(lbl_8026D230 + 0x124, &sp6C, 0x64);
        } else {
            sp60 = pos;
            fn_80147548(lbl_8026D230 + 0x140, &sp60, 0x64);
        }
        if (M2C_FIELD(arg0, void **, 0x30) != NULL) {
            sp8 = lbl_803697D8;
            fn_80048E08(M2C_FIELD(arg0, void **, 0x30), arg0, &sp8, 2);
        }
        break;
    default:
        if (fn_80096C18() != 0) {
            sp54 = pos;
            fn_80147548(lbl_8026D230 + 0x155, &sp54, 0x64);
        } else {
            tmp = *fn_800984FC(M2C_FIELD(arg0, void **, 0x38));
            if (tmp != NULL) {
                item = M2C_FIELD(tmp, u8 *, 0x12);
            } else {
                item = 0xC;
            }
            switch (item) {
            case 1:
            case 3:
                sp48 = pos;
                fn_80147548(lbl_8026D230 + 0x16C, &sp48, 0x64);
                break;
            case 0:
            case 2:
            case 8:
                if (M2C_FIELD(arg0, u8 *, 0x41) & 1) {
                    sp3C = pos;
                    fn_80147548(lbl_8026D230 + 0x183, &sp3C, 0x64);
                } else {
                    sp30 = pos;
                    fn_80147548(lbl_8026D230 + 0x104, &sp30, 0x64);
                }
                break;
            default:
                sp24 = pos;
                fn_80147548(lbl_8026D230 + 0x104, &sp24, 0x64);
                break;
            }
        }
        pp = M2C_FIELD(arg0, void ***, 0x3C);
        if (get_280(pp) != NULL) {
            pp = M2C_FIELD(arg0, void ***, 0x3C);
            fn_80184C7C(get_280(pp), 9, 2, 0);
            fn_80184BE8(get_280(M2C_FIELD(arg0, void ***, 0x3C)), 8, 8, 0);
            fn_80184688(get_280(M2C_FIELD(arg0, void ***, 0x3C)), 1, 2, arg0);
        }
        break;
    }
    if (flags & 0xFFC00000) {
        sp18 = pos;
        fn_80147548(lbl_8026D230 + 0x196, &sp18, 0x64);
    } else if (kind == 0x51) {
        spC = pos;
        fn_80147548(lbl_8026D230 + 0x1AE, &spC, 0x64);
    }
    if (kind == 0x51) {
        fn_8018CFA4(0x3C, 6, 2, 0, arg0);
        fn_80025624(lbl_80367240, 0x10);
        fn_8017E2BC();
    } else {
        fn_8018CFA4(0xF, 6, 2, 0, arg0);
        fn_80025624(lbl_80367240, 8);
    }
    tmp = fn_80095934(M2C_FIELD(arg0, void **, 0x38), kind, flags);
    if (tmp != NULL) {
        created = fn_80053C30(tmp, arg0);
        mode = M2C_FIELD(arg0, u8 *, 0x34);
        switch (mode) {
        case 1:
            fn_800536B0(created, *(f32 *)&pos.x, *(f32 *)&pos.y, *(f32 *)&pos.z);
            break;
        default:
            fn_800536CC(created, *M2C_FIELD(arg0, void ***, 0x38));
            fn_800536D8(created, *M2C_FIELD(arg0, void ***, 0x3C));
            fn_8005306C(created);
            break;
        }
    }
}
void fn_8009A514(void);


void fn_8009A54C(void);


void fn_8009A584(void);


void fn_8009A5BC(void);
