// Segment 0x8007386c-0x800739a8 of fepor unit text_80073394 (tools/carve.py).
/* Functions from 0x80073394 to 0x80073E70, found by decomp-toolkit. */
#include "common.h"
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


typedef struct {
    u8 pad[5];
    u8 flag80 : 1;
    u8 flag40 : 1;
    u8 rest : 6;
} Item8007386C;

void fn_8007386C(void *unit, void *item, void *parent) {
    void *fn_80037BD0(void *, s32);
    u8 fn_80094ABC(void *, void *);
    void fn_800916B8(void *, void *, void *);
    void fn_80091788(void *, void *, void *);
    void fn_8001C4FC(void *, void *);
    void fn_8000CAA0(void *, void *);
    extern void *lbl_80367468;
    extern u64 lbl_8036746C;
    extern u8 lbl_80287378[];

    void *info;
    s32 i;
    Item8007386C *slot;
    u8 kind;

    s8 t;

    /* clear flags 0x80 and 0x40 of byte 5 */
    t = __rlwimi(*((u8 *)item + 5), 0, 7, 24, 24);
    *((u8 *)item + 5) = t;
    t = __rlwimi(t & 0xFF, 0, 6, 25, 25);
    *((u8 *)item + 5) = t;

    info = *(void **)((u8 *)unit + 0x190);
    if (*((u8 *)info + 8) == 1) {
        for (i = 0; i < 8; i++) {
            slot = fn_80037BD0(unit, i);
            if (*(u32 *)slot != 0 && slot->flag40) {
                goto after_flag;
            }
        }
        ((Item8007386C *)item)->flag40 = 1;
    }
after_flag:
    if (fn_80094ABC(unit, item) != 0) {
        info = *(void **)((u8 *)unit + 0x190);
        if (*((u8 *)info + 8) != 1) {
            fn_80091788(item, parent, unit);
        } else {
            fn_800916B8(item, parent, unit);
        }
    } else {
        info = *(void **)((u8 *)unit + 0x190);
        kind = *((u8 *)info + 8);
        if (kind == 0 || kind == 5) {
            lbl_80367468 = unit;
            fn_8001C4FC(&lbl_8036746C, item);
            fn_8000CAA0(lbl_80287378, parent);
        }
    }
}

void fn_800739A8(void);


void fn_800739E8(void *arg0);


void fn_80073A3C(void);


void fn_80073A60(void);


void fn_80073B74(s32 arg0);


void fn_80073BB8(void *arg0);


extern u8 lbl_80311FD8[];
extern s32 lbl_80367468;
extern s32 lbl_8036746C;
extern s32 lbl_80312000;
extern u8 lbl_802EF4C8[24];
void fn_80073BE4(s32 arg0);


void fn_80073C14(s32 arg0);


void fn_80073C44(s32 arg0);


void fn_80073C74(s32 arg0);


void fn_80073CA4(void);


void fn_80073CE4(s32 arg0);


void fn_80073DA4(s32 arg0);


void fn_80073DD4(s32 arg0);


void fn_80073E04(s32 arg0);


void fn_80073E34(s32 arg0);
