#include "m2c_prelude.h"

#pragma cplusplus on
#pragma use_lmw_stmw on
/* fn_80070798: lays out a vertical menu: the box's width (x8) becomes the widest item
   label, then the items (ids at list->ids, count list->count) are spread evenly over
   the box's height (virtual 0x50), each at the column given by virtual 0x4C. */

struct MenuItem_80070798;
struct Text_80070798 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual const char *GetLabel(MenuItem_80070798 *item); /* 0x18 */
};
struct MenuItem_80070798 {
    u8 pad[0x30];
    s16 x;                      /* 0x30 */
    s16 y;                      /* 0x32 */
    Text_80070798 *text;        /* 0x34 */
};
struct MenuList_80070798 {
    u8 pad[0x40];
    u8 ids[0x20];               /* 0x40 */
    s8 count;                   /* 0x60 */
};
struct Box_80070798 {
    u8 pad[4];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16();
    virtual s16 GetColumn(s32 height); /* 0x4C */
    virtual s16 GetHeight();           /* 0x50 */
    s16 width;                  /* 0x08 */
};

extern "C" {
MenuItem_80070798 *fn_8000B908(u8 id);
s32 fn_80010B78(const char *str, s32 arg1, f32 scale);
extern f32 lbl_803692E0;

void fn_80070798(Box_80070798 *box, MenuList_80070798 *list) {
    s8 n;
    s16 height;
    s16 step;
    s16 col;
    s16 y;

    box->width = 0;
    for (s32 i = 0; i < list->count; i++) {
        s16 w = fn_80010B78(fn_8000B908(list->ids[i])->text->GetLabel(fn_8000B908(list->ids[i])), -1, lbl_803692E0);
        if (w >= box->width) {
            box->width = w;
        }
    }
    n = list->count;
    height = box->GetHeight();
    step = height / (n + 1);
    y = step;
    col = box->GetColumn(height);
    for (s32 i = 0; i < n; i++) {
        fn_8000B908(list->ids[i])->x = y;
        fn_8000B908(list->ids[i])->y = col;
        y += step;
    }
}
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset
