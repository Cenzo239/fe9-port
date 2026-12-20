#include "m2c_prelude.h"

#pragma use_lmw_stmw on

typedef struct ChapTex_801DE0EC {
    s32 id;
    const char *name;
    u32 tex;
} ChapTex_801DE0EC;

void fn_8000BF00(void *);
void fn_8000CAA0(void *, s32);
void fn_8005C8B4(const char *);
void fn_8006EDA0(u32 *);
s32 sprintf(char *buf, const char *fmt, ...);

extern ChapTex_801DE0EC lbl_80299A78[40];
extern u8 lbl_80299C58[0x1C];

/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_661 "window/chapter2/%s"
static void StringPool_8027E258(const char **p) {
    *p = "\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o\000\223\372\226{\214\352\000English\000German\000French\000Spanish\000Italian\000Dutch\000-\000C\000B\000A\000chap1.cms\000chap2.cms\000chap3.cms\000chap4.cms\000chap5.cms\000chap6.cms\000chap7.cms\000chap8.cms\000chap9.cms\000chap10.cms\000chap11.cms\000chap12.cms\000chap13.cms\000chap14.cms\000chap15.cms\000chap16.cms\000chap17.cms\000chap18.cms\000chap19.cms\000chap20.cms\000chap21.cms\000chap22.cms\000chap23.cms\000chap24.cms\000chap25.cms\000chap26.cms\000chap27.cms\000chap28.cms\000chap30.cms\000chap31.cms\000chap_nodata.cms\000chap_tut.cms\000chap_epi.cms\000chap_trial.cms\000E_LoadChapTex\000E_FileMenuWait\000FM_START\000FM_LOAD\000FM_CONTINUE\000FM_COPY\000FM_DELETE\000FM_SAVE\000FM_EXTRA\000FM_SOUNDROOM\000FM_EXTRAMAP\000FM_ILLUST\000FM_MOVIE\000FM_CONNECT\000E_FileMenuMessWin\000E_FileMenu\000\000window/filemenu.cms\000SFX_SYS_SAVE_ERROR1\000FM_ERR_NOCARD\000#P027%s\201@#P028%s\000FM_remain\000FM_END\000SFX_SYS_SELECT1\000SFX_SYS_CANCEL1\000FM_Q_START_NO_CARD\000FM_Q_SELECT_RANK\000SFX_SYS_SELECT3\000SFX_SYS_CURSOR_WINDOW_MOVE2\000FM_ERR_N8192\000FM_ERR_WRONG\000FM_ERR_BROKEN3\000FM_ERR_BROKEN\000FM_Q_INIT_CARD\000FM_INITING_CARD\000FM_INIT_CARD_END\000FM_ERR_INIT_CARD\000FM_ERR_BROKEN2\000FM_ERR_IO\000FM_ERR_NOFILE\000FM_CREATING\000FM_CREATE_END\000FM_ERR_CREATE\000FM_WRED_RPT\000FM_ERR_OTHERCARD\000FM_ERR_FATAL\000FM_CHECK\000FM_END2\000SFX_SYS_CURSOR_WINDOW_MOVE1\000FM_Q_INTR_DELETE\000SFX_SYS_FILE_SELECT1\000FM_ERR_DELETE_INTR\000FM_Q_SELECT_EXP\000FM_SAVING\000FM_ERR_SAVE\000SFX_SYS_SAVE_OK1\000FM_ERR_START\000FM_ERR_LOAD\000FM_ERR_CONTINUE\000FM_COPYING\000FM_ERR_COPY\000FM_Q_SURE_DELETE\000FM_DELETING\000SFX_SYS_SAVE_DELETE1\000FM_ERR_DELETE\000FM_Q_SURE_SAVE\000Please Select Chapter\000SFX_SYS_MISS1\000FM_BASES\000FM_SALLY\000FM_PART2\000FM_PART3\000FM_PART4\000FM_CLEAR\000#F03\000%02d\000:\000FM_YES\000FM_NO\000FM_NORMAL\000FM_HARD\000FM_MANIAC\000FM_RND\000FM_HASUU\000Prologue\000Chapter9\000Chapter13\000Chapter16\000FM_NORMAL_EX\000FM_HARD_EX\000FM_MANIAC_EX\000FM_RND_EX\000FM_HASUU_EX";
    *p = S_661;
}

static inline ChapTex_801DE0EC *FindChapTex(ChapTex_801DE0EC *tbl, s32 id) {
    ChapTex_801DE0EC *e = tbl;
    s32 i;
    for (i = 0; i < 40; i++, e++) {
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

void fn_801DE0EC(s32 *ids, s32 parent) {
    char path[0x40];
    ChapTex_801DE0EC *tbl;
    s32 i;

    fn_8000BF00(lbl_80299C58);
    tbl = lbl_80299A78;
    for (i = 0; i < 40; i++) {
        if (tbl[i].tex != 0) {
            fn_8006EDA0(&tbl[i].tex);
        }
        tbl[i].tex = 0;
    }
    while (*ids != -1) {
        ChapTex_801DE0EC *e = FindChapTex(tbl, *ids);
        if (e != NULL) {
            sprintf(path, S_661, e->name);
            fn_8005C8B4(path);
        }
        ids++;
    }
    fn_8000CAA0(lbl_80299C58, parent);
}
#pragma use_lmw_stmw reset
