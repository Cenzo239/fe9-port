// Segment 0x80088d0c-0x80088f34 of fepor unit text_800852BC (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* the unit's status bytes 0x1A4/0x1A5 are written byte by byte (console order):
   a 16-bit read of the pair must be big-endian */
#define FE9_BE16(p) fe9_ld16(p)
#else
#define FE9_BE16(p) (*(u16 *)(p))
#endif
extern const f32 lbl_80369418;
extern const f32 lbl_8036944C;
extern const f32 lbl_80369458;
extern const f32 lbl_80369464;
extern const f32 lbl_80369468;
#include "global.h"
typedef struct {
    f32 x, y;
    u8 unk8[4];
    s8 next;
    u8 type;
    u8 unkE[6];
} Menu888Entry;
extern void* lbl_803674E8;
extern f64 lbl_80369688;
extern f32 lbl_803696C8;
typedef struct { u16 a, b, c; } Fn89980Struct;
typedef struct { f32 a, b; } FloatPair892E8;

extern s32 lbl_803682F0;
extern u8 lbl_8026CC58[];
extern u8 lbl_80289998[];
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;
extern f64 lbl_803696C0;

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


void fn_800852BC(s32 arg0);


void fn_8008532C(s32 unused, s16 *p);


/* Draw the unit info panel: child widgets, gradient bar, and status text. */
void fn_80085360(void *proc);


void fn_8008563C(u8 *arg0, f32 x, f32 y, f32 w, f32 h);


void fn_80086020(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);


void fn_80086C14(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);


void fn_800875B4(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);
#pragma use_lmw_stmw on
void fn_80087F50(s32 arg0, f32 farg0, f32 farg1);


void fn_80088300(void *arg0);
#pragma optimization_level 3
#pragma opt_strength_reduction off
void fn_800888A4(void *arg0);
#pragma optimization_level reset
void fn_80088CC4(void *arg0);


void fn_80088D0C(void *arg0) {
    extern u8 lbl_8026C86C[], lbl_80330EAC[];
    void *MemAlloc(s32, void *, s32);
    void *fn_8003A114(void *);
    void *fn_8007BA4C(void *, s32);
    void *fn_80061870(void);
    void *fn_800506E0(void *, s32);
    s32 fn_800639B4(void *);
    void fn_8006140C(void *);
    void fn_801A7218(void *, void *, s32);
    void fn_8007DD78(void *);
    u8 *p, *unit, *actor, *q;
    s32 n;
    p = MemAlloc(0x68, lbl_8026C86C + 0x3E8, 0);
    *(void **)((u8 *)arg0+0x30)=p;
    *(u32 *)(p+0x58)=*(u32 *)((u8 *)arg0+0x34);
    *(u32 *)p=*(u32 *)((u8 *)arg0+0x38);
    if(arg0 != NULL) {
        p=*(void **)((u8 *)arg0+0x30);
        if(*(void **)(p+0x58) != NULL) {
            *(s16 *)(p+4)=0;
            *(s16 *)(p+6)=0;
            *(f32 *)(p+0x64)=lbl_80369418;
            *(void **)(p+0x5C)=fn_8007BA4C(fn_8003A114(*(void **)(p+0x58)),0);
            *(void **)(p+0x60)=fn_80061870();
            *(void **)(*(u8 **)(p+0x60)+4)=*(u8 **)(p+0x58)+0x1C;
            actor=*(u8 **)(p+0x60);
            *(u32 *)actor = (*(u32 *)actor | 0x50020000) | 0x8400;
            *(s32 *)(*(u8 **)(p+0x60)+0x44)=fn_800639B4(fn_800506E0(*(void **)(p+0x58),0));
            fn_8006140C(*(void **)(p+0x60));
            fn_801A7218(lbl_80330EAC,*(void **)(p+0x58),-1);
            unit=*(u8 **)(p+0x58);
            n=0;
            *(s16 *)(p+0x24)=-1;
            *(s16 *)(p+0x26)=-1;
            *(s16 *)(p+0x28)=-1;
            *(s16 *)(p+0x2A)=-1;
            *(s16 *)(p+0x2C)=-1;
            if ((unit[0x1A4] >> 5) & 7) {
                n=1;
                *(s16 *)(p+0x24)=0x1B;
                *(s16 *)(p+0x2E)=(unit[0x1A4] >> 5) & 7;
            }
            if ((FE9_BE16(unit+0x1A4) >> 7) & 7) {
                q=p+n*2;
                n++;
                *(s16 *)(q+0x24)=28;
                *(s16 *)(q+0x2E)=(FE9_BE16(unit+0x1A4) >> 7) & 7;
            }
            if ((unit[0x1A5] >> 4) & 7) {
                q=p+n*2;
                n++;
                *(s16 *)(q+0x24)=29;
                *(s16 *)(q+0x2E)=(unit[0x1A5] >> 4) & 7;
            }
            if ((unit[0x1A4] >> 2) & 7) {
                q=p+n*2;
                n++;
                *(s16 *)(q+0x24)=30;
                *(s16 *)(q+0x2E)=(unit[0x1A4] >> 2) & 7;
            }
            if (unit[0x1A5] & 7) {
                q=p+n*2;
                *(s16 *)(q+0x24)=31;
                *(s16 *)(q+0x2E)=unit[0x1A5] & 7;
            }
            fn_8007DD78(p);
            p[8]=0xFF;
            *(f32 *)(p+0xC)=lbl_80369464;
            *(f32 *)(p+0x10)=lbl_8036944C;
            p[9]=lbl_80330708[0xA8];
            p[0xA]=0xFF;
            *(f32 *)(p+0x14)=lbl_80369468;
            *(f32 *)(p+0x18)=lbl_80369458;
        }
    }
}

void fn_80088F34(void);


void fn_80088F8C(void *arg0);
#pragma scheduling on
void fn_80088FFC(void *arg0);


void fn_800892E8(void *arg0);


void fn_800893E0(void *arg0);
#pragma scheduling reset
void fn_80089424(s32 arg0);


void fn_8000BFEC(void (*arg0)(void *));
void fn_80089490(void *);
void fn_80089460(void *arg0);
#pragma optimization_level 2
void fn_80089490(void *arg0);
#pragma optimization_level reset
s32 fn_800894F8(void);


s32 fn_80089524(void);


void fn_80089554(void);
#pragma global_optimizer off
void fn_800895B8(void);
#pragma global_optimizer reset
u16 fn_80089634(void);


u32 fn_80089640(void);


void fn_80089650(s32 arg0, s32 arg1);


void fn_80089680(void *arg0);


void fn_800898E4(void *arg0);


u32 fn_80089948(void);


void fn_80089970(void);
#pragma global_optimizer reset
#pragma peephole off
