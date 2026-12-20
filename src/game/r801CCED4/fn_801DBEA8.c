#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* clean rewrite (round 39): file-menu state struct view (see fn_801D8E80), 12-entry message-key table copied to
   the stack, "#F03" from the TU string pool: fn_801DBEA8. */

typedef struct Slot {          /* 0x34, at 0x7C */
    s16 flags;
    s16 state;
    s16 timer;
    s16 duration;
    s16 id;
    s16 index;
    s16 x;
    s16 y;
    s16 from;
    u8 pad12[2];
    s16 to;
    u8 pad16[2];
    char name[0x1C];
} Slot;

typedef struct MenuState {
    s32 x0;
    u8 pad4[0x11];
    s8 nSlots;                 /* 0x15 */
    u8 pad16[0x66];
    Slot slot[6];              /* 0x7C */
} MenuState;

typedef struct NameTable_801DBEA8 { const char *key[12]; } NameTable_801DBEA8;

const char *fn_8000E0E4(const char *key);
void *memset(void *dst, s32 c, u32 n);
char *strcat(char *dst, const char *src);
char *strcpy(char *dst, const char *src);
extern NameTable_801DBEA8 lbl_8027E228;

/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_5BB "#F03"
static void StringPool_8027E258(const char **p) {
    *p = "\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o\000\223\372\226{\214\352\000English\000German\000French\000Spanish\000Italian\000Dutch\000-\000C\000B\000A\000chap1.cms\000chap2.cms\000chap3.cms\000chap4.cms\000chap5.cms\000chap6.cms\000chap7.cms\000chap8.cms\000chap9.cms\000chap10.cms\000chap11.cms\000chap12.cms\000chap13.cms\000chap14.cms\000chap15.cms\000chap16.cms\000chap17.cms\000chap18.cms\000chap19.cms\000chap20.cms\000chap21.cms\000chap22.cms\000chap23.cms\000chap24.cms\000chap25.cms\000chap26.cms\000chap27.cms\000chap28.cms\000chap30.cms\000chap31.cms\000chap_nodata.cms\000chap_tut.cms\000chap_epi.cms\000chap_trial.cms\000E_LoadChapTex\000E_FileMenuWait\000FM_START\000FM_LOAD\000FM_CONTINUE\000FM_COPY\000FM_DELETE\000FM_SAVE\000FM_EXTRA\000FM_SOUNDROOM\000FM_EXTRAMAP\000FM_ILLUST\000FM_MOVIE\000FM_CONNECT\000E_FileMenuMessWin\000E_FileMenu\000\000window/filemenu.cms\000SFX_SYS_SAVE_ERROR1\000FM_ERR_NOCARD\000#P027%s\201@#P028%s\000FM_remain\000FM_END\000SFX_SYS_SELECT1\000SFX_SYS_CANCEL1\000FM_Q_START_NO_CARD\000FM_Q_SELECT_RANK\000SFX_SYS_SELECT3\000SFX_SYS_CURSOR_WINDOW_MOVE2\000FM_ERR_N8192\000FM_ERR_WRONG\000FM_ERR_BROKEN3\000FM_ERR_BROKEN\000FM_Q_INIT_CARD\000FM_INITING_CARD\000FM_INIT_CARD_END\000FM_ERR_INIT_CARD\000FM_ERR_BROKEN2\000FM_ERR_IO\000FM_ERR_NOFILE\000FM_CREATING\000FM_CREATE_END\000FM_ERR_CREATE\000FM_WRED_RPT\000FM_ERR_OTHERCARD\000FM_ERR_FATAL\000FM_CHECK\000FM_END2\000SFX_SYS_CURSOR_WINDOW_MOVE1\000FM_Q_INTR_DELETE\000SFX_SYS_FILE_SELECT1\000FM_ERR_DELETE_INTR\000FM_Q_SELECT_EXP\000FM_SAVING\000FM_ERR_SAVE\000SFX_SYS_SAVE_OK1\000FM_ERR_START\000FM_ERR_LOAD\000FM_ERR_CONTINUE\000FM_COPYING\000FM_ERR_COPY\000FM_Q_SURE_DELETE\000FM_DELETING\000SFX_SYS_SAVE_DELETE1\000FM_ERR_DELETE\000FM_Q_SURE_SAVE\000Please Select Chapter\000SFX_SYS_MISS1\000FM_BASES\000FM_SALLY\000FM_PART2\000FM_PART3\000FM_PART4\000FM_CLEAR";
    *p = S_5BB;
}

static inline void ClearSlot(Slot *s) {
    s->state = 0;
    s->flags = 0;
}

void fn_801DBEA8(MenuState *m, s16 id) {
    NameTable_801DBEA8 names;
    s16 n;
    s32 i;
    char *name;

    for (i = 0; i < 6; i++) {
        ClearSlot(&m->slot[i]);
    }
    n = m->nSlots;
    names = lbl_8027E228;
    memset(&m->slot[0], 0, sizeof(Slot));
    ClearSlot(&m->slot[0]);
    name = m->slot[0].name;
    m->slot[0].index = n;
    m->slot[0].id = id;
    m->slot[0].state = 100;
    strcpy(name, S_5BB);
    strcat(name, fn_8000E0E4(names.key[m->slot[0].id]));
    m->slot[0].state = 300;
    m->slot[0].flags |= 2;
    m->nSlots = 1;
}
#pragma use_lmw_stmw reset
