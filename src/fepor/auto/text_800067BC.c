// Segment 0x800067bc-0x80006ac0 of fepor unit text_80006798 (tools/carve.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_80368B68;
extern const f32 lbl_80368B6C;
extern const f32 lbl_80368B70;
extern const f32 lbl_80368B74;
extern const f32 lbl_80368B78;
extern const f32 lbl_80368B7C;
extern const f32 lbl_80368B80;
extern const f32 lbl_80368B84;
#include "process.h"

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
} Struct_8000B090;

extern s32 lbl_802AEE20[5]; // array of 5 pointers
extern f64 lbl_80368C28;    // global float constant
extern u16 jumptable_80283AE8[];

#pragma optimization_level 2

#pragma optimization_level reset

#pragma opt_unroll off

#pragma global_optimizer reset

#pragma global_optimizer on
#pragma opt_strength_reduction on

#pragma optimization_level 4
#pragma scheduling on

#pragma scheduling reset
#pragma optimization_level reset

s64 fn_80006798(void);


s32 fn_800067B4(void);


f32 fn_800067BC(s32 mode, f32 start, f32 end, f32 time, f32 duration)
{

    f64 cos(f64);
    f64 sin(f64);

    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;

    if ((lbl_80368B68) == duration) {
        return end;
    }

    switch (mode) {
    case 0:
        f0 = end - start;
        f0 = time * f0;
        f0 = f0 / duration;
        return start + f0;

    case 1:
        return start + time * time * (end - start) / (duration * duration);

    case 2:
        return start + time * time * time * (end - start) / (duration * duration * duration);

    case 3:
        return start + time * time * time * time * (end - start) / (duration * duration * duration * duration);

    case 7:
        f2 = (f32)cos((lbl_80368B6C) * ((lbl_80368B70) * (time / duration)));
        f1 = end - start;
        f3 = duration - time;
        return end - f3 * (f3 * (f1 * f2)) / (duration * duration);

    case 8:
        f2 = (f32)cos((lbl_80368B6C) * ((lbl_80368B70) * (time * time / duration)) / (lbl_80368B74));
        f1 = end - start;
        f3 = duration - time;
        return end - f3 * (f3 * (f1 * f2)) / (duration * duration);

    case 4:
        f4 = duration - time;
        f3 = end - start;
        f1 = f4 * f4;
        return (start + f3) - f1 * f3 / (duration * duration);

    case 5:
        f4 = duration - time;
        f3 = end - start;
        f1 = f4 * f4 * f4;
        return (start + f3) - f1 * f3 / (duration * duration * duration);

    case 6:
        f4 = duration - time;
        f3 = end - start;
        f1 = f4 * f4 * f4 * f4;
        return (start + f3) - f1 * f3 / (duration * duration * duration * duration);

    case 9:
        f2 = (f32)cos((lbl_80368B6C) * ((lbl_80368B70) * (time * time / duration)) / (lbl_80368B78));
        f3 = duration - time;
        f1 = f3 * (f3 * f2) / (duration * duration);
        if (f1 < (lbl_80368B68)) {
            f1 = -f1;
        }
        return end - f1 * (end - start);

    case 10:
        f3 = (f32)cos((lbl_80368B70) * time / duration);
        f1 = (end - start) * ((lbl_80368B7C) - f3);
        return start + f1 * (lbl_80368B80);

    case 11:
        f1 = (f32)sin((lbl_80368B84) * time / duration);
        f0 = end - start;
        return start + f0 * f1;

    case 12:
        f2 = (f32)cos((lbl_80368B84) * time / duration);
        return start + (end - start) * ((lbl_80368B7C) - f2);
    }

    return 0.0f;
}

#pragma optimization_level 3
