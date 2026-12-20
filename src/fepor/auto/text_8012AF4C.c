// Cut from fepor-decomp unit auto__text_80127E94.c (tools/cut_fepor.py).
/* Functions from 0x80127E94 to 0x8012C368, found by decomp-toolkit. */
#include "common.h"
typedef struct AiItemEntry { char *name; u32 key; u8 (*fn)(void *, s32); } AiItemEntry;
static inline AiItemEntry *Ai_FindItemEntry(void *unit, u32 key) {
extern AiItemEntry lbl_802909F8[];
u8 fn_80093218(void *, u32);
AiItemEntry *walk;
if(fn_80093218(unit,key)) {
for(walk=lbl_802909F8;walk->key;walk++) {
if(key==walk->key && walk->fn) return walk;
}
}
return 0;
}

static inline u8 Ai_TryMoveAndAttack(void *arg0, s32 arg1) {
    u8 *fn_8001FC40(void *, s8, s8);
    u8 fn_80105BC0(void *, s32);
    u8 fn_80100130(void *, s32, s16 *, s16 *);
    u8 fn_800BE968(s32, s8, s8);
    u8 fn_80100BA4(s16, s16, s8, s8);
    void fn_801014BC(void *, s16, s16, s32, u16, s32, s32, s32);
    void *fn_8002F658(void *, s32);
    void fn_800FB96C(s32, u8, u8, s32, s32, s32, s8, s32, s32);
    extern u8 lbl_802CA518[], lbl_8032B3C0[], lbl_802EF4C8[], lbl_802EF4E0[];
    s16 x, y;
    u8 *path;
    s32 px, py;
    u8 found, out;
    u8 *target;
    s32 i;
    if (!(*(u32 *)((u8 *)arg0 + 0x254) & 0x20000000)) return 0;
    if (fn_80105BC0((u8 *)arg0 + 0x1bc, 0x5b)) {
        if (!fn_80100130(arg0, 0x100, &x, &y)) return 0;
        path = fn_8001FC40(lbl_802CA518, (s8)x, (s8)y);
        px = *(s8 *)((u8 *)arg0 + 0x19e);
        py = *(s8 *)((u8 *)arg0 + 0x19f);
        for (; *path != 0x10; path++) {
            switch ((s32)*path) {
            case 1: px--; break;
            case 2: px++; break;
            case 8: py--; break;
            case 4: py++; break;
            }
            out = 0;
            if ((s16)px < (s8)lbl_802CA518[8] || (s8)lbl_802CA518[10] - 1 < (s16)px ||
                (s16)py < (s8)lbl_802CA518[9] || (s8)lbl_802CA518[11] - 1 < (s16)py) out = 1;
            if (!out && fn_800BE968(11, (s8)px, (s8)py)) {
                x = px; y = py; found = 1; goto checked;
            }
        }
        found = 0;
checked:
        if (found) {
            fn_801014BC(arg0, x, y, 1, *(u16 *)(lbl_8032B3C0 + 4), 0, 0, -1);
            if (lbl_8032B3C0[0x21c] && fn_80100BA4(x, y, (s8)lbl_802EF4C8[13], (s8)lbl_802EF4C8[14]))
                fn_800FB96C(11, lbl_802EF4C8[13], lbl_802EF4C8[14], *(s32 *)(lbl_802EF4C8 + 4), (s8)x, (s8)y, (s8)(arg1 < 0 ? arg1 : arg1 + 4), 0, 0);
            return lbl_8032B3C0[0x21c];
        }
    } else if (!fn_80100130(arg0, 0, &x, &y)) return 0;
    target = 0;
    for (i = 0; i < *(s32 *)lbl_802EF4E0; i++) {
        target = fn_8002F658(lbl_802EF4E0, 0);
        break;
    }
    if (!target) return 0;
    fn_801014BC(arg0, x, y, 1, *(u16 *)(lbl_8032B3C0 + 4), 0, 0, -1);
    if (lbl_8032B3C0[0x21c] && x == (s8)lbl_802EF4C8[13] && y == (s8)lbl_802EF4C8[14])
        fn_800FB96C(12, lbl_802EF4C8[13], lbl_802EF4C8[14], *(s32 *)(lbl_802EF4C8 + 4), target[0], target[1], (s8)(arg1 < 0 ? arg1 : arg1 + 4), 0, 0);
    return lbl_8032B3C0[0x21c];
}

