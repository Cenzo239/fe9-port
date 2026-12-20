// Segment 0x80099bf8-0x8009a0a4 of fepor unit text_80098D30 (tools/carve.py).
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

 void *get_280(void **handle);


void fn_80098D30(void *arg0);


void fn_80098DA4(void);


void fn_80098E1C(s32 arg0);


void fn_80098E9C(void *arg0);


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
void fn_80099BF8(void *arg0) {
    s32 fn_800971F8(s16);
    s32 fn_80096EEC(s32 *, s32);
    void *fn_8000CAA0(void *, void *);
    void fn_8000C070(void *, s32);
    extern u8 lbl_80289C38[];
    s32 buf[19];
    s32 flags;
    s32 count;
    void *chain;
    s32 i;
    s32 val;
    void *obj;

    flags = fn_800971F8(*(s16 *)((u8 *)arg0 + 0x46));
    count = fn_80096EEC(buf, flags);
    chain = arg0;
    for (i = 0; i < count; i++) {
        val = buf[count - (i + 1)];
        if (val != 0x40000) {
            obj = fn_8000CAA0(lbl_80289C38, chain);
            *(s32 *)((u8 *)obj + 0x60) = val;
            chain = obj;
        }
    }
    if (flags & 2) {
        fn_8000C070(arg0, 6);
    }
}
#pragma use_lmw_stmw off
void fn_80099CA4(void *arg0) {
    void *fn_80095BB0(s32);
    void *fn_80095FF8(s32);
    void fn_80095D1C(s32);
    void *fn_80053AE8(void *, void *);
    void fn_800536CC(void *, s32);
    void fn_8005306C(void *);

    void *temp_r29;
    void *temp_r30;
    void *temp_r31;
    void *temp_r30_2;

    temp_r29 = arg0;
    temp_r31 = fn_80095BB0(*(s32 *)((u8 *)arg0 + 0x60));
    if (temp_r31 != NULL) {
        temp_r30 = fn_80095FF8(*(s32 *)((u8 *)temp_r29 + 0x60));
        fn_80095D1C(*(s32 *)((u8 *)temp_r29 + 0x60));
        if (temp_r30 != NULL) {
            temp_r30_2 = fn_80053AE8(temp_r30, temp_r29);
            fn_800536CC(temp_r30_2, *(s32 *)temp_r31);
            fn_8005306C(temp_r30_2);
        }
    }
}

void fn_80099D2C(void *arg0) {
    M2C_UNK ConsoleSetVisible(M2C_UNK);
    *(u8 *)((char *)arg0 + 0x42) = (u8)(*(u8 *)((char *)arg0 + 0x42) + 1);
    if ((s8)*(u8 *)((char *)arg0 + 0x42) >= 0xA) {
        ConsoleSetVisible(0);
        fn_8000C070(arg0, 7);
        return;
    }
    if ((s8)*(u8 *)((char *)arg0 + 0x43) != 0) {
        ConsoleSetVisible(0);
    }
    if ((s8)*(u8 *)((char *)arg0 + 0x41) > 0) {
        fn_8000C070(arg0, 1);
        return;
    }
    fn_8000C070(arg0, 0);
}

void fn_80099DC4(s32 arg0) {
    M2C_UNK fn_8000C070(s32, M2C_UNK);
    s32 fn_80096D64();
    s32 temp_r3;

    temp_r3 = fn_80096D64();
    switch (temp_r3) {
    case 0:
        fn_8000C070(arg0, 3);
        return;
    case 1:
        fn_8000C070(arg0, 2);
        return;
    case 2:
        fn_8000C070(arg0, 4);
        return;
    case 3:
        fn_8000C070(arg0, 5);
        return;
    }
}

void fn_80099E54(void *arg0) {
    M2C_UNK fn_8000C070(void *, M2C_UNK);
    s32 fn_800970C8(s16);
    s8 fn_80097168(s16);
    s16 fn_80097740();
    s32 fn_8009809C();
    M2C_FIELD(arg0, s16 *, 0x46) = fn_80097740();
    M2C_FIELD(arg0, s32 *, 0x38) = fn_80098094();
    M2C_FIELD(arg0, s32 *, 0x3C) = fn_8009809C();
    M2C_FIELD(arg0, s8 *, 0x43) = 0;
    if (fn_800970C8(M2C_FIELD(arg0, s16 *, 0x46)) == 0) {
        fn_8000C070(arg0, 7);
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x41) = fn_80097168(M2C_FIELD(arg0, s16 *, 0x46));
    M2C_FIELD(arg0, s8 *, 0x42) = 0;
}

void fn_80099ED0(void *arg0) {
    M2C_UNK fn_80096418(s16);
    fn_80096418(*(s16 *)((char *)arg0 + 0x46));
}

void fn_80099EF4(void *arg0) {
    void fn_8017E35C(void);
    if (*(u8 *)((char *)arg0 + 0x34) != 2) {
        fn_8017E35C();
    }
}

void fn_80099F20(void *arg0) {
    void *fn_800980D4(s32);
    void fn_8017E394(void *, void *, void *, s32);
    void *a;
    void *b;
    s32 flag;

    if (*(u8 *)((u8 *)arg0 + 0x34) != 2) {
        a = fn_800980D4(0);
        b = fn_800980D4(1);
        flag = *(u8 *)((u8 *)arg0 + 0x34);
        switch (flag) {
        case 1:
            fn_8017E394(b, 0, arg0, 0);
            break;
        default:
            fn_8017E394(a, b, arg0, 0);
            break;
        }
    }
}

/* Face event-slot units toward each other and play their talk MU blend anims. */
void fn_80099FAC(s32 parent) {
    u32 fn_800980E8(s32);
    void fn_80184A00(u32, u32, s32, s32);
    void fn_80184C7C(u32, s32, s32, s32);
    s32 proc;
    u32 unit0;
    u32 unit1;
    u32 unit2;

    proc = parent;
    unit0 = fn_800980E8(0);
    unit1 = fn_800980E8(1);
    unit2 = fn_800980E8(2);
    fn_80184C7C(unit0, 8, 0x10, proc);
    if (unit1 != 0U) {
        fn_80184A00(unit0, unit1, 0x18, proc);
        fn_80184A00(unit1, unit0, 0x18, proc);
        fn_80184C7C(unit1, 8, 0x10, proc);
        if (unit2 != 0U) {
            fn_80184A00(unit2, unit1, 0x18, proc);
            fn_80184C7C(unit2, 8, 0x10, proc);
        }
    }
}

#pragma use_lmw_stmw on
void fn_8009A0A4(void *arg0, s16 arg1);

void fn_8009A514(void);


void fn_8009A54C(void);


void fn_8009A584(void);


void fn_8009A5BC(void);
