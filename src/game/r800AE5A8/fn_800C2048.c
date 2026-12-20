#include "m2c_prelude.h"

typedef struct EvScript { u8 pad[4]; char name[0x20]; char *strings; } EvScript;
typedef struct Ev {
    const char *x0; /* C function name, or 0 */
    s8 *code;
    EvScript *script;
    s8 type;
    s8 nargs;
    u8 pad[6];
    s16 x14, x16, x18, x1a, x1c, x1e;
} Ev;

Ev *fn_80013B60(Ev *);
u8 fn_800BDD08(void *, char *);
int strcmp(const char *, const char *);
extern char lbl_8026FE18[0x1e8];
extern u8 lbl_80330708[0x578];

/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_1D "MindGetItem"
#define S_29 "\012\012@7< C-minor\223o\230^\212\326\220\224\210\352\227\227 >\012\012"
#define S_47 "\202b\212\326\220\224/%s("
#define S_52 "arg"
#define S_56 ","
#define S_58 ")\012"
#define S_5B "@7%3d:"
#define S_62 "%s/"
#define S_66 "C-Func/"
#define S_6E "%s"
#define S_71 "Function"
#define S_7A "Complete"
#define S_83 "Gameover"
#define S_8C "Turn"
#define S_91 "TurnAfter"
#define S_9B "Area"
#define S_A0 "Poke"
#define S_A5 "Taiki"
#define S_AB "Talk"
#define S_B0 "BossTalk"
#define S_B9 "Die"
#define S_BD "LocalDie"
#define S_C6 "Achieve"
#define S_CE "BaseTalk"
#define S_D7 "Yell"
#define S_DC "Pickup"
#define S_E3 "[unknown]"
#define S_ED "local"
#define S_F3 "("
#define S_F5 "\"%s\""
#define S_FA "%d,%d,%s"
#define S_103 "%d,%d,%d,%d,%s,\"%s\""
#define S_117 "%d,%d,%d,\"%s\""
#define S_125 "true"
#define S_12A "false"
#define S_130 "\"%s\",\"%s\",%s,\"%s\""
#define S_142 "\"%s\",\"%s\",YL_%c"
#define S_152 "NCBA"
#define S_157 "\"%s\",\"%s\",%d"
#define S_164 "\012\012"
static void StringPool_8026FE18(const char **p) {
    *p = "-\000C\000B\000A\000\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o";
    *p = S_1D;
    *p = S_29;
    *p = S_47;
    *p = S_52;
    *p = S_56;
    *p = S_58;
    *p = S_5B;
    *p = S_62;
    *p = S_66;
    *p = S_6E;
    *p = S_71;
    *p = S_7A;
    *p = S_83;
    *p = S_8C;
    *p = S_91;
    *p = S_9B;
    *p = S_A0;
    *p = S_A5;
    *p = S_AB;
    *p = S_B0;
    *p = S_B9;
    *p = S_BD;
    *p = S_C6;
    *p = S_CE;
    *p = S_D7;
    *p = S_DC;
    *p = S_E3;
    *p = S_ED;
    *p = S_F3;
    *p = S_F5;
    *p = S_FA;
    *p = S_103;
    *p = S_117;
    *p = S_125;
    *p = S_12A;
    *p = S_130;
    *p = S_142;
    *p = S_152;
    *p = S_157;
    *p = S_164;
}


static inline char *EvString(Ev *e, u16 off) { return e->script->strings + off; }


/* Walks the event's bytecode up to its end (op 0) and, at the first call of
   "MindGetItem" (op 0x38, name offset in the next 2 bytes), returns the
   script string addressed by the last pushed constant (ops 0x1C-0x1E push an
   8-, 16- or 32-bit big-endian value). Other ops are skipped by their operand
   size. */
static inline char *FindMindGetItem(Ev *e) {
    s32 value = 0;
    s8 *p = e->code;
    u8 run = 1;
    while (run) {
        switch ((u8)*p++) {
        case 0x00:
            run = 0;
            break;
        case 0x01: case 0x03: case 0x05: case 0x07: case 0x09:
        case 0x0B: case 0x0D: case 0x0F: case 0x11: case 0x13:
        case 0x15: case 0x17: case 0x19: case 0x37: case 0x41:
            p += 1;
            break;
        case 0x02: case 0x04: case 0x06: case 0x08: case 0x0A:
        case 0x0C: case 0x0E: case 0x10: case 0x12: case 0x14:
        case 0x16: case 0x18: case 0x1A: case 0x3A: case 0x3B:
        case 0x3C: case 0x3D: case 0x3E:
            p += 2;
            break;
        case 0x1B: case 0x40:
            p += 4;
            break;
        case 0x1C:
            value = (u8)*p;
            p += 1;
            break;
        case 0x1D:
            value = (u8)p[0] << 8;
            value += (u8)p[1];
            value = (s16)value;
            p += 2;
            break;
        case 0x1E:
            value = (u8)p[0] << 24;
            value += (u8)p[1] << 16;
            value += (u8)p[2] << 8;
            value += (u8)p[3];
            p += 4;
            break;
        case 0x38: {
            s32 off = (u8)p[0] << 8;
            char *name;
            off += (u8)p[1];
            name = e->script->strings + (s16)off;
            p += 3;
            if (strcmp(S_1D, name) == 0) {
                return e->script->strings + value;
            }
            break;
        }
        }
    }
    return 0;
}