static inline void Ai_TryFallbackMove(void *arg0) {
    u8 fn_801001B8(void *, s32, s16 *, s16 *);
    void fn_801014BC(void *, s16, s16, s32, u16, s32, s32, s32);
    void *fn_8002F658(void *, s32);
    void fn_800FB96C(s32, u8, u8, void *, s32, s32, s32, s32, s32);
    extern u8 lbl_8032B3C0[], lbl_802EF4C8[], lbl_802EF4E0[];
    s16 x2, y2;
    if (!(*(u32 *)((u8 *)arg0 + 0x254) & 0x10000000)) return;
    if (fn_801001B8(arg0, 0, &x2, &y2)) {
        fn_801014BC(arg0, x2, y2, 1, *(u16 *)(lbl_8032B3C0 + 4), 0, 0, -1);
        if (lbl_8032B3C0[0x21C]) {
            if (x2 == (s8)lbl_802EF4C8[13] && y2 == (s8)lbl_802EF4C8[14]) {
                u8 tx = ((u8 *)fn_8002F658(lbl_802EF4E0, 0))[0];
                u8 *p = fn_8002F658(lbl_802EF4E0, 0);
                fn_800FB96C(11, lbl_802EF4C8[13], lbl_802EF4C8[14], *(void **)(lbl_802EF4C8 + 4),
                    (s8)tx, (s8)p[1], -1, 0, 0);
            }
        }
    }
}

extern u8 lbl_80290AA0[0x40];
extern u8 lbl_8032BB58[0x200];
extern u8 lbl_80330708[0x578];

extern s32 lbl_80367A88;

extern const f32 lbl_8036A3C0;
extern const f32 lbl_8036A3C4;
extern f64 lbl_8036A3C8;
extern f64 lbl_8036A418;

#pragma cplusplus on
extern "C" void fn_80127E94(void *arg0);
#pragma cplusplus reset
s32 fn_80127EC0(void);


void fn_80127EF4(void);
#pragma cplusplus on
extern "C" s32 fn_80127F20(void *arg0, void *arg1, void *arg2);
#pragma cplusplus reset

#pragma push
#pragma cplusplus on
extern "C" void fn_80127F8C(void *arg0, void *arg1, void *arg2);
#pragma cplusplus off
#pragma pop
void fn_80128108(void);


void fn_80128134(void);


void fn_80128160(s32 arg0, s32 arg1, s32 arg2);


void fn_801281E4(s32 arg0, s32 arg1, s32 arg2);


void fn_80128268(s32 arg0,s32 arg1,s32 arg2);


void fn_801282E8(s32 arg0, s32 arg1, s32 arg2);


void fn_8012835C(s32 arg0, s32 arg1, s32 arg2);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801283D4(void *arg0);
#pragma pop
void fn_801285C4(void *arg0);


void fn_80128618(void *arg0);
#pragma opt_lifetimes off
void fn_80128630(void *arg0);
#pragma opt_lifetimes reset
void fn_801286F8(void *arg0, s32 arg1);


void fn_80128708(void *arg0, s8 arg1);


s32 fn_80128710(void);


u8 fn_80128718(void *arg0, s32 arg1);


