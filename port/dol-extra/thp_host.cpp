/* thp_host.cpp: host THP decoder behind the SDK entry points the game's movie player calls
 * (THPInit, THPVideoDecode, THPAudioDecode; docs/port/P3_STUBS.md).
 *
 * The SDK decoder (src/thp/THPDec.c) is paired-single asm working in the locked cache. This is
 * our own implementation with the same contract:
 *
 * Video: one THP video component = a baseline JPEG frame (SOI, DQT, DHT, SOF0 4:2:0, optional
 *   DRI, SOS) whose entropy-coded data has no 0xFF00 byte stuffing and no RSTn markers (the SDK
 *   reads it as raw 32-bit words; at a restart interval it only moves to the next byte and
 *   resets the DC predictors). Output: Y, U, V as GX I8 textures (8x4 tiles, 32 bytes each;
 *   Y w x h, U / V w/2 x h/2), which is what the SDK's IDCT stores (psq_st at tile rows
 *   0/8/16/24, next tile row wid*4 bytes on).
 * Audio: THPAudioRecordHeader (big-endian in the file) + GameCube DSP-ADPCM nibbles per
 *   channel; same arithmetic as src/thp/THPAudio.c. flag 1: two planar channels (right first,
 *   left after sampleSize samples, as the SDK), else interleaved R, L (the SDK's order).
 */
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

inline uint16_t be16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }
inline uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

const uint8_t kZigzag[64] = {0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,
                             12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6,  7,  14, 21, 28,
                             35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
                             58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63};

struct Huff {
    bool valid = false;
    int maxcode[18];   // per length 1..16, -1 = none
    int valptr[17];
    int mincode[17];
    uint8_t vals[256];
};

void buildHuff(Huff& h, const uint8_t* counts, const uint8_t* vals, int nvals) {
    memcpy(h.vals, vals, nvals > 256 ? 256 : nvals);
    int code = 0, k = 0;
    for (int l = 1; l <= 16; l++) {
        int n = counts[l - 1];
        if (n) {
            h.valptr[l] = k;
            h.mincode[l] = code;
            code += n;
            k += n;
            h.maxcode[l] = code - 1;
        } else {
            h.maxcode[l] = -1;
        }
        code <<= 1;
    }
    h.maxcode[17] = 0x7fffffff;
    h.valid = true;
}

struct Bits {
    const uint8_t* p;
    const uint8_t* end;
    uint32_t acc = 0;
    int n = 0;   // valid bits in acc (MSB first)
    int bit() {
        if (n == 0) {
            acc = p < end ? *p++ : 0;
            n = 8;
        }
        n--;
        return (acc >> n) & 1;
    }
    int get(int s) {
        int v = 0;
        while (s--) v = (v << 1) | bit();
        return v;
    }
    void align() { n = 0; }
};

int decodeHuff(Bits& b, const Huff& h) {
    int code = 0;
    for (int l = 1; l <= 16; l++) {
        code = (code << 1) | b.bit();
        if (h.maxcode[l] >= 0 && code <= h.maxcode[l]) return h.vals[h.valptr[l] + code - h.mincode[l]];
    }
    return 0;   // corrupt: treat as 0
}

inline int extend(int v, int s) { return s && v < (1 << (s - 1)) ? v - (1 << s) + 1 : v; }

/* separable float IDCT (precomputed cosines); out = clamp(round(x) + 128) */
float gCos[8][8];
bool gCosInit = false;
void initCos() {
    for (int x = 0; x < 8; x++)
        for (int u = 0; u < 8; u++)
            gCos[x][u] = (float)((u == 0 ? std::sqrt(0.5) : 1.0) * std::cos((2 * x + 1) * u * M_PI / 16.0) / 2.0);
    gCosInit = true;
}
void idct8x8(const float* in, uint8_t* out /* 64, row-major */) {
    float tmp[64];
    for (int y = 0; y < 8; y++)   // rows: along u (columns)
        for (int x = 0; x < 8; x++) {
            float s = 0;
            for (int u = 0; u < 8; u++) s += gCos[x][u] * in[y * 8 + u];
            tmp[y * 8 + x] = s;
        }
    for (int x = 0; x < 8; x++)
        for (int y = 0; y < 8; y++) {
            float s = 0;
            for (int v = 0; v < 8; v++) s += gCos[y][v] * tmp[v * 8 + x];
            int i = (int)std::lround(s) + 128;
            out[y * 8 + x] = (uint8_t)(i < 0 ? 0 : i > 255 ? 255 : i);
        }
}

