#include "m2c_prelude.h"

#pragma cplusplus on
/* fn_801451BC: stops every active environment channel whose sound name starts
   with "SFX_ARAM_" (the same loop as StopAramEnv in fn_80147188), then calls
   fn_800B3194. */
struct B0_801451BC { char **name; s32 x4; };
struct Chan_801451BC : B0_801451BC {
    virtual void v0();
    virtual void v1();
    virtual void Stop();          /* 0x10 */
    u8 flags;                     /* 0xc */
    u8 pad[0x23];
};

extern "C" {
extern Chan_801451BC lbl_803301A8[0x1c]; /* environment channels */
extern char lbl_80276BC8[];
s32 fn_800B3194(void);
}

static inline void StopEnv(s8 i) {
    if (i >= 0) {
        Chan_801451BC *c = &lbl_803301A8[i];
        if (c->flags & 1) {
            c->Stop();
        }
    }
}

extern "C" void fn_801451BC(void) {
    s32 i;
    for (i = 0; i < 0x1c; i++) {
        Chan_801451BC *c = &lbl_803301A8[i];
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
    fn_800B3194();
}
#pragma cplusplus reset
