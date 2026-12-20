/* fe9/sha1.h: SHA-1 (FIPS 180-4) for the Linux port, which has no system crypto library to
   link (macOS uses CommonCrypto, Windows bcrypt). Only used to check main.dol and save data,
   not for security. Header-only, static functions. */
#ifndef FE9_SHA1_H
#define FE9_SHA1_H
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <string>

struct fe9_sha1 {
    uint32_t h[5];
    uint64_t len;
    uint8_t buf[64];
    unsigned n;
};

static inline uint32_t fe9_sha1_rol(uint32_t v, int s) { return (v << s) | (v >> (32 - s)); }

static inline void fe9_sha1_block(fe9_sha1* c, const uint8_t* p) {
    uint32_t w[80];
    for (int i = 0; i < 16; i++) w[i] = (uint32_t)p[4 * i] << 24 | (uint32_t)p[4 * i + 1] << 16 | (uint32_t)p[4 * i + 2] << 8 | p[4 * i + 3];
    for (int i = 16; i < 80; i++) w[i] = fe9_sha1_rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    uint32_t a = c->h[0], b = c->h[1], d0 = c->h[2], d = c->h[3], e = c->h[4];
    for (int i = 0; i < 80; i++) {
        uint32_t f, k;
        if (i < 20) { f = (b & d0) | (~b & d); k = 0x5A827999u; }
        else if (i < 40) { f = b ^ d0 ^ d; k = 0x6ED9EBA1u; }
        else if (i < 60) { f = (b & d0) | (b & d) | (d0 & d); k = 0x8F1BBCDCu; }
        else { f = b ^ d0 ^ d; k = 0xCA62C1D6u; }
        uint32_t t = fe9_sha1_rol(a, 5) + f + e + k + w[i];
        e = d; d = d0; d0 = fe9_sha1_rol(b, 30); b = a; a = t;
    }
    c->h[0] += a; c->h[1] += b; c->h[2] += d0; c->h[3] += d; c->h[4] += e;
}

static inline void fe9_sha1_init(fe9_sha1* c) {
    c->h[0] = 0x67452301u; c->h[1] = 0xEFCDAB89u; c->h[2] = 0x98BADCFEu; c->h[3] = 0x10325476u; c->h[4] = 0xC3D2E1F0u;
    c->len = 0;
    c->n = 0;
}

static inline void fe9_sha1_update(fe9_sha1* c, const void* data, size_t size) {
    const uint8_t* p = (const uint8_t*)data;
    c->len += size;
    while (size) {
        if (c->n == 0 && size >= 64) {
            fe9_sha1_block(c, p);
            p += 64;
            size -= 64;
            continue;
        }
        size_t k = 64 - c->n < size ? 64 - c->n : size;
        memcpy(c->buf + c->n, p, k);
        c->n += (unsigned)k;
        p += k;
        size -= k;
        if (c->n == 64) {
            fe9_sha1_block(c, c->buf);
            c->n = 0;
        }
    }
}

static inline void fe9_sha1_final(fe9_sha1* c, uint8_t out[20]) {
    uint64_t bits = c->len * 8;
    uint8_t pad = 0x80;
    fe9_sha1_update(c, &pad, 1);
    pad = 0;
    while (c->n != 56) fe9_sha1_update(c, &pad, 1);
    uint8_t l[8];
    for (int i = 0; i < 8; i++) l[i] = (uint8_t)(bits >> (56 - 8 * i));
    fe9_sha1_update(c, l, 8);
    for (int i = 0; i < 5; i++) {
        out[4 * i] = (uint8_t)(c->h[i] >> 24);
        out[4 * i + 1] = (uint8_t)(c->h[i] >> 16);
        out[4 * i + 2] = (uint8_t)(c->h[i] >> 8);
        out[4 * i + 3] = (uint8_t)c->h[i];
    }
}

/* hex digest of a file, "" when it cannot be read */
static inline std::string fe9_sha1_file_hex(const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) return "";
    fe9_sha1 c;
    fe9_sha1_init(&c);
    static thread_local uint8_t buf[1 << 16];
    size_t n;
    while ((n = fread(buf, 1, sizeof buf, f)) > 0) fe9_sha1_update(&c, buf, n);
    fclose(f);
    uint8_t d[20];
    fe9_sha1_final(&c, d);
    char hex[41];
    for (int i = 0; i < 20; i++) snprintf(hex + 2 * i, 3, "%02x", d[i]);
    return hex;
}
#endif
