#include "m2c_prelude.h"

extern u8 *lbl_802984C0[];
static inline u8 **GetTbl(s32 k) { u8 **r = 0; switch (k) { case 0: r = lbl_802984C0; break; } return r; }
static inline s32 Width(s32 k) {
    s32 n = 0;
    u8 **p = GetTbl(k);
    while ((s32)**p != 10) { p++; n++; }
    return n;
}
s32 fn_801CD548(s32 k) {
    s32 n = 0;
    s16 w = Width(k) + 1;
    u8 **p = GetTbl(k);
    while (*p != 0) { p += w; n++; }
    return n;
}
