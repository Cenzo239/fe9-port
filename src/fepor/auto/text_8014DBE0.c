// Segment 0x8014dbe0-0x8014e350 of fepor unit text_8014CF10 (tools/carve.py).
/* Functions from 0x8014A370 to 0x8014E350, found by decomp-toolkit. */
#include "common.h"

extern s32 lbl_80367B00;
extern s32 lbl_80367B04;
extern u8 lbl_80367B0E;
extern u8 lbl_80367B44;

typedef struct { u8 a; u8 b; } Entry;
typedef struct { u8 pad[0x544]; s8 count; Entry entries[256]; } Obj;
extern u8 lbl_80367B08;
extern u8 lbl_80367B09;
extern u8 lbl_80367B0A;
extern u8 lbl_80367B0B;
extern u16 lbl_80292F60[];
extern f32 lbl_8036A7D0;
extern f32 lbl_8036A7D4;
extern f32 lbl_8036A7D8;
extern f32 lbl_8036A7DC;
extern f32 lbl_8036A7E0;
extern f64 lbl_8036A7E8;
extern u8 lbl_80367B0C;
extern u8 lbl_80367B0D;

void fn_800C426C(s32);
s32 fn_800C42AC(s32);
void *fn_8003FCCC(void *);
void fn_80024398(void *, s32, s32);

extern s32 lbl_80367B00;
extern u8 lbl_80367B0D;

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma cplusplus on

#pragma cplusplus off

extern u16 *g_AccessoryArray;

void fn_8017A430(void *, s32, void *);
void fn_8017A5EC(void *, u8);
void fn_8017A574(void *, s32);
void fn_8017A5C4(void *, u16);
void fn_8017A4CC(void *, s32, s32);
void fn_80105A30(void *, void *);
void fn_80014F94(void *, void *);
void fn_80199B88(void *, void *);
void fn_800BDAF8(void *, void *);
void fn_8017A480(void *, s32, void *);
void fn_8017A3E0(void *, s32, u8);
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
extern u16 lbl_80367B68;

void strcpy(s32, u32);

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern u16 lbl_80367B14;
extern u16 lbl_80367B14;
#include "common.h"
extern f32 lbl_8036A7F0;
extern u8 lbl_802CA518[];
extern s32 lbl_80367B00;
extern s32 lbl_80367B04;
extern u8 lbl_80367B0D;

void fn_801475FC(s32, s32); /* extern */
#include "global.h"

extern void* fn_80019F04(int);
#include "common.h"
extern u16 lbl_802CA264[50];
extern u16 lbl_802B14E4[];
#include "common.h"
#include "ef.h"
#include "global.h"

extern u8 lbl_80330708[];
extern u8 lbl_80277060[];
extern u8 lbl_8032BB58[];
#include "global.h"
extern u8 lbl_80330708[];

void fn_8014CF10(Obj *arg0, s8 arg1, s8 arg2);
#pragma opt_strength_reduction off
s8 fn_8014CF48(Obj *arg0, s32 arg1);
#pragma opt_strength_reduction reset

void fn_8014D204(Obj *arg0, s8 arg1, s8 arg2);


void fn_8014D244(u8 *arg0, u8 arg1, u8 arg2);


void fn_8014D254(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4);


void fn_8014D268(void *arg0, s32 arg1);


void fn_8014D2B0(void *arg0, u8 arg1);


/* Gold at battle+0x18 plus sell value (half) of items on unit lists 0 and 5. */
s32 fn_8014D2CC(void *battle);


void fn_8014D3B4(void *arg0);


void fn_8014D41C(void);


void fn_8014D55C(void *arg0);


