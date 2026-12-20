#include "m2c_prelude.h"

#pragma cplusplus on
#pragma use_lmw_stmw on
/* Stop every sound channel (BGM, effects, environment), at once (t <= 0) or
   after a fade of t milliseconds; environment channels named "SFX_ARAM_..."
   are always stopped at once. */
struct B0_80147188 { char **name; s32 x4; };
struct Chan_80147188 : B0_80147188 {
    virtual void v0();
    virtual void v1();
    virtual void Stop();          /* 0x10 */
    u8 flags;                     /* 0xc */
    u8 padd[9];
    u8 x16;
    u8 pad17[0x11];
    u8 x28;
    u8 x29;
    u8 x2a;
    u8 pad2b;
    s16 x2c;
    s16 x2e;
};
/* the TU's three channel tables (defined in this translation unit, so the
   code addresses them from one base register) */
static u8 lbl_8032FF08[0xC0];     /* 4 BGM channels */
static u8 lbl_8032FFC8[0x1E0];    /* 10 effect channels */
static u8 lbl_803301A8[0x540];    /* 0x1c environment channels */
#define BGM_CH ((Chan_80147188 *)lbl_8032FF08)
#define SE_CH ((Chan_80147188 *)lbl_8032FFC8)
#define ENV_CH ((Chan_80147188 *)lbl_803301A8)

static void StaticPool_8032FF08(void **p) {
    *p = lbl_8032FF08;
    *p = lbl_8032FFC8;
    *p = lbl_803301A8;
}

extern "C" {
extern f32 lbl_8036A7A0;
extern char lbl_80276BC8[];
s32 fn_800B3194(void);
}

static inline void FadeStop(Chan_80147188 *c, s32 t) {
    if (c->flags & 1) {
        if ((s16)t <= 0) {
            c->Stop();
        } else if (!(c->flags & 8)) {
            s16 n = (s32)((s32)(s16)t / lbl_8036A7A0);
            if (n <= 0) n = 1;
            c->x28 = c->x16;
            c->x29 = 0;
            c->x2e = n;
            c->x2c = 0;
            c->flags |= 8;
        }
    }
}

static inline void FadeStopAll(Chan_80147188 *tbl, s32 n, s32 t) {
    s32 i;
    for (i = 0; i < n; i++) {
        FadeStop(&tbl[i], t);
    }
}

static inline void StopEnv(s8 i) {
    s32 j = i;
    if (j >= 0) {
        Chan_80147188 *c = &ENV_CH[j];
        if (c->flags & 1) {
            c->Stop();
        }
    }
}

static inline void StopAramEnv(void) {
    s32 i;

    for (i = 0; i < 0x1c; i++) {
        Chan_80147188 *c = &ENV_CH[i];
        if (c->flags & 1) {
            const char *q = *c->name;
            const char *p = lbl_80276BC8 + 0x8a; /* "SFX_ARAM_" */
            while (*q != 0) {
                if (*p == 0) {
                    StopEnv(i);
                    break;
                }
                if (*p++ != *q++) {
                    break;
                }
            }
        }
    }
}

extern "C" void fn_80147188(s32 t) {
    FadeStopAll(BGM_CH, 4, t);
    FadeStopAll(SE_CH, 10, t);
    FadeStopAll(ENV_CH, 0x1c, t);
    StopAramEnv();
    fn_800B3194();
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset
