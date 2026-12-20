/* fe9/convert.h: convert-on-load helpers for disc formats (host only).
 *
 * They are called from TARGET_PC blocks at the point where the game first touches a
 * freshly loaded file, and turn the parts that game code reads with native loads into
 * host byte order. Data that game code reads byte-wise (big-endian assembly such as
 * `p[0] << 24 | ...`) is left big-endian.
 */
#ifndef FE9_CONVERT_H
#define FE9_CONVERT_H
#if TARGET_PC
#include <stdint.h>

/* IS binary container (docs/formats/containers.md): swap the header words (0x00..0x17),
   the pointer table and both symbol tables to host order. The data region and the
   pointer fields inside it stay big-endian. Call once, before the relocation. */
static inline void fe9_isbin_meta_to_native(void* hdr) {
    uint8_t* h = (uint8_t*)hdr;
    uint32_t i, n, size, nkey, nsym, nc;
    for (i = 0; i < 6; i++) {
        uint8_t* w = h + 4 * i;
        uint32_t v = (uint32_t)w[0] << 24 | (uint32_t)w[1] << 16 | (uint32_t)w[2] << 8 | w[3];
        *(uint32_t*)w = v;
    }
    size = ((uint32_t*)h)[1];
    nkey = ((uint32_t*)h)[2];
    nsym = ((uint32_t*)h)[3];
    nc = ((uint32_t*)h)[4];
    n = nkey + 2 * (nsym + nc);
    for (i = 0; i < n; i++) {
        uint8_t* w = h + 0x20 + (size & ~3u) + 4 * i;
        uint32_t v = (uint32_t)w[0] << 24 | (uint32_t)w[1] << 16 | (uint32_t)w[2] << 8 | w[3];
        *(uint32_t*)w = v;
    }
}

#endif
#endif