/* fn_800C2048: the item name given to MindGetItem by the type-5 event at
   (x, y) for which fn_800BDD08 on its x1A string returns 0, or 0. */
char *fn_800C2048(s8 x, s8 y) {
    Ev *e;
    for (e = fn_80013B60(0); e != 0; e = fn_80013B60(e)) {
        if (e->type == 5 && x == e->x14 && y == e->x16 &&
            !fn_800BDD08(lbl_80330708 + 0xb4, EvString(e, e->x1a))) {
            return FindMindGetItem(e);
        }
    }
    return 0;
}


/* C functions callable from event scripts (fn_800142C0 hands out the table). */
typedef struct EvFunc {
    const char *name;
    u8 pad[9];
    s8 nargs;
    u8 pad2[2];
} EvFunc;

void ConsolePrintf(const char *fmt, ...);
void fn_800142C0(EvFunc **funcs, s16 *count);
const char *fn_80015574(u32 id);

static inline const char *EvTypeName(s8 type) {
    switch (type) {
    case 0: return S_71;
    case 1: return S_7A;
    case 2: return S_83;
    case 3: return S_8C;
    case 6: return S_91;
    case 4: return S_9B;
    case 5: return S_A0;
    case 7: return S_A5;
    case 8: return S_AB;
    case 9: return S_B0;
    case 10: return S_B9;
    case 11: return S_BD;
    case 12: return S_C6;
    case 14: return S_CE;
    case 13: return S_D7;
    case 15: return S_DC;
    }
    return S_E3;
}

#pragma use_lmw_stmw on
/* fn_800C221C: dumps the script C functions and every loaded event as a
   C-minor listing to the console. */
static inline void DumpFuncs(void) {
    s16 count;
    EvFunc *funcs;
    s32 i;
    s32 j;

    fn_800142C0(&funcs, &count);
    for (i = 0; i < count; i++) {
        ConsolePrintf(S_47, funcs->name);
        for (j = 0; j < funcs->nargs; j++) {
            ConsolePrintf(S_52);
            if (j < funcs->nargs - 1) {
                ConsolePrintf(S_56);
            }
        }
        ConsolePrintf(S_58);
        funcs++;
    }
}

void fn_800C221C(void) {
    s32 j;
    s32 n;
    Ev *e;

    ConsolePrintf(S_29);
    DumpFuncs();

    n = 0;
    for (e = fn_80013B60(0); e != 0; e = fn_80013B60(e)) {
        ConsolePrintf(S_5B, n);
        if (e->script != 0) {
            ConsolePrintf(S_62, e->script->name);
        } else {
            ConsolePrintf(S_66);
        }
        if (e->x0 != 0) {
            ConsolePrintf(S_6E, e->x0);
        } else if (e->type != 0) {
            ConsolePrintf(EvTypeName(e->type));
        } else {
            ConsolePrintf(S_ED);
        }
        ConsolePrintf(S_F3);
        if (e->type != 0) {
            switch (e->type) {
            case 1:
            case 2:
            case 10:
            case 11:
            case 12:
                ConsolePrintf(S_F5, e->script->strings + e->x14);
                break;
            case 3:
            case 6:
                ConsolePrintf(S_FA, e->x14, e->x16, fn_80015574(e->x18));
                break;
            case 4:
                ConsolePrintf(S_103, e->x14, e->x16, e->x18, e->x1a, fn_80015574(e->x1c),
                              e->script->strings + e->x1e);
                break;
            case 5:
                ConsolePrintf(S_117, e->x14, e->x16, e->x18, e->script->strings + e->x1a);
                break;
            case 8:
            case 9: {
                const char *flag = S_12A;
                char *strings;
                if (e->x18 != 0) {
                    flag = S_125;
                }
                strings = e->script->strings;
                ConsolePrintf(S_130, strings + e->x14, strings + e->x16, flag, strings + e->x1a);
                break;
            }
            case 13: {
                char *strings = e->script->strings;
                ConsolePrintf(S_142, strings + e->x14, strings + e->x16, S_152[e->x18]);
                break;
            }
            case 14: {
                char *strings = e->script->strings;
                ConsolePrintf(S_157, strings + e->x14, strings + e->x16, e->x18);
                break;
            }
            }
        } else {
            for (j = 0; j < e->nargs; j++) {
                ConsolePrintf(S_52);
                if (j < e->nargs - 1) {
                    ConsolePrintf(S_56);
                }
            }
        }
        ConsolePrintf(S_58);
        n++;
    }
    ConsolePrintf(S_164);
}
#pragma use_lmw_stmw reset
