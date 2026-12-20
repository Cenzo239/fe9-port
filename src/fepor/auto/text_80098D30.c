// Segment 0x80098d30-0x80098e9c of fepor unit text_80098D30 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void * fn_80055204__pt(void *, s32) __asm__(FE9_SYM_PFX "fn_80055204");
s32 fn_8000D354__pt(void *) __asm__(FE9_SYM_PFX "fn_8000D354");
#endif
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


void fn_80098D30(void *arg0) {
    s32 temp_r31;
    s32 temp_r30;

#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    fn_8000D354__pt(fn_80055204__pt(fe9_p32(*(u32 *)fe9_p32(*(u32 *)((u8 *)arg0 + 0x38))), 0));
#else
    fn_80055204(**((s32 ***)arg0 + 0xE), 0);
    fn_8000D354();
#endif

    temp_r31 = fn_80098140();
    temp_r30 = fn_80098110();
    fn_8018CAD8(0x32, 0x1E, arg0);
    fn_8018CA68(temp_r31);
    fn_8018CA68(temp_r30);
}

void fn_80098DA4(void) {
    void fn_8009799C(void);
    void *fn_800980D4(s32);
    s32 fn_800980E8(s32);
    u8 fn_80098568(void **);
    void fn_80184C7C(s32, s32, s32, s32);
    s32 i;
    s32 temp;

    fn_8009799C();
    for (i = 0; i < 3; i++) {
        temp = fn_800980E8(i);
        if (temp != 0) {
            if (fn_80098568(fn_800980D4(i)) == 0) {
                fn_80184C7C(temp, 0, 0x18, 0);
            }
        }
    }
}

void fn_80098E1C(s32 arg0) {
    s32 fn_800980E8(s32);
    void fn_80050BF4(s32, s32);
    void *fn_800980D4(s32);
    u8 fn_80098568(void **);
    void fn_80183B24(s32, s32);

    s32 var_r31;
    s32 temp_r3;

    var_r31 = 0;
    do {
        temp_r3 = fn_800980E8(var_r31);
        if (temp_r3 != 0) {
            fn_80050BF4(temp_r3, 0);
            if (fn_80098568(fn_800980D4(var_r31)) != 0) {
                fn_80183B24(temp_r3, arg0);
            }
        }
        var_r31 += 1;
    } while (var_r31 < 3);
}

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
