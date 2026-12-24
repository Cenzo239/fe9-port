/* Unit status turns (unit+0x1A4, console byte order): bits 15..13 poison, 12..10 stun, 9..7 sleep,
   6..4 silence, 2..0 berserk. All fields but sleep lie inside one byte and are read and written
   bytewise; sleep crosses the byte border, so its 16-bit accesses must be big-endian too (as host
   words, putting a unit to sleep poisoned it and made it berserk instead). */
#ifndef FE9_STATUS_H
#define FE9_STATUS_H
#if TARGET_PC
#define FE9_ST_LD(p) fe9_ld16(p)
#define FE9_ST_ST(p, v) fe9_st16((p), (u16)(v))
#define FE9_SLEEP(h) ((fe9_ld16(h) >> 7) & 7)
#define FE9_SLEEP_SET(h, v) fe9_st16((h), (u16)((fe9_ld16(h) & ~0x380) | (((v) & 7) << 7)))
#else
#define FE9_ST_LD(p) (*(u16 *)(p))
#define FE9_ST_ST(p, v) (*(u16 *)(p) = (v))
#define FE9_SLEEP(h) ((h)->mid)
#define FE9_SLEEP_SET(h, v) ((h)->mid = (v))
#endif
#endif
