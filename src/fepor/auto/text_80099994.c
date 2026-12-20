// Segment 0x80099994-0x80099ad0 of fepor unit text_80099994 (tools/carve.py).
// Segment 0x80099994-0x80099bf8 of fepor unit text_80098D30 (tools/carve.py).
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
void fn_80099994(void *arg0) {
    void fn_8004FC70(s32, s32);
    u8 fn_800504FC(s32, s32);
    u8 fn_80096C78(s16);
    s32 fn_800971F8(s16);
    s32 fn_80098140(void);
    s32 fn_80096D64(void);
    void ConsoleSetVisible(s32);
    void fn_8000C070(void *, s32);
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r3_2;
    u8 temp_r3;

    temp_r29 = fn_80098140();
    temp_r30 = fn_800971F8(M2C_FIELD(arg0, s16 *, 0x46));
    temp_r3 = fn_80096C78(M2C_FIELD(arg0, s16 *, 0x46));
    M2C_FIELD(arg0, s16 *, 0x44) = -1;
    if ((temp_r30 & 0xFFC00000) && (fn_800504FC(temp_r29, 4) != 0)) {
        M2C_FIELD(arg0, s16 *, 0x44) = 4;
    } else {
        temp_r3_2 = fn_80096D64();
        switch (temp_r3_2) {
        case 0:
        case 3:
            if ((temp_r3 != 0) && (fn_800504FC(temp_r29, 3) != 0)) {
                M2C_FIELD(arg0, s16 *, 0x44) = 3;
            } else {
                M2C_FIELD(arg0, s16 *, 0x44) = 2;
            }
            break;
        case 1:
        case 2:
            if ((temp_r3 != 0) && (fn_800504FC(temp_r29, 0xD) != 0)) {
                M2C_FIELD(arg0, s16 *, 0x44) = 0xD;
            } else {
                M2C_FIELD(arg0, s16 *, 0x44) = 0xC;
            }
            break;
        }
    }
    if ((s16)M2C_FIELD(arg0, s16 *, 0x44) < 0) {
        ConsoleSetVisible(0);
        fn_8000C070(arg0, 7);
        return;
    }
    fn_8004FC70(temp_r29, M2C_FIELD(arg0, s16 *, 0x44));
}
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
