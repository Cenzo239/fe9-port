#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (m2c, rewritten in round 32: real prototypes, no fake arguments, item struct view, GXColor locals, sprite/table inline helpers, string literals): fn_801D9FA4. Not built; compiles with cflags_game but does not match (round 33: float constants as literals so the glow loop hoists 520/56, s32 bx/by in the timer block, TU string pool
   StringPool_8027E258 for "%02d"/":" at lbl_8027E258+0x5C0; 250/1412 words differ, right size, 2 scheduling ops,
   the rest register colouring: original has item in r31, x/y in r29/r30, sprite-helper locals lower). */

typedef struct GXColor { u8 r; u8 g; u8 b; u8 a; } GXColor;
typedef struct TexSize { u16 h; u16 w; } TexSize;
typedef struct TexEntry { s32 key; u8 pad4[4]; void *tex; } TexEntry;

void fn_800075D8(void);
void fn_800076AC(u8 r, u8 g, u8 b, u8 a);
void fn_80007818(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void fn_80007838(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void fn_80007870(f32 arg0);
void fn_80007884(void);
void fn_80007898(s32 arg0);
void fn_80009B80(u8 alpha);
void fn_80009B8C(u8 alpha);
void fn_80009C0C(f32 arg0);
void fn_80009D74(f32 x, f32 y, f32 z, f32 scale);
void fn_80009F90(void *arg0, s32 arg1, u16 flags);
void fn_8000A174(s32 arg0, u16 arg1);
void fn_8000A248(void);
void fn_8000A258(void);
void fn_8001003C(s16 x, s16 y, u8 color, u8 mode, u8 flags, f32 scale, f32 angle, const char *fmt, ...);
s32 fn_80010B78(const char *str, s32 arg1, f32 scale);
TexSize **fn_8006EDD8(void *arg0, s32 arg1);
GXColor *fn_8018D900(u8 arg0);
extern TexEntry lbl_80299A78[40];
extern void *lbl_803682E4;



typedef struct Item {          /* 0x4C */
    s16 flags;
    u8 pad2[8];
    s16 x;
    s16 y;
    u8 padE[8];
    u8 key1;
    u8 key2;
    s8 name1[0x10];
    s8 name2[0x10];
    u16 sprite1;
    u16 sprite2;
    s16 fade;
    s16 glow;
    s32 val[3];
} Item;

static inline void DrawSprite(s32 id, f32 x, f32 y) {
    TexSize *size = *fn_8006EDD8(lbl_803682E4, id);
    f32 h = size->h;
    f32 w = size->w;
    GXColor c = *fn_8018D900(1);
    TexSize *size2 = *fn_8006EDD8(lbl_803682E4, id);
    u16 w2 = size2->w;
    u16 h2 = size2->h;
    fn_8000A258();
    fn_80009F90(lbl_803682E4, id, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870(0.0f);
    fn_80007838(x, y, 0.0f, 0.0f);
    fn_80007818(x + w, y + h, w2, h2);
    fn_800076AC(c.r, c.g, c.b, 0xFF);
    fn_800075D8();
    fn_80007884();
}

static inline void DrawGlow(s32 id, f32 x, f32 y, f32 w, f32 h, u8 alpha) {
    GXColor c = *fn_8018D900(1);
    TexSize *size = *fn_8006EDD8(lbl_803682E4, id);
    u16 w2 = size->w;
    u16 h2 = size->h;
    fn_8000A258();
    fn_80009F90(lbl_803682E4, id, 0x21);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870(0.0f);
    fn_80007838(x, y, 0.0f, 0.0f);
    fn_80007818(x + w, y + h, w2, h2);
    fn_800076AC(c.r, c.g, c.b, alpha);
    fn_800075D8();
    fn_80007884();
}

static inline TexEntry *FindEntry(s32 key) {
    TexEntry *e = lbl_80299A78;
    s32 i;
    for (i = 0; i < 40; e++, i++) {
        if (key == e->key) {
            return e;
        }
    }
    return NULL;
}

static inline void *FindTex(s32 key) {
    TexEntry *e = FindEntry(key);
    if (e != NULL) {
        return e->tex;
    }
    return NULL;
}

static inline void DrawTex(void *tex, s16 x, s16 y) {
    TexSize *size = *fn_8006EDD8(tex, 0);
    u16 w = size->w;
    u16 h = size->h;
    fn_8000A258();
    fn_80009F90(tex, 0, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(x, y, 0.0f, 0.0f);
    fn_80007818(x + w, y + h, w, h);
    fn_80007884();
}

static void StringPool_8027E258(const char **p) {
    *p = "\x82""\xC8""\x82""\xB5""";
    *p = "\x83""v\x83""\x8C""\x83""C\x83""\x84""\x81""[";
    *p = "\x82""b\x82""o";
    *p = "\x93""\xFA""\x96""{\x8C""\xEA""";
    *p = "English";
    *p = "German";
    *p = "French";
    *p = "Spanish";
    *p = "Italian";
    *p = "Dutch";
    *p = "-";
    *p = "C";
    *p = "B";
    *p = "A";
    *p = "chap1.cms";
    *p = "chap2.cms";
    *p = "chap3.cms";
    *p = "chap4.cms";
    *p = "chap5.cms";
    *p = "chap6.cms";
    *p = "chap7.cms";
    *p = "chap8.cms";
    *p = "chap9.cms";
    *p = "chap10.cms";
    *p = "chap11.cms";
    *p = "chap12.cms";
    *p = "chap13.cms";
    *p = "chap14.cms";
    *p = "chap15.cms";
    *p = "chap16.cms";
    *p = "chap17.cms";
    *p = "chap18.cms";
    *p = "chap19.cms";
    *p = "chap20.cms";
    *p = "chap21.cms";
    *p = "chap22.cms";
    *p = "chap23.cms";
    *p = "chap24.cms";
    *p = "chap25.cms";
    *p = "chap26.cms";
    *p = "chap27.cms";
    *p = "chap28.cms";
    *p = "chap30.cms";
    *p = "chap31.cms";
    *p = "chap_nodata.cms";
    *p = "chap_tut.cms";
    *p = "chap_epi.cms";
    *p = "chap_trial.cms";
    *p = "E_LoadChapTex";
    *p = "E_FileMenuWait";
    *p = "FM_START";
    *p = "FM_LOAD";
    *p = "FM_CONTINUE";
    *p = "FM_COPY";
    *p = "FM_DELETE";
    *p = "FM_SAVE";
    *p = "FM_EXTRA";
    *p = "FM_SOUNDROOM";
    *p = "FM_EXTRAMAP";
    *p = "FM_ILLUST";
    *p = "FM_MOVIE";
    *p = "FM_CONNECT";
    *p = "E_FileMenuMessWin";
    *p = "E_FileMenu";
    *p = "";
    *p = "window/filemenu.cms";
    *p = "SFX_SYS_SAVE_ERROR1";
    *p = "FM_ERR_NOCARD";
    *p = "#P027%s\x81""@#P028%s";
    *p = "FM_remain";
    *p = "FM_END";
    *p = "SFX_SYS_SELECT1";
    *p = "SFX_SYS_CANCEL1";
    *p = "FM_Q_START_NO_CARD";
    *p = "FM_Q_SELECT_RANK";
    *p = "SFX_SYS_SELECT3";
    *p = "SFX_SYS_CURSOR_WINDOW_MOVE2";
    *p = "FM_ERR_N8192";
    *p = "FM_ERR_WRONG";
    *p = "FM_ERR_BROKEN3";
    *p = "FM_ERR_BROKEN";
    *p = "FM_Q_INIT_CARD";
    *p = "FM_INITING_CARD";
    *p = "FM_INIT_CARD_END";
    *p = "FM_ERR_INIT_CARD";
    *p = "FM_ERR_BROKEN2";
    *p = "FM_ERR_IO";
    *p = "FM_ERR_NOFILE";
    *p = "FM_CREATING";
    *p = "FM_CREATE_END";
    *p = "FM_ERR_CREATE";
    *p = "FM_WRED_RPT";
    *p = "FM_ERR_OTHERCARD";
    *p = "FM_ERR_FATAL";
    *p = "FM_CHECK";
    *p = "FM_END2";
    *p = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    *p = "FM_Q_INTR_DELETE";
    *p = "SFX_SYS_FILE_SELECT1";
    *p = "FM_ERR_DELETE_INTR";
    *p = "FM_Q_SELECT_EXP";
    *p = "FM_SAVING";
    *p = "FM_ERR_SAVE";
    *p = "SFX_SYS_SAVE_OK1";
    *p = "FM_ERR_START";
    *p = "FM_ERR_LOAD";
    *p = "FM_ERR_CONTINUE";
    *p = "FM_COPYING";
    *p = "FM_ERR_COPY";
    *p = "FM_Q_SURE_DELETE";
    *p = "FM_DELETING";
    *p = "SFX_SYS_SAVE_DELETE1";
    *p = "FM_ERR_DELETE";
    *p = "FM_Q_SURE_SAVE";
    *p = "Please Select Chapter";
    *p = "SFX_SYS_MISS1";
    *p = "FM_BASES";
    *p = "FM_SALLY";
    *p = "FM_PART2";
    *p = "FM_PART3";
    *p = "FM_PART4";
    *p = "FM_CLEAR";
    *p = "#F03";
    *p = "%02d";
    *p = ":";
}

void fn_801D9FA4(Item *item) {
    s32 i;
    void *tex;
    s16 x;
    s16 y;

    fn_8000A258();
    fn_80009D74(0.0f, 0.0f, 120.0f, 1.0f);
    fn_8000A248();
    if (!(item->flags & 1)) {
        return;
    }
    if (item->flags & 2) {
        fn_8000A258();
        fn_80009B80(0x80);
        fn_8000A248();
    } else {
        fn_8000A258();
        fn_80009B80(0x40);
        fn_8000A248();
    }

    fn_8000A258();
    fn_80009B8C(item->fade);
    fn_8000A248();
    DrawSprite(item->sprite1, item->x, item->y);
    fn_8000A258();
    fn_80009C0C(-2.0f);
    fn_8000A248();
    DrawSprite(5, item->x, item->y);
    x = item->x + 0x61;
    y = item->y + 0xD;
    if (item->flags & 4) {
        tex = FindTex(item->key1);
        if (tex != NULL) {
            DrawTex(tex, x, y);
        }
        if (item->name1[0] != 0) {
            s32 tw;
            fn_8000A258();
            fn_8000A174(0, 0x13);
            fn_8000A248();
            tw = fn_80010B78(item->name1, -1, 1.2f);
            fn_8001003C((f32)(item->x + 0x1BE) - 0.5f * (f32)tw, item->y + 0xC, 6, 1, 0, 1.2f, 0.0f, item->name1);
        }
    } else {
        tex = FindTex(99);
        if (tex != NULL) {
            DrawTex(tex, x, y);
        }
    }
    fn_8000A258();
    fn_80009C0C(2.0f);
    fn_8000A248();

    if (0xFF - item->fade != 0) {
        fn_8000A258();
        fn_80009B8C(0xFF);
        fn_8000A248();
        DrawSprite(item->sprite2, item->x, item->y);
        fn_8000A258();
        fn_80009C0C(-1.0f);
        fn_8000A248();
        DrawSprite(5, item->x, item->y);
        fn_8000A258();
        fn_80009B8C(0xFF - item->fade);
        fn_8000A248();
        x = item->x + 0x61;
        y = item->y + 0xD;
        if (item->flags & 0x40) {
            tex = FindTex(item->key2);
            if (tex != NULL) {
                DrawTex(tex, x, y);
            }
            if (item->name2[0] != 0) {
                s32 tw;
                fn_8000A258();
                fn_8000A174(0, 0x13);
                fn_8000A248();
                tw = fn_80010B78(item->name2, -1, 1.2f);
                fn_8001003C((f32)(item->x + 0x1BE) - 0.5f * (f32)tw, item->y + 0xC, 6, 1, 0, 1.2f, 0.0f, item->name2);
            }
        } else {
            tex = FindTex(99);
            if (tex != NULL) {
                DrawTex(tex, x, y);
            }
        }
        fn_8000A258();
        fn_80009C0C(1.0f);
        fn_8000A248();
    }

    if (item->flags & 0x10) {
        fn_8000A258();
        fn_80009B8C(item->fade);
        fn_8000A248();
        fn_8000A258();
        fn_80009C0C(-2.0f);
        fn_8000A248();
        for (i = 0; i < 3; i++) {
            DrawGlow(item->sprite1, item->x, item->y, 520.0f, 56.0f, item->glow);
            DrawGlow(5, item->x, item->y, 520.0f, 56.0f, item->glow);
        }
        fn_8000A258();
        fn_80009C0C(2.0f);
        fn_8000A248();
    }
    if (0xFF - item->fade != 0) {
        fn_8000A258();
        fn_80009B8C(0xFF - item->fade);
        fn_8000A248();
        fn_8000A258();
        fn_80009C0C(-2.0f);
        fn_8000A248();
        if (item->flags & 0x10) {
            for (i = 0; i < 3; i++) {
                DrawGlow(item->sprite2, item->x, item->y, 520.0f, 56.0f, item->glow);
                DrawGlow(5, item->x, item->y, 520.0f, 56.0f, item->glow);
            }
        }
        fn_8000A258();
        fn_80009C0C(2.0f);
        fn_8000A248();
    }

    fn_8000A258();
    fn_80009B80(0x80);
    fn_8000A248();
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
    if ((item->flags & 4) && (item->flags & 2)) {
        s32 bx = item->x + 0x1AC;
        s32 by = item->y + 0x28;
        fn_8000A258();
        fn_80009C0C(-5.0f);
        fn_8000A248();
        DrawSprite(6, bx, by);
        fn_8000A258();
        fn_80009C0C(-1.0f);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C(bx + 0xA, by + 0x1A, 2, 0, 0, 1.0f, 0.0f, "%02d", item->val[0]);
        fn_8001003C(bx + 0x22, by + 0x18, 2, 0, 0, 1.0f, 0.0f, ":");
        fn_8001003C(bx + 0x2A, by + 0x1A, 2, 0, 0, 1.0f, 0.0f, "%02d", item->val[1]);
        fn_8001003C(bx + 0x42, by + 0x18, 2, 0, 0, 1.0f, 0.0f, ":");
        fn_8001003C(bx + 0x4A, by + 0x1A, 2, 0, 0, 1.0f, 0.0f, "%02d", item->val[2]);
        fn_8000A258();
        fn_80009C0C(6.0f);
        fn_8000A248();
    }
}
#pragma use_lmw_stmw reset
