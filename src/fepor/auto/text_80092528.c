// Segment 0x80092528-0x80092c50 of fepor unit text_80092438 (tools/carve.py).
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
s32 fn_80092528(void *arg0, s32 arg1) {
    u8 fn_80105BC0(void *, s32);
    u8 fn_8001CCE4(u8);
    u32 fn_8001CFA8(u8);
    void *self;
    s32 a1;
    u8 result;
    u8 result2;
    u32 a;
    u32 b;
    u32 idx;

    idx = (u8)arg1;
    self = arg0;
    a1 = arg1;
    result = ((u8 *)self)[idx + 0x20C];

    if (idx == 7) {
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x28) != 0) {
            goto clamp79;
        }
    }

    if ((*(u8 **)((u8 *)self + 0x18C))[idx + 0x2C] != 0) {
        goto block_default;
    }

    switch ((u8)a1) {
    case 0:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x24) != 0) {
            goto block_default;
        }
        result = 0;
        goto done1;
    case 1:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x25) != 0) {
            goto block_default;
        }
        result = 0;
        goto done1;
    case 2:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x26) != 0) {
            goto block_default;
        }
        result = 0;
        goto done1;
    case 3:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x27) != 0) {
            goto block_default;
        }
        result = 0;
        goto done1;
    case 7:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x28) != 0) {
            goto block_default;
        }
        result = 0;
        goto done1;
    }

block_default:
    if (fn_80105BC0((u8 *)self + 0x1BC, 2) == 0) {
        goto clamp79;
    }
    if (result > 0xFB) {
        result = 0xFB;
    }
    goto done1;

clamp79:
    if (result > 0x79) {
        result = 0x79;
    }
done1:
    result2 = fn_8001CCE4(result);

    if ((u8)a1 == 7) {
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x28) != 0) {
            goto clamp79_2;
        }
    }

    if ((*(u8 **)((u8 *)self + 0x18C))[idx + 0x2C] != 0) {
        goto block_default2;
    }

    switch ((u8)a1) {
    case 0:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x24) != 0) {
            goto block_default2;
        }
        result2 = 0;
        goto done2;
    case 1:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x25) != 0) {
            goto block_default2;
        }
        result2 = 0;
        goto done2;
    case 2:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x26) != 0) {
            goto block_default2;
        }
        result2 = 0;
        goto done2;
    case 3:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x27) != 0) {
            goto block_default2;
        }
        result2 = 0;
        goto done2;
    case 7:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x28) != 0) {
            goto block_default2;
        }
        result2 = 0;
        goto done2;
    }

block_default2:
    if (fn_80105BC0((u8 *)self + 0x1BC, 2) == 0) {
        goto clamp79_2;
    }
    if ((u8)result2 > 0xFB) {
        result2 = 0xFB;
    }
    goto done2;

clamp79_2:
    if ((u8)result2 > 0x79) {
        result2 = 0x79;
    }
done2:
    ((u8 *)self + 0x20C)[idx] = (u8)result2;
    a = fn_8001CFA8(result);
    b = fn_8001CFA8(result2);
    return (u8)a != (u8)b;
}
s32 fn_800927EC(void *arg0, void *arg1) {
    u8 fn_80105BC0(void *, s32);
    s8 fn_8001CBA0(void *);
    u32 fn_8001CFA8(u8);
    s32 final;
    u32 result;
    s32 other;
    u8 *self;
    u32 idx;
    u8 kept;

    self = arg0;
    other = (s32)arg1;
    idx = *((u8 *)other + 0x12);
    result = self[idx + 0x20C];

    if (idx != 7) {
        goto after_first7;
    }
    if (fn_80105BC0(self + 0x1BC, 0x28) != 0) {
        goto clamp79;
    }
after_first7:
    if ((*(u8 **)(self + 0x18C))[idx + 0x2C] != 0) {
        goto block_default;
    }

    switch ((s32)idx) {
    case 0:
        if (fn_80105BC0(self + 0x1BC, 0x24) != 0) {
            goto block_default;
        }
        result = 0;
        goto done1;
    case 1:
        if (fn_80105BC0(self + 0x1BC, 0x25) != 0) {
            goto block_default;
        }
        result = 0;
        goto done1;
    case 2:
        if (fn_80105BC0(self + 0x1BC, 0x26) != 0) {
            goto block_default;
        }
        result = 0;
        goto done1;
    case 3:
        if (fn_80105BC0(self + 0x1BC, 0x27) != 0) {
            goto block_default;
        }
        result = 0;
        goto done1;
    case 7:
        if (fn_80105BC0(self + 0x1BC, 0x28) != 0) {
            goto block_default;
        }
        result = 0;
        goto done1;
    }

block_default:
    if (fn_80105BC0(self + 0x1BC, 2) == 0) {
        goto clamp79;
    }
    if (result > 0xFB) {
        result = 0xFB;
    }
    goto done1;

clamp79:
    if (result > 0x79) {
        result = 0x79;
    }
done1:
    kept = (u8)result;
    if ((s32)kept >= 0xFB) {
        return 0;
    }
    {
        s32 t = (s32)kept + *((u8 *)other + 0x17);
        if (t > 0xFB) {
            t = 0xFB;
        }
        result = (u8)t;
    }

    if (idx != 7) {
        goto after_second7;
    }
    if (fn_80105BC0(self + 0x1BC, 0x28) != 0) {
        goto clamp79_2;
    }
after_second7:
    if ((*(u8 **)(self + 0x18C))[idx + 0x2C] != 0) {
        goto block_default2;
    }

    switch ((s32)idx) {
    case 0:
        if (fn_80105BC0(self + 0x1BC, 0x24) != 0) {
            goto block_default2;
        }
        result = 0;
        goto done2;
    case 1:
        if (fn_80105BC0(self + 0x1BC, 0x25) != 0) {
            goto block_default2;
        }
        result = 0;
        goto done2;
    case 2:
        if (fn_80105BC0(self + 0x1BC, 0x26) != 0) {
            goto block_default2;
        }
        result = 0;
        goto done2;
    case 3:
        if (fn_80105BC0(self + 0x1BC, 0x27) != 0) {
            goto block_default2;
        }
        result = 0;
        goto done2;
    case 7:
        if (fn_80105BC0(self + 0x1BC, 0x28) != 0) {
            goto block_default2;
        }
        result = 0;
        goto done2;
    }

block_default2:
    if (fn_80105BC0(self + 0x1BC, 2) == 0) {
        goto clamp79_2;
    }
    if (result > 0xFB) {
        result = 0xFB;
    }
    goto done2;

clamp79_2:
    if (result > 0x79) {
        result = 0x79;
    }
done2:
    final = (u8)result;
    if (final >= 0xFB) {
        if (fn_8001CBA0(self + 0x20C) >= 0) {
            return 0;
        }
    }
    (self + 0x20C)[idx] = (u8)final;
    {
        u32 b;
        result = (u8)fn_8001CFA8((u8)kept);
        b = fn_8001CFA8((u8)final);
        return result != (u8)b;
    }
}
u8 fn_80092ADC(void *arg0, s32 arg1) {
    u8 fn_80105BC0(void *, s32);
    void *self;
    s32 a1;
    u32 idx;
    u8 result;

    self = arg0;
    a1 = arg1;
    idx = (u8)arg1;
    result = ((u8 *)self)[idx + 0x20C];

    if (idx == 7) {
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x28) != 0) {
            goto clamp79;
        }
    }

    if ((*(u8 **)((u8 *)self + 0x18C))[idx + 0x2C] != 0) {
        goto block_default;
    }

    switch ((u8)a1) {
    case 0:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x24) != 0) goto block_default;
        result = 0;
        goto done;
    case 1:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x25) != 0) goto block_default;
        result = 0;
        goto done;
    case 2:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x26) != 0) goto block_default;
        result = 0;
        goto done;
    case 3:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x27) != 0) goto block_default;
        result = 0;
        goto done;
    case 7:
        if (fn_80105BC0((u8 *)self + 0x1BC, 0x28) != 0) goto block_default;
        result = 0;
        goto done;
    }

block_default:
    if (fn_80105BC0((u8 *)self + 0x1BC, 2) == 0) {
        goto clamp79;
    }
    if (result > 0xFB) {
        result = 0xFB;
    }
    goto done;

clamp79:
    if (result > 0x79) {
        result = 0x79;
    }
done:
    return result;
}
u8 fn_80092C50(void *arg0, u8 arg1, u8 arg2);


s32 fn_80092DC4(void *arg0, u16 *arg1);
#pragma opt_peephole off
u8 fn_80092F38(void *arg0);
#pragma opt_peephole reset
u8 fn_80092F9C(void *arg0);


s32 fn_80093010(void *arg0, void *arg1);
// hoisted
#pragma cplusplus off
extern void *fn_80037BD0(void *, s32);
#pragma cplusplus reset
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
s32 fn_80094614(void *unit, void *itemData);


void fn_800946F0(s32 arg0);


s32 fn_80094768(void *arg0);


void fn_800947E0(s32 arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_800949A4(void *arg0, s8 arg1);


s32 fn_80094A08(s32 arg0);


s32 fn_80094A54(s32 arg0, s32 arg1);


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
