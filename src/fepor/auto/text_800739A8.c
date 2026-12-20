// Segment 0x800739a8-0x80073e70 of fepor unit text_80073394 (tools/carve.py).
/* Functions from 0x80073394 to 0x80073E70, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
s8 fn_8003A398__pt(void *) __asm__(FE9_SYM_PFX "fn_8003A398");
void fn_800F0A3C__pt(s32) __asm__(FE9_SYM_PFX "fn_800F0A3C");
#endif
extern void fn_80006220(s32);
extern void fn_8002D780(s32);
extern void* (*fn_80024398_ptr)(void*, s32, s32);
extern void fn_8000BD98(void *);
s32 fn_8000E0E4(void *);

void *fn_80073394(void);


s32 fn_800733A4(void);


void *fn_800733E4(void);


s32 fn_800733F4(void);


void *fn_800733FC(void);


s32 fn_8007340C(s32 arg0, s32 arg1);


void *fn_80073464(void);


s32 fn_80073474(s32 unused, s32 arg1);


u8 fn_800734B0(void);


void fn_800734EC(void);


void fn_80073518(void);


s32 fn_80073544(void);


void fn_8007355C(void);


void fn_80073588(void);


s32 fn_800735B4(s32 arg0, s32 arg1);


void fn_800735E4(void);


void fn_80073610(void);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8000CAA0(void *);
extern "C" void fn_80166AE8(s32, s32, s32, void *);
extern "C" s32 fn_8007363C(s32 arg0, void *arg1, void *arg2);
#pragma use_lmw_stmw reset
#pragma cplusplus reset
u8 fn_800736F0(void);


void fn_80073740(void);


void fn_8007376C(void);


s32 fn_80073798(s32 arg0, s32 arg1, void *arg2);


void fn_800737DC(void);


void fn_80073808(void);


s32 fn_80073834(s32 arg0, s32 arg1);


void fn_8007386C(void *unit, void *item, void *parent);


void fn_800739A8(void) {
    M2C_UNK fn_8003BE50(void *);
    u8 fn_80091D74(void *);
    extern void *lbl_80367468;
    if ((M2C_FIELD(lbl_80367468, s32 *, 0x1A0) & 0x800000) && (fn_80091D74(lbl_80367468) == 0)) {
        fn_8003BE50(lbl_80367468);
    }
}

void fn_800739E8(void *arg0)
{
    extern void *lbl_80367468;

    u8 fn_80091D74(void *);
    void fn_80183BE4(void *, void *);

    void *ptr;

    ptr = lbl_80367468;

    if ((*(u32 *)((u8 *)ptr + 0x1A0) & 0x00800000) != 0) {
        if (fn_80091D74(ptr) == 0) {
            fn_80183BE4(lbl_80367468, arg0);
        }
    }
}

void fn_80073A3C(void) {
    M2C_UNK fn_8001D580(M2C_UNK *);
    extern M2C_UNK lbl_8036746C;
    fn_8001D580(&lbl_8036746C);
}

void fn_80073A60(void) {
 extern u8 lbl_802EF4C8[],lbl_80330708[],lbl_803200AC[],lbl_8036746C[8];
 extern void *lbl_80367468;
 u8 fn_8014D8DC(void *); void fn_800C35C4(void *,void *);
 void *fn_8001CB64(void *); void *fn_80037BD0(void *,s32);
 void fn_8001D580(void *); void fn_800947E0(void *);
 s8 fn_80037E00(void *); void fn_800951D0(void *,s32); void fn_80094ABC(void *,void *);
 s32 index; void *item; s32 off;
 index=*(s8 *)&lbl_802EF4C8[10];
 if(index==4) {
 if(fn_8014D8DC(lbl_80330708)) fn_800C35C4(lbl_803200AC,lbl_8036746C);
 } else {
 if(index==4) item=lbl_8036746C;
 else { void *flags=fn_8001CB64(lbl_8036746C);
 off=((*(u64 *)flags&5)!=0?0:4);
 item=fn_80037BD0(lbl_80367468,off+index); }
 if(fn_8014D8DC(lbl_80330708)) fn_800C35C4(lbl_803200AC,item);
 fn_8001D580(item);fn_800947E0(lbl_80367468);
 if(fn_80037E00(lbl_80367468)<0) fn_800951D0(lbl_80367468,-1);
 fn_80094ABC(lbl_80367468,lbl_8036746C);
 }
}

void fn_80073B74(s32 arg0)
{
    extern u32 lbl_80367468;
    extern u8 lbl_80312000[];

    fn_80091CD8(lbl_80367468);
    fn_80024398(lbl_80312000, arg0, 0);
}

void fn_80073BB8(void *arg0) {
    extern void *lbl_8036746C;
    extern void *lbl_80367468;
    extern void fn_80091788(void *, void *, void *);

    fn_80091788(
        (void *)&lbl_8036746C,
        arg0,
        lbl_80367468
    );
}

extern u8 lbl_80311FD8[];
extern s32 lbl_80367468;
extern s32 lbl_8036746C;
extern s32 lbl_80312000;
extern u8 lbl_802EF4C8[24];
void fn_80073BE4(s32 arg0) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);

    fn_80024398((M2C_UNK *)lbl_80311FD8, arg0, 0);
}

void fn_80073C14(s32 arg0) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    extern u8 lbl_80311FC8[];

    fn_80024398((M2C_UNK *)lbl_80311FC8, arg0, 0);
}

void fn_80073C44(s32 arg0) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    extern u8 lbl_80311FBC[];

    fn_80024398((M2C_UNK *)lbl_80311FBC, arg0, 0);
}

void fn_80073C74(s32 arg0) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    extern u8 lbl_80311F70[];

    fn_80024398((M2C_UNK *)lbl_80311F70, arg0, 0);
}

void fn_80073CA4(void) {
    void fn_8003BE50(void *);
    s8 fn_8003A398(void *);
    void fn_800F0A3C(void);
    extern u8 lbl_802EF4C8[24];
    fn_8003BE50(*(void **)lbl_802EF4C8);
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    fn_800F0A3C__pt(fn_8003A398__pt(*(void **)lbl_802EF4C8));
#else
    fn_8003A398(*(void **)lbl_802EF4C8);
    fn_800F0A3C();
#endif

}

void fn_80073CE4(s32 arg0) {
    void fn_8000C60C(s32);
    void fn_8003C15C(void *);
    u8 fn_80105BC0(void *, s32);
    u8 fn_80091D74(void *);
    void fn_80183BE4(void *, s32);
    extern u8 lbl_802EF4C8[24];
    u8 flags;
    flags = 0;
    if (fn_80105BC0((u8 *)*(void **)lbl_802EF4C8 + 0x1BC, 9) != 0) flags |= 1;
    if (fn_80091D74(*(void **)lbl_802EF4C8) != 0) flags |= 2;
    switch ((s32)flags) {
    case 3:
        fn_8003C15C(*(void **)lbl_802EF4C8);
        fn_8000C60C(arg0);
        break;
    case 0:
    case 1:
    case 2:
    default:
        fn_80183BE4(*(void **)lbl_802EF4C8, arg0);
        break;
    }
}

void fn_80073DA4(s32 arg0) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    extern u8 lbl_80311F60[];

    fn_80024398((M2C_UNK *)lbl_80311F60, arg0, 0);
}

void fn_80073DD4(s32 arg0) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    extern u8 lbl_80311F50[];

    fn_80024398((M2C_UNK *)lbl_80311F50, arg0, 0);
}

void fn_80073E04(s32 arg0) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    extern u8 lbl_80311F40[];

    fn_80024398((M2C_UNK *)lbl_80311F40, arg0, 0);
}

void fn_80073E34(s32 arg0) {
    void fn_80024398(void *, s32, s32);
    extern u8 lbl_80367414;
    u8 *p;

    p = lbl_802EF4C8;
    p[8] = 0;
    fn_80024398(&lbl_80367414, arg0, 0);
}

