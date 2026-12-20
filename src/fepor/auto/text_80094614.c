// Segment 0x80094614-0x80094abc of fepor unit text_80092438 (tools/carve.py).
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

/* record returned by fn_80037BD0; bit 6 of byte 5 is set/cleared by fn_800946F0 */
typedef struct {
    u32 unk0;
    u8 unk4;
    u8 unk5_bit7:1;
    u8 unk5_bit6:1;
    u8 unk5:6;
} Unk80037BD0;

extern u8 lbl_80289EB8[16];
extern u8 lbl_8026CFE8[72];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

#pragma scheduling reset

/* If status 0x24-0x28 is set and the matching wpnExp slot is 0, set that slot to 1. */
void fn_80092438(void *unit);
#pragma use_lmw_stmw on
s32 fn_80092528(void *arg0, s32 arg1);

s32 fn_800927EC(void *arg0, void *arg1);
#pragma optimization_level 3
u8 fn_80092ADC(void *arg0, s32 arg1);
#pragma optimization_level reset
u8 fn_80092C50(void *arg0, u8 arg1, u8 arg2);


s32 fn_80092DC4(void *arg0, u16 *arg1);
#pragma opt_peephole off
u8 fn_80092F38(void *arg0);
#pragma opt_peephole reset
u8 fn_80092F9C(void *arg0);


s32 fn_80093010(void *arg0, void *arg1);
#pragma optimization_level 3
s32 fn_80093088(void *arg0);
#pragma optimization_level reset
void fn_80093154(s32 arg0, s32 arg1, s32 arg2);


void fn_800931B0(s32 arg0, u8 arg1, s32 arg2);


void fn_800931E4(s32 arg0, u8 arg1, s32 arg2);


s32 fn_80093218(void *arg0, void *arg1);


u8 fn_8009326C(void *arg0, void *arg1);
#pragma optimization_level 2
s32 fn_8009339C(void *arg0,void *arg1);
#pragma optimization_level reset
u8 fn_800934CC(void *arg0, void *arg1);

  
u8 fn_80093708(void *arg0, void *arg1);


u8 fn_800939FC(void *arg0, void *arg1);


u8 fn_80093DA8(void *arg0, void *arg1);


u8 fn_800940B0(void *arg0, void *arg1);


/* True if unit may equip itemData: flag 0x200 needs status 9; else allow when +0x1A5 high nibble is 0, deny on flags 2/4, else allow. */
s32 fn_80094614(void *unit, void *itemData) {
    u8 fn_80105BC0(void *, s32);
    u64 flags;

    flags = *(u64 *)((u8 *)itemData + 0x38);
    if (flags & 0x200) {
        return (u8)fn_80105BC0((u8 *)unit + 0x1BC, 9) != 0;
    }
    if (((*(u8 *)((u8 *)unit + 0x1A5) >> 4) & 7) == 0) {
        return 1;
    }
    if (flags & 2) {
        return 0;
    }
    if (flags & 4) {
        return 0;
    }
    if (flags & 0x40) {
        return 1;
    }
    return 1;
}

void fn_800946F0(s32 arg0) {
    s32 r30;
    Unk80037BD0 *temp_r3;

    r30 = 0;
    do {
        temp_r3 = (Unk80037BD0 *)fn_80037BD0(arg0, r30);
        if ((temp_r3 != NULL) && (temp_r3->unk0 != 0U)) {
            temp_r3->unk5_bit6 = 0;
        }
        r30 += 1;
    } while (r30 < 8);
}