s32 fn_801287B8(void);
#pragma push
#pragma use_lmw_stmw on
#pragma opt_propagation off
#pragma opt_lifetimes off
u8 fn_801287C0(void *arg0);
#pragma pop
u8 fn_80128C3C(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
u8 fn_80128D98(void *arg0, s32 arg1);
#pragma cplusplus off
u8 fn_80129104(void *arg0);

u8 fn_8012923C(void *arg0);


void fn_80129374(void);


void fn_801293C0(void);


void fn_8012942C(s32 arg0, s32 arg1);


void fn_80129464(void *arg0);


void fn_8012955C(void);


void fn_80129588(s32 arg0, u32 arg1);


void fn_801295DC(void *arg0);


void fn_8012961C(void *arg0);


void fn_80129708(s32 arg0, u32 arg1);


void fn_8012975C(void *arg0);


void fn_8012979C(void *arg0);


void fn_80129888(void *arg0, void *arg1);


void fn_801298FC(void *arg0);
#pragma use_lmw_stmw on
/* Fade each listed model from transparent to opaque over 60 frames, then clear the process. */
void fn_80129984(void *proc);
#pragma use_lmw_stmw off
void fn_80129A48(void *arg0);


void fn_80129A84(void *arg0, void *arg1);


void fn_80129AF8(void *arg0);
#pragma use_lmw_stmw on
/* Fade each listed model from opaque to transparent over 60 frames, then clear the process. */
void fn_80129B80(void *proc);
#pragma use_lmw_stmw off
void fn_80129C44(void *arg0);
#pragma use_lmw_stmw on
void fn_80129CA8(s32 arg0, s32 arg1, u8 arg2, s32 arg3, s32 arg4, u32 arg5);

void fn_80129F68(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_80129FA4(void *arg0);
#pragma pop
void fn_8012A240(void *);


void fn_8012A260(void *arg0);


void fn_8012A45C(void *arg0);


void fn_8012A4CC(void *arg0);
#pragma global_optimizer on
#pragma opt_propagation off
#pragma use_lmw_stmw on
void fn_8012A530(void *arg0);
#pragma opt_propagation on

s32 fn_8012AA68(void *arg0);


void fn_8012AA90(s32 arg0,s32 arg1,void *arg2);


/* Fade the map object at +0x30 out if visible, else in; collect linked objs into the fade process. */
void fn_8012ABAC(void *proc);


/* Spawn map effect and SE at the tile stored in the process userdata. */
void fn_8012AC88(void *proc);


void fn_8012AD80(void);
#pragma use_lmw_stmw on
void fn_8012ADAC(s32 arg0, s32 arg1, u32 arg2);
#pragma use_lmw_stmw reset
void fn_8012AEC4(void *arg0);
void fn_8012AF4C(void *arg0) {
    void fn_8000C188(void *);
    f32 fn_80059F64(f32, f32, f32, f32);
    void fn_8005F7B0(void *, s32);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXScale(void *, f32, f32, f32);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXTrans(void *, f32, f32, f32);
    f64 cos(f32);
    f64 sin(f32);
    extern const f32 lbl_8036A410;
    extern const f32 lbl_8036A420;
    extern const f32 lbl_8036A424;
    extern const f32 lbl_8036A434;
    extern const f32 lbl_8036A460;
    extern const f32 lbl_8036A468;
    extern const f32 lbl_8036A46C;
    extern const f32 lbl_8036A474;
    extern const f32 lbl_8036A470;
    extern const f32 lbl_8036A478;

    u8 sp98[0x30];
    u8 sp68[0x30];
    u8 sp38[0x30];
    u8 sp8[0x30];
    register void *node;
    register f32 x;
    void *sub;
    f32 scale;
    f32 z;
    f32 y;
    register void *self;

    self = arg0;
    *(s32 *)((u8 *)self + 0x40) = *(s32 *)((u8 *)self + 0x40) + 1;
    sub = *(void **)((u8 *)self + 0x38);
    node = (u8 *)sub + 0x14;
    scale = *(f32 *)((u8 *)sub + 8);
    z = *(f32 *)((u8 *)sub + 0xC);
    y = (f32)*(s8 *)((u8 *)sub + 1);
    x = (f32)*(s8 *)((u8 *)sub + 0);

    z += fn_80059F64(lbl_8036A420, lbl_8036A460, lbl_8036A468, (f32)*(s32 *)((u8 *)self + 0x40));
    x = (lbl_8036A46C * (f32)sin((f32)*(s32 *)((u8 *)self + 0x40))) + x;
    y = (lbl_8036A46C * (f32)cos((f32)*(s32 *)((u8 *)self + 0x40))) + y;

    PSMTXScale(sp98, lbl_8036A470, lbl_8036A470, lbl_8036A470);
    PSMTXRotRad(sp68, 0x58, lbl_8036A474);
    PSMTXConcat(sp68, sp98, sp8);
    PSMTXTrans(sp38, lbl_8036A478, lbl_8036A478, lbl_8036A420);
    PSMTXConcat(sp38, sp8, sp8);
    PSMTXRotRad(sp68, 0x5A, lbl_8036A434 * scale);
    PSMTXConcat(sp68, sp8, sp8);
    PSMTXTrans(sp38, lbl_8036A410, lbl_8036A410, lbl_8036A420);
    PSMTXConcat(sp38, sp8, sp8);
    PSMTXTrans(sp38, x, y, z);
    PSMTXConcat(sp38, sp8, (u8 *)node + 0x10);

    fn_8005F7B0(node, fn_80059F64(lbl_8036A424, lbl_8036A420, lbl_8036A468, (f32)*(s32 *)((u8 *)self + 0x40)));
    node = (u8 *)*(void **)((u8 *)self + 0x3C) + 0x14;
    fn_8005F7B0(node, fn_80059F64(lbl_8036A420, lbl_8036A424, lbl_8036A468, (f32)*(s32 *)((u8 *)self + 0x40)));

    if ((f32)*(s32 *)((u8 *)self + 0x40) >= lbl_8036A468) {
        fn_8000C188(self);
    }
}
void fn_8012B230(void *arg0) {
    u8 fn_80049D84(void *);
    void fn_800498A4(void *, s32, s32);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXMultVec(void *, void *, void *);
    void *fn_80053C30(void *, void *);
    f32 fn_80023068(void *, f32, f32);
    void fn_800536B0(void *, f32, f32, f32);
    extern s32 lbl_802756F8[];
    extern u8 lbl_80275740[];
    extern u8 lbl_802CA518[];
    extern const f32 lbl_8036A434;
    extern const f32 lbl_8036A410;
    u8 mtx[0x30];
    s32 vec[3];
    f32 x;
    f32 y;
    f32 fx;
    f32 fy;
    void *effect;
    void *obj;
    s32 *src;

    *(s32 *)((u8 *)arg0 + 0x40) = 0;
    obj = *(void **)((u8 *)arg0 + 0x3C);
    *(u8 *)((u8 *)obj + 2) &= ~1;
    if ((u8)fn_80049D84(*(void **)((u8 *)arg0 + 0x3C)) != 0) {
        fn_800498A4(*(void **)((u8 *)arg0 + 0x3C), 0, 0);
    }
    src = lbl_802756F8;
    vec[0] = src[0];
    vec[1] = src[1];
    vec[2] = src[2];
    PSMTXRotRad(mtx, 0x5A, lbl_8036A434 * *(f32 *)((u8 *)*(void **)((u8 *)arg0 + 0x3C) + 8));
    PSMTXMultVec(mtx, vec, vec);
    fx = lbl_8036A410 + (f32)*(s32 *)((u8 *)arg0 + 0x30);
    fy = lbl_8036A410 + (f32)*(s32 *)((u8 *)arg0 + 0x34);
    x = fx + ((f32 *)vec)[0];
    y = fy + ((f32 *)vec)[1];
    effect = fn_80053C30(lbl_80275740 + 0x1A7, arg0);
    fn_800536B0(effect, x, y, fn_80023068(lbl_802CA518, x, y));
}

void fn_8012B394(void);


void fn_8012B3C0(s32 arg0, s32 arg1, s32 arg2);


extern u8 lbl_80290A40[16];
void fn_8012B42C(s32 arg0);


void fn_8012B458(void *arg0);
#pragma optimization_level 3
void fn_8012B488(s32 arg0);
#pragma optimization_level reset
void fn_8012B554(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs on
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void fn_8012B7DC(void *self);
#pragma pop
void fn_8012C21C(void *arg0);


void fn_8012C2CC(void *arg0);


void fn_8012C330(void *arg0);
#include "common.h"
#include "structs.h"

extern s32 lbl_80367A88;