/* store an 8x8 block at (bx, by) into a GX I8-tiled plane of width w (multiple of 8) */
void storeTiled(uint8_t* plane, unsigned w, unsigned h, unsigned bx, unsigned by, const uint8_t* blk) {
    for (unsigned y = 0; y < 8; y++) {
        unsigned py = by + y;
        if (py >= h) break;
        for (unsigned x = 0; x < 8; x++) {
            unsigned px = bx + x;
            if (px >= w) break;
            unsigned tile = (py >> 2) * (w >> 3) + (px >> 3);
            plane[tile * 32 + (py & 3) * 8 + (px & 7)] = blk[y * 8 + x];
        }
    }
}

}  // namespace

extern "C" {

/* the game's player declares the buffers as s32 (Wii addresses; m2c drafts): only the low 32
   bits of each argument register are defined, so every pointer argument is taken as a 32-bit
   window address */
extern uintptr_t fe9_win;
static inline void* win(uint32_t a) { return a ? (void*)(fe9_win + a) : nullptr; }

/* FE9_MOVIES=0: THPInit fails, the game skips its movies as before the decoder existed (the
   new-game prologue movie runs ~95 s; headless pad scripts timed without it) */
int THPInit(void) {
    const char* e = getenv("FE9_MOVIES");
    if (e && *e == '0') return 0;
    if (!gCosInit) initCos();
    return 1;
}

static int32_t videoDecode(void* file, void* tileY, void* tileU, void* tileV);
int32_t THPVideoDecode(uint32_t file, uint32_t tileY, uint32_t tileU, uint32_t tileV, uint32_t work) {
    (void)work;
    int32_t r = videoDecode(win(file), win(tileY), win(tileU), win(tileV));
    static int n;
    if (getenv("FE9_TRACE_THP") && n++ % 60 == 0) {
        const uint8_t* u = (const uint8_t*)win(tileU);
        const uint8_t* v = (const uint8_t*)win(tileV);
        const uint8_t* y = (const uint8_t*)win(tileY);
        fprintf(stderr, "fe9: THP frame %d rc %d file %#x Y %#x U %#x V %#x: y %u u %u v %u\n", n, r, file, tileY, tileU,
                tileV, y[1000], u[1000], v[1000]);
    }
    return r;
}
int32_t fe9_thp_video_decode(void* file, void* tileY, void* tileU, void* tileV) {
    return videoDecode(file, tileY, tileU, tileV);
}
static int32_t videoDecode(void* file, void* tileY, void* tileU, void* tileV) {
    if (!file) return 25;
    if (!tileY || !tileU || !tileV) return 27;
    if (!gCosInit) initCos();
    const uint8_t* p = (const uint8_t*)file;
    uint8_t q[4][64] = {};
    Huff huff[2][4];   // [dc/ac][id]
    unsigned W = 0, H = 0, restart = 0;
    struct Comp { int id, hs, vs, tq, td, ta; } comp[3] = {};
    int ncomp = 0;
    for (;;) {
        if (*p++ != 0xFF) return 3;
        while (*p == 0xFF) p++;
        uint8_t m = *p++;
        if (m == 0xD8) continue;   // SOI
        unsigned len = be16(p);
        const uint8_t* seg = p + 2;
        const uint8_t* segEnd = p + len;
        if (m == 0xDB) {   // DQT
            for (const uint8_t* s = seg; s < segEnd;) {
                int pq = *s >> 4, tq = *s & 3;
                s++;
                for (int k = 0; k < 64; k++) q[tq][kZigzag[k]] = pq ? (uint8_t)be16(s + 2 * k) : s[k];
                s += pq ? 128 : 64;
            }
        } else if (m == 0xC4) {   // DHT
            for (const uint8_t* s = seg; s < segEnd;) {
                int tc = *s >> 4, th = *s & 3;
                const uint8_t* counts = s + 1;
                int n = 0;
                for (int i = 0; i < 16; i++) n += counts[i];
                buildHuff(huff[tc ? 1 : 0][th], counts, s + 17, n);
                s += 17 + n;
            }
        } else if (m == 0xC0) {   // SOF0
            H = be16(seg + 1);
            W = be16(seg + 3);
            ncomp = seg[5] > 3 ? 3 : seg[5];
            for (int i = 0; i < ncomp; i++) {
                comp[i].id = seg[6 + 3 * i];
                comp[i].hs = seg[7 + 3 * i] >> 4;
                comp[i].vs = seg[7 + 3 * i] & 15;
                comp[i].tq = seg[8 + 3 * i] & 3;
            }
        } else if (m == 0xDD) {   // DRI
            restart = be16(seg);
        } else if (m == 0xDA) {   // SOS
            int ns = seg[0];
            for (int i = 0; i < ns; i++) {
                int cid = seg[1 + 2 * i];
                for (int c = 0; c < ncomp; c++)
                    if (comp[c].id == cid) {
                        comp[c].td = seg[2 + 2 * i] >> 4;
                        comp[c].ta = seg[2 + 2 * i] & 15;
                    }
            }
            p = segEnd;
            break;
        } else if ((m >= 0xE0 && m <= 0xEF) || m == 0xFE) {
            // APPn / COM: skipped
        } else {
            return 11;   // unsupported marker
        }
        p = segEnd;
    }
    if (!W || !H || ncomp != 3) return 3;
    unsigned mcuX = (W + 15) / 16, mcuY = (H + 15) / 16;
    unsigned cw = W / 2, ch = H / 2;
    Bits b{p, p + 0x400000};
    int pred[3] = {0, 0, 0};
    unsigned left = restart;
    float coef[64];
    uint8_t blk[64];
    for (unsigned my = 0; my < mcuY; my++)
        for (unsigned mx = 0; mx < mcuX; mx++) {
            if (restart) {
                if (left == 0) {
                    b.align();
                    pred[0] = pred[1] = pred[2] = 0;
                    left = restart;
                }
                left--;
            }
            for (int c = 0; c < 3; c++) {
                int nb = c == 0 ? 4 : 1;
                const Huff& dc = huff[0][comp[c].td];
                const Huff& ac = huff[1][comp[c].ta];
                const uint8_t* qt = q[comp[c].tq];
                for (int k = 0; k < nb; k++) {
                    int zz[64] = {};
                    int s = decodeHuff(b, dc);
                    pred[c] += extend(b.get(s), s);
                    zz[0] = pred[c];
                    for (int i = 1; i < 64;) {
                        int rs = decodeHuff(b, ac);
                        int r = rs >> 4, sz = rs & 15;
                        if (sz == 0) {
                            if (r != 15) break;
                            i += 16;
                            continue;
                        }
                        i += r;
                        if (i > 63) break;
                        zz[kZigzag[i]] = extend(b.get(sz), sz);
                        i++;
                    }
                    for (int i = 0; i < 64; i++) coef[i] = (float)(zz[i] * qt[i]);
                    idct8x8(coef, blk);
                    if (c == 0)
                        storeTiled((uint8_t*)tileY, W, H, mx * 16 + (k & 1) * 8, my * 16 + (k >> 1) * 8, blk);
                    else
                        storeTiled((uint8_t*)(c == 1 ? tileU : tileV), cw, ch, mx * 8, my * 8, blk);
                }
            }
        }
    return 0;
}

static uint32_t audioDecode(int16_t* audioBuffer, uint8_t* audioFrame, int32_t flag);
uint32_t THPAudioDecode(uint32_t audioBuffer, uint32_t audioFrame, int32_t flag) {
    return audioDecode((int16_t*)win(audioBuffer), (uint8_t*)win(audioFrame), flag);
}
uint32_t fe9_thp_audio_decode(int16_t* audioBuffer, uint8_t* audioFrame, int32_t flag) {
    return audioDecode(audioBuffer, audioFrame, flag);
}
static uint32_t audioDecode(int16_t* audioBuffer, uint8_t* audioFrame, int32_t flag) {
    if (!audioBuffer || !audioFrame) return 0;
    const uint8_t* h = audioFrame;
    uint32_t nextCh = be32(h), n = be32(h + 4);
    int16_t coef[2][8][2];
    for (int c = 0; c < 2; c++)
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 2; j++) coef[c][i][j] = (int16_t)be16(h + 8 + c * 32 + i * 4 + j * 2);
    int16_t hist[2][2] = {{(int16_t)be16(h + 72), (int16_t)be16(h + 74)}, {(int16_t)be16(h + 76), (int16_t)be16(h + 78)}};
    const uint8_t* data[2] = {h + 80, h + 80 + nextCh};
    int16_t *outL, *outR;
    int step;
    if (flag == 1) {
        outR = audioBuffer;
        outL = audioBuffer + n;
        step = 1;
    } else {
        outR = audioBuffer;
        outL = audioBuffer + 1;
        step = 2;
    }
    int chans = nextCh == 0 ? 1 : 2;
    for (int c = 0; c < chans; c++) {
        const uint8_t* e = data[c];
        uint32_t nib = 2;
        int pred = (*e & 0x70) >> 4, scale = *e & 15;
        e++;
        int32_t yn1 = hist[c][0], yn2 = hist[c][1];
        int16_t* o = c == 0 ? outL : outR;
        for (uint32_t i = 0; i < n; i++) {
            if (!(nib & 15)) {
                pred = (*e & 0x70) >> 4;
                scale = *e & 15;
                e++;
                nib += 2;
            }
            int32_t s;
            if (nib & 1) {
                s = (int32_t)((uint32_t)(*e & 15) << 28) >> 28;
                e++;
            } else {
                s = (int32_t)((uint32_t)(*e & 0xF0) << 24) >> 28;
            }
            nib++;
            int64_t yn = (int64_t)coef[c][pred][1] * yn2 + (int64_t)coef[c][pred][0] * yn1;
            yn += (int64_t)((s << scale) << 11);
            yn <<= 5;
            yn += 0x8000;
            if (yn > INT32_MAX) yn = INT32_MAX;
            if (yn < INT32_MIN) yn = INT32_MIN;
            int16_t v = (int16_t)(yn >> 16);
            *o = v;
            o += step;
            if (chans == 1) {
                *outR = v;
                outR += step;
            }
            yn2 = yn1;
            yn1 = v;
        }
    }
    return n;
}

}  // extern "C"

/* the game's player (fn_800A4CD8 open, fn_800A46F4 / fn_800A4878 frame reads) reads the THP
   header, component info and frame headers as native words: these turn the big-endian words
   of a freshly read block into host order (frame: next size, previous size, one size per
   component; the component payloads stay as they are) */
extern "C" void fe9_thp_words_to_host(void* p, uint32_t n) {
    uint8_t* b = (uint8_t*)p;
    for (uint32_t i = 0; i < n; i++, b += 4) {
        uint32_t v = be32(b);
        memcpy(b, &v, 4);
    }
}
extern "C" void fe9_thp_frame_to_host(uint32_t frame, uint32_t ncomp) {
    if (frame && ncomp <= 16) fe9_thp_words_to_host(win(frame), 2 + ncomp);
}
