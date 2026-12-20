/* fe9/abi.h: host-only value types for parameters that the game passes as small structs
 * (P2 step 3a, struct-byval). The PPC EABI passes every struct argument by reference, so on
 * the Wii a definition taking `const u8* col` and callers passing a `GXColor`/`Color` by
 * value are compatible; under AAPCS64 a 4-byte struct travels in a register and a 12-byte
 * float struct in s-registers. Host definitions take these value types where the callers
 * pass the struct by value, and use its address inside (same bytes as on the Wii).
 * Distinct names (fe9_ prefix) so they never clash with the game's own struct copies.
 */
#ifndef FE9_ABI_H
#define FE9_ABI_H
#if TARGET_PC
typedef struct fe9_rgba { unsigned char r, g, b, a; } fe9_rgba;   /* GXColor / Color / C4 */
typedef struct fe9_vec3 { float x, y, z; } fe9_vec3;              /* Vec */
/* address of a copy of a struct value, for a caller that passes by value where the definition
   takes a pointer (tools/port/byvalfix.py); lives until the end of the full expression */
#ifdef __cplusplus
template <class T> static inline const void* fe9_addr_(const T& v) { return &v; }
#define FE9_ADDR(x) fe9_addr_(x)
#else
#define FE9_ADDR(x) ((const void*)(__typeof__(x)[1]){x})
#endif
#endif
#endif /* FE9_ABI_H */
