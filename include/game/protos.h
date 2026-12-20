#ifndef GAME_PROTOS_H
#define GAME_PROTOS_H

/* Shared prototypes of widely called game functions (round 40 pilot).
 *
 * Each prototype is the callee's DEFINITION (parameter types, order and count as defined in
 * the file named in the comment); parameter names come from the callers where the definition
 * only has argN. A unit that includes this header must not declare these functions itself.
 * Before switching a unit over, check that its object code stays byte-identical
 * (docs/PORT_HACKS.md "Shared prototype header"). */

/* Needs the basic types (s8 .. f64) already defined: include m2c_prelude.h or dolphin/types.h
 * first (they define s32 differently, so this header includes neither). */

#ifdef __cplusplus
extern "C" {
#endif

/* 2D drawing state (text_80007340.c, text_80007770.c, text_80009B28.c, text_8000A174.c) */
void fn_800076AC(u8 r, u8 g, u8 b, u8 a);                 /* set fill colour */
void fn_800077D8(f32 x, f32 y, f32 w, f32 h);             /* fill rectangle */
void fn_80007884(void);
void fn_80007898(u8 mode);
void fn_80009B80(s8 alpha);
void fn_80009C0C(f32 z);
void fn_80009D74(f32 x, f32 y, f32 z, f32 scale);         /* translate (+ uniform scale) */
void fn_8000A174(void *arg0, u32 arg1);
void fn_8000A248(void);                                    /* end of a draw block */
void fn_8000A258(void);                                    /* start of a draw block */

/* processes (text_8000BF00.c) */
void fn_8000C070(void *proc, u32 arg1);
void fn_8000C188(void *proc);

/* strings / text (text_8000E0E4.c, text_8000E7FC.c) */
u8 *fn_8000E0E4(u8 *id);                                   /* message text for an id */
s32 fn_800102BC(s32 arg0, f32 scale);

/* misc */
void *fn_8001CB64(void *arg0);                             /* text_8001C914.c */
void fn_8006EEFC(void *arg0, void *arg1);                  /* text_8006EEFC.c */
u32 fn_800C0658(void);                                     /* src/game/r800AE5A8/fn_800C0624.c */
void fn_800C428C(void *p);                                 /* text_800C4240.c: free */
void fn_800C4588(void *p);                                 /* text_800C44F4.c */

/* save-file CRC (text_800EC0A4.c) */
u32 fn_800EC0A4(u32 *table, u8 *data, s32 len);
void fn_800EC1F8(u32 *table);                              /* fills the 256-entry CRC-32 table */

#ifdef __cplusplus
}
#endif

#endif