void fn_8014D678(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8014D698(void *arg0, u8 arg1, u8 arg2, s32 arg3, u8 arg4);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma scheduling off
s32 fn_8014D8BC(void *arg0);
#pragma scheduling on
s32 fn_8014D8DC(void *arg0);


void fn_8014D8FC(void *arg0);
#pragma global_optimizer off
void fn_8014D920(void);
#pragma global_optimizer on
s32 fn_8014DA68(void);


void fn_8014DBE0(u8 *base, s32 idx, u8 *out0, u16 *out1, s32 *out2) {
    idx *= 8;
    *out0 = base[idx];
    base += idx;
    *out1 = *(u16 *)(base + 2);
    *out2 = *(s32 *)(base + 4);
}

void fn_8014DA88(void *arg0, s8 arg1);


s32 fn_8014DC04(void *arg0) {
 s32 i;
 for(i=0;i<40;i++) { if (*(u16*)((u8*)arg0+i*8+2)==0) return i; }
 return -1;
}

void fn_8014DD10(void *arg0) {
void ConsolePrintf(const char *, ...);
u8 *entry;
s32 i;
u8 *strings;
if(fn_8014DC04(arg0)!=0) {
entry=arg0;
strings=lbl_80277060;
for(i=0;i<40;i++,entry+=8) {
u16 value=*(u16*)(entry+2);
if(value==0) break;
ConsolePrintf((const char*)(strings+0x1b8),i,entry[0],value);
}
}
}

void fn_8014DE70(s32 arg0) {
    extern u8 lbl_802937EC[];
    extern s8 lbl_80367700;
    extern s8 lbl_80367701;
    lbl_80367701 = 0;
    lbl_80367700 = 0;
    fn_8000CAA0(lbl_802937EC, arg0);
}

#pragma global_optimizer off
void fn_8014DEA8(void) {
    void fn_800C426C(s32);
    void fn_8005B918(char *);
    u8 fn_8005B888(s32);
    s32 fn_8005B8AC(s32);
    s32 fn_8005B8CC(void);
    void fn_8005B8E8(void);
    void sprintf(char *, char *, ...);
    void fn_8005C7C8(char *);
    void ConsolePrintf(char *, ...);
    extern s32 lbl_80367B74;
    extern s32 lbl_80367B70;
    extern s32 lbl_80367B78;
    extern u8 lbl_80277238[];
    char buffer[0x20];
    s32 i;

    fn_800C426C(lbl_80367B74);
    fn_800C426C(lbl_80367B70);
    lbl_80367B78 = 0;
    lbl_80367B70 = 0;
    fn_8005B918((char *)lbl_80277238 + 0x28);
    for (i = 0; i < fn_8005B8CC(); i++) {
        if (fn_8005B888(i) == 0) {
            sprintf(buffer, (char *)lbl_80277238 + 0x2D, fn_8005B8AC(i));
            fn_8005C7C8(buffer);
            ConsolePrintf((char *)lbl_80277238 + 0x35, buffer);
        }
    }
    fn_8005B8E8();
}
#pragma global_optimizer reset
void fn_8014DF68(void *arg0)
{
    extern u8 lbl_8036723A;
    extern u8 lbl_80277238[];
    extern s32 lbl_80367110;
    extern s32 lbl_80367B84;
    extern void **lbl_80367B70;

    extern void fn_8000C070(void *, s32);
    extern void fn_800BDBC8(void *, void *);
    extern void fn_8011D908(void *, void *);

    if (lbl_8036723A == 9) {
        fn_8000C070(arg0, 0x63);
    } else {
        fn_800BDBC8(
            (u8 *)lbl_80330708 + 0xB4,
            lbl_80277238 + 0x79
        );

        lbl_80367110 &= ~1;

        fn_8011D908(
            lbl_80367B70[lbl_80367B84],
            arg0
        );
    }
}

void fn_8014DFE8(s32 arg0) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    extern M2C_UNK lbl_80367B94;
    fn_80024398(&lbl_80367B94, arg0, 0);
}

