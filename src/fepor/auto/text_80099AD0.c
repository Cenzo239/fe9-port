// Segment 0x80099ad0-0x80099bf8 of fepor unit text_80099994 (tools/carve.py).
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
void fn_80099994(void *arg0);

void fn_80099AD0(void *arg0) {
    s32 fn_800971F8(s16);
    void *fn_800980E8(s32);
    void *fn_800958A4(s32);
    void *fn_80095FF8(s32);
    void *fn_80053AE8(void *, void *);
    void fn_80052FB0(void *, f32 *, f32 *);
    void fn_80184A00(void *, void *, s32, void *);

    void *ptrs[3];
    f32 dst[3];
    f32 src[3];
    void **var_r31;
    s32 var_r30;
    void *temp_r29;
    void *temp_r3;
    void *temp_r4;

    if (fn_800971F8(*(s16 *)((u8 *)arg0 + 0x46)) & 0x40000) {
        ptrs[0] = fn_800980E8(0);
        ptrs[1] = fn_800958A4(0);
        temp_r3 = fn_800958A4(1);
        var_r31 = ptrs;
        ptrs[2] = temp_r3;
        if (ptrs[0] != NULL && ptrs[1] != NULL && *(void *volatile *)&var_r31[2] != NULL) {
            temp_r3 = fn_800980E8(1);
            temp_r29 = temp_r3;
            src[0] = *(f32 *)((u8 *)temp_r3 + 4);
            src[1] = *(f32 *)((u8 *)temp_r3 + 8);
            src[2] = *(f32 *)((u8 *)temp_r3 + 0xC);
            for (var_r30 = 0; var_r30 < 3; var_r30++, var_r31++) {
                fn_80184A00(*var_r31, temp_r29, 0x18, arg0);
                temp_r4 = *var_r31;
                dst[0] = *(f32 *)((u8 *)temp_r4 + 4);
                dst[1] = *(f32 *)((u8 *)temp_r4 + 8);
                dst[2] = *(f32 *)((u8 *)temp_r4 + 0xC);
                temp_r3 = fn_80095FF8(0x40000);
                if (temp_r3 != NULL) {
                    fn_80052FB0(fn_80053AE8(temp_r3, arg0), dst, src);
                }
            }
        }
    }
}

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
