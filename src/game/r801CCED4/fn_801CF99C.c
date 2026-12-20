#include "m2c_prelude.h"

/* strings of other functions in this translation unit (pool padding, see docs/MATCHING.md) */
static const char *StringPoolPad_8027DF20(void) { return "\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o\000-\000C\000B\000A\000RID_GMAP_ZENTAI\000RID_GMAP_CRIMEA\000RID_GMAP_GARIA\000RID_GMAP_DAYNE\000RID_GMAP_05\000RID_GMAP_07\000RID_GMAP_11\000RID_GMAP_13\000RID_GMAP_15\000RID_GMAP_19\000RID_GMAP_20\000RID_GMAP_21\000RID_GMAP_22\000RID_GMAP_23\000RID_GMAP_24\000RID_GMAP_25\000RID_GMAP_26\000RID_GMAP_27\000RID_GMAP_28\000RID_GMAP_30\000RID_GMAP_31\000E_GMapDisp\000E_MurakamiZ"; }
typedef struct { void *x0; void *x4; u8 pad[0x124]; char x12c[0x30]; } E_801CF99C;
extern E_801CF99C lbl_80331D00[2];
u32 fn_8005C6A0(const char *);
void fn_8006EEFC(void *, const char *);
void fn_8000C188(void *);
static inline u8 Load_801CF99C(E_801CF99C *e) {
    if (!(fn_8005C6A0("gmap/gmap.tpl") & 0x2000) || !(fn_8005C6A0(e->x12c) & 0x2000)) return 0;
    fn_8006EEFC(&e->x0, "gmap/gmap.tpl");
    fn_8006EEFC(&e->x4, e->x12c);
    return 1;
}
void fn_801CF99C(u8 *o) {
    if (Load_801CF99C(&lbl_80331D00[o[0x30]])) fn_8000C188(o);
}