s32 fn_80094768(void *arg0)
{
    extern void *fn_80037BD0(void *, s32);

    s32 i;
    u8 *entry;

    for (i = 0; i < 8; i++) {
        entry = (u8 *)fn_80037BD0(arg0, i);

        if (entry != 0) {
            if (*(u32 *)entry != 0) {
                if ((entry[5] >> 6) & 1) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

void fn_800947E0(s32 arg0) {
    void fn_8001C76C(void *);
    void fn_8001C4FC(void *, void *);
    void fn_8001D580(void *);
    void fn_8001C5F8(void *, s32);
    void *fn_80037BBC(s32, s32);
#pragma cplusplus on
    struct TempItem {
        Unk80037BD0 item;
        TempItem() { fn_8001C76C(this); }
        ~TempItem() { fn_8001C5F8(this, -1); }
    };
    Unk80037BD0 held[4];
    Unk80037BD0 spare[4];
    s32 i;
    s32 count;
    fn_8001C76C(&held[0]); fn_8001C76C(&held[1]); fn_8001C76C(&held[2]); fn_8001C76C(&held[3]);
    fn_8001C76C(&spare[0]); fn_8001C76C(&spare[1]); fn_8001C76C(&spare[2]); fn_8001C76C(&spare[3]);
    for (i = 0; i < 4; i++) {
        fn_8001C4FC(&held[i], fn_80037BBC(arg0, i));
        fn_8001D580(fn_80037BBC(arg0, i));
        fn_8001C4FC(&spare[i], (u8 *)arg0 + 0x1EC + i * 8);
        fn_8001D580((u8 *)arg0 + 0x1EC + i * 8);
    }
    i = 0;
    count = 0;
    for (; i < 4; i++) {
        if (held[i].unk0) {
            fn_8001C4FC((u8 *)arg0 + 0x1CC + (u8)count++ * 8, &held[i]);
        }
    }
    i = 0;
    count = 0;
    for (; i < 4; i++) {
        if (spare[i].unk0) {
            fn_8001C4FC((u8 *)arg0 + 0x1EC + (u8)count++ * 8, &spare[i]);
        }
    }
    fn_8001C5F8(&spare[3], -1); fn_8001C5F8(&spare[2], -1); fn_8001C5F8(&spare[1], -1); fn_8001C5F8(&spare[0], -1);
    fn_8001C5F8(&held[3], -1); fn_8001C5F8(&held[2], -1); fn_8001C5F8(&held[1], -1); fn_8001C5F8(&held[0], -1);
#pragma cplusplus reset
}

void fn_800949A4(void *arg0, s8 arg1) {
    void *fn_80037BBC(void *, s32);
    void fn_8001D580(void *);
    void fn_800947E0(void *);
    s32 t;

    if (arg1 < 4) {
        fn_8001D580(fn_80037BBC(arg0, arg1));
        fn_800947E0(arg0);
        return;
    }
    t = (arg1 - 4) * 8;
    fn_8001D580((u8 *)arg0 + t + 0x1EC);
    fn_800947E0(arg0);
}

s32 fn_80094A08(s32 arg0, s32 arg1) {
    u8 fn_8001D684(void *);
    u32 *fn_80037BD0(s32, s32);
    M2C_UNK fn_800947E0(s32);
    if (fn_8001D684(fn_80037BD0(arg0, arg1)) != 0) {
        fn_800947E0(arg0);
        return 1;
    }
    return 0;
}

s32 fn_80094A54(s32 arg0, s32 arg1)
{
  void fn_8001C76C(void *);
  void fn_8001D780(void *, s32);
  s32 fn_80094ABC(s32, void *);
  void fn_8001C5F8(void *, s32);
  struct { s32 result; } holder;
  void *sp8;

  fn_8001C76C(&sp8);
  fn_8001D780(&sp8, arg1);
  holder.result = fn_80094ABC(arg0, &sp8);
  fn_8001C5F8(&sp8, -1);
  return holder.result;
}

s32 fn_80094ABC(void *arg0, void **arg1);


s32 fn_80094C10(s32 unit, void *item);
#pragma use_lmw_stmw off
#pragma optimization_level 2
void *fn_80094CDC(void *arg0, s32 arg1);

void *fn_80095070(void *arg0, s32 arg1);
#pragma optimization_level 2
void *fn_800951D0(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
void *fn_8009542C(void *unit, s8 slot);
#pragma use_lmw_stmw reset