#pragma global_optimizer off
void fn_8014E014(void) {
    void fn_8005B918(void *);
    u8 fn_8005B888(s32);
    void *fn_8005B8AC(s32);
    s32 fn_8005B8CC(void);
    void fn_8005B8E8(void);
    void sprintf(void *, void *, ...);
    void *fn_8003FCCC(void *);
    void fn_8005C4C4(void *, s32);
    void ConsolePrintf(void *, void *, ...);
    void *fn_8000D1B4(s32);
    u8 fn_80019CC0(char *);
    s32 fn_800C42AC(s32);
    char *fn_8000E0E4(void *);
    s32 strlen(char *);
    extern u8 lbl_80277238[];
    extern s32 lbl_80367B78;
    extern u32 *lbl_80367B70;
    extern u8 *lbl_80367B74;
    extern s32 lbl_80367B7C;
    extern s32 lbl_80367B80;
    char path[0x18];
    s32 i;
    s32 entryIdx;
    char *text;
    char *scan;
    u8 isRuby;
    u8 ch;
    u32 *ptrs;
    u32 off;
    u32 msg;

    /* Scan disc files, then build the message-debug list and classify $R / $UB$H markup. */
    fn_8005B918(lbl_80277238 + 0x28);
    i = 0;
    goto load_check;
    do {
        if (fn_8005B888(i) == 0) {
            sprintf(&path, lbl_80277238 + 0x2D, fn_8005B8AC(i));
            fn_8003FCCC(&path);
            fn_8005C4C4(&path, 4);
            ConsolePrintf(lbl_80277238 + 0x59, &path);
        }
        i += 1;
    load_check:
        ;
    } while (i < fn_8005B8CC());
    fn_8005B8E8();
    lbl_80367B78 = 0;
    i = 0;
    do {
        if (fn_80019CC0((char *)fn_8000D1B4(i)) == 5) {
            lbl_80367B78 += 1;
        }
        i += 1;
    } while (i < 0x2800);
    lbl_80367B70 = (u32 *)fn_800C42AC(lbl_80367B78 << 2);
    lbl_80367B74 = (u8 *)fn_800C42AC(lbl_80367B78);
    lbl_80367B78 = 0;
    entryIdx = 0;
    do {
        if (fn_80019CC0((char *)fn_8000D1B4(entryIdx)) == 5) {
            msg = (u32)fn_8000D1B4(entryIdx);
            ptrs = lbl_80367B70;
            off = lbl_80367B78 << 2;
            *(u32 *)((u8 *)ptrs + off) = msg;
            msg = *(u32 *)((u8 *)lbl_80367B70 + (lbl_80367B78 << 2));
            if (msg == 0) {
                isRuby = 0;
            } else {
                text = fn_8000E0E4((void *)msg);
                if ((s32)text[0] != 0x24) {
                    isRuby = 0;
                } else if ((s32)text[1] != 0x52) {
                    isRuby = 0;
                } else {
                    isRuby = 1;
                }
            }
            if (isRuby == 0) {
                lbl_80367B74[lbl_80367B78] = 0;
            } else {
                lbl_80367B74[lbl_80367B78] = 1;
                msg = *(u32 *)((u8 *)lbl_80367B70 + (lbl_80367B78 << 2));
                if (msg == 0) {
                    isRuby = 0;
                } else {
                    text = fn_8000E0E4((void *)msg);
                    scan = (char *)strlen(text);
                    scan = (char *)((s32)scan - 5);
                    scan = (char *)((s32)text + (s32)scan);
                    if ((s32)scan[0] == 0x24 && (s32)scan[1] == 0x55 && (s32)scan[2] == 0x42 && (s32)scan[3] == 0x24 && (s32)scan[4] == 0x48) {
                        isRuby = 1;
                    } else {
                        isRuby = 0;
                    }
                }
                if (isRuby != 0) {
                    lbl_80367B74[lbl_80367B78] = 2;
                } else {
                    msg = *(u32 *)((u8 *)lbl_80367B70 + (lbl_80367B78 << 2));
                    if (msg == 0) {
                        isRuby = 0;
                    } else {
                        scan = fn_8000E0E4((void *)msg);
                        goto ub_scan;
                        do {
                            if ((s8)ch == 0x24 && (s32)scan[1] == 0x55 && (s32)scan[2] == 0x42 && (s32)scan[3] == 0x24 && (s32)scan[4] == 0x48) {
                                isRuby = 1;
                                goto ub_done;
                            }
                            scan += 1;
                        ub_scan:
                            ch = *scan;
                        } while ((s8)ch != 0);
                        isRuby = 0;
                    ub_done:
                        ;
                    }
                    if (isRuby != 0) {
                        lbl_80367B74[lbl_80367B78] = 4;
                    }
                }
            }
            lbl_80367B78 += 1;
        }
        entryIdx += 1;
    } while (entryIdx < 0x2800);
    lbl_80367B7C = 0;
    lbl_80367B80 = (lbl_80367B78 + 0x17) / 24;
}
#pragma global_optimizer reset
