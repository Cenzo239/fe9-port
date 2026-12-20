// Segment 0x8009a514-0x8009a5f4 of fepor unit text_80098D30 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* called without a declaration (C: implicit int); C++ host TU */
u32 fn_8000C0C0(void *);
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

void fn_8009A514(void) {
    u32 temp_r3 = fn_8000C0C0(lbl_80289EB8);
    if (temp_r3 != 0) {
        fn_8000C070(temp_r3, 4);
    }
}

void fn_8009A54C(void) {
    extern u8 lbl_80289EB8[16];
    extern void *fn_8000C0C0(void *);
    extern void fn_8000C070(void *, int);

    void *result;

    result = fn_8000C0C0(lbl_80289EB8);

    if (result != 0) {
        fn_8000C070(result, 3);
    }
}

void fn_8009A584(void) {
    extern u8 lbl_80289EB8[16];
    extern void *fn_8000C0C0(void *);
    extern void fn_8000C070(void *, int);

    void *result;

    result = fn_8000C0C0(lbl_80289EB8);

    if (result != 0) {
        fn_8000C070(result, 2);
    }
}

void fn_8009A5BC(void) {
    extern u8 lbl_80289EB8[16];
    extern void *fn_8000C0C0(void *);
    extern void fn_8000C070(void *, int);

    void *result;

    result = fn_8000C0C0(lbl_80289EB8);

    if (result != 0) {
        fn_8000C070(result, 1);
    }
}

