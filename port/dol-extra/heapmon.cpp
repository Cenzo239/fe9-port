/* heapmon.cpp: host-side heap monitor for the game's MemAlloc heaps (fn_800C5A48 / fn_800C55B0,
   text_800C55B0.c), for the long-run OOM hunt (docs/port/P3_STUBS.md round 19).

   FE9_HEAPLOG=N (seconds, 0 = off): every allocation records its call site (host backtrace,
   allocator frames skipped) by block address; every N seconds the allocating thread prints a
   summary of every heap in the heap table lbl_80320B88 (free bytes, largest free block, used
   blocks / bytes) and the call sites that hold the most live bytes, with the change since the
   last summary ("fe9-heap:" lines on stderr). Only blocks still on a heap's used list count, so
   frees need no hook. Block header (32 bytes, HeapC55): +8 prev, +0xC next, +0x10 size,
   +0x14 owner; a heap object: +4 name, +0x14 used list, +0x18 free list, +0x1C extent. */
#include <dlfcn.h>
#include <execinfo.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <algorithm>
#include <vector>

#include "fe9/host.h"

namespace {
const int kDepth = 6;
const int kMaxSites = 16384;
struct Site {
    void* bt[kDepth];
    uint32_t hash;
    uint32_t prevCount, prevBytes;
};
Site g_sites[kMaxSites];
int g_nsites = 1;                 /* 0 = unknown */
uint32_t* g_blockSite;            /* (blk - MEM1_LO) >> 5 -> site */
int g_period = -1;
long g_next;
/* not time(): the game image defines a data object `time` (absolute symbol in the window) */
long nowSec() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec;
}
unsigned g_tick;
int g_dumps;

inline uint32_t rd32(uint32_t a) {
    uint32_t v;
    memcpy(&v, FE9_WII(a), 4);
    return v; /* the heap code runs on the host: host order */
}
inline bool inMem1(uint32_t a) { return a >= FE9_MEM1_LO && a < FE9_MEM1_HI; }

bool allocatorFrame(void* pc) {
    Dl_info di;
    if (!dladdr(pc, &di) || !di.dli_sname) return false;
    const char* s = di.dli_sname;
    return !strcmp(s, "fn_800C5A48") || !strcmp(s, "fn_800C55B0") || !strcmp(s, "fn_800C42D8") ||
           !strcmp(s, "MemAlloc") || !strncmp(s, "fe9_heap", 8) || strstr(s, "fe9_heap_tail_note") ||
           strstr(s, "heapmon");
}

int siteFor(void** fr, int n) {
    uint32_t h = 2166136261u;
    for (int i = 0; i < kDepth; i++) h = (h ^ (uint32_t)(uintptr_t)(i < n ? fr[i] : 0)) * 16777619u;
    static int idx[1 << 15];
    uint32_t slot = h & ((1 << 15) - 1);
    for (;;) {
        int s = idx[slot];
        if (!s) break;
        if (g_sites[s].hash == h) return s;
        slot = (slot + 1) & ((1 << 15) - 1);
    }
    if (g_nsites >= kMaxSites) return 0;
    int s = g_nsites++;
    Site& st = g_sites[s];
    for (int i = 0; i < kDepth; i++) st.bt[i] = i < n ? fr[i] : 0;
    st.hash = h;
    idx[slot] = s;
    return s;
}

void symName(void* pc, char* out, size_t n) {
    Dl_info di;
    if (pc && dladdr(pc, &di) && di.dli_sname)
        snprintf(out, n, "%s+%#lx", di.dli_sname, (unsigned long)((uintptr_t)pc - (uintptr_t)di.dli_saddr));
    else
        snprintf(out, n, "%p", pc);
}

/* file cache (lbl_802F04E0, 0x400 entries of 0x7C: +0 name, +0x29 group, +0x30 flags,
   +0x32 refs, +0x34 time, +0x38 data, +0x3C size): totals by group, every entry if `all` */
void dumpFileCache(bool all) {
    uint32_t cnt[256] = {0}, bytes[256] = {0}, idle[256] = {0};
    const uint8_t* base = (const uint8_t*)FE9_WII(0x802F04E0u);
    for (int i = 0; i < 0x400; i++) {
        const uint8_t* e = base + i * 0x7C;
        if (!e[0]) continue;
        uint8_t g = e[0x29];
        uint16_t fl, refs;
        uint32_t tm, data, size;
        memcpy(&fl, e + 0x30, 2);
        memcpy(&refs, e + 0x32, 2);
        memcpy(&tm, e + 0x34, 4);
        memcpy(&data, e + 0x38, 4);
        memcpy(&size, e + 0x3C, 4);
        cnt[g]++;
        bytes[g] += size;
        if (!refs) idle[g] += size;
        if (all) {
            char name[0x2A];
            memcpy(name, e, 0x29);
            name[0x29] = 0;
            uint32_t owner = inMem1(data) ? rd32(data - 0x20 + 0x14) : 0;
            fprintf(stderr, "fe9-heap:   fc %4d %-41s grp %3d fl %04x refs %u t %u data %#x size %#x heap %#x\n", i, name,
                    g, fl, refs, tm, data, size, owner);
        }
    }
    for (int g = 0; g < 256; g++)
        if (cnt[g])
            fprintf(stderr, "fe9-heap:  file cache group %d: %u entries %#x bytes (%#x with no refs)\n", g, cnt[g],
                    bytes[g], idle[g]);
}

void dump() {
    struct Acc { uint32_t count, bytes; };
    static Acc acc[kMaxSites];
    memset(acc, 0, sizeof(acc));
    g_dumps++;
    fprintf(stderr, "fe9-heap: summary %d (sites %d)\n", g_dumps, g_nsites);
    for (int i = 0; i < 16; i++) {
        uint32_t h = rd32(0x80320B88u + i * 4);
        if (!inMem1(h)) continue;
        uint32_t ext = rd32(h + 0x1C);
        uint32_t fn = 0, ft = 0, fl = 0, un = 0, ut = 0, unk = 0;
        struct Mine { uint32_t site, count, bytes; };
        std::vector<Mine> mine;
        for (uint32_t b = rd32(h + 0x18); inMem1(b) && fn < 200000; b = rd32(b + 0xC)) {
            uint32_t sz = rd32(b + 0x10);
            if ((int32_t)sz < 0) sz = -sz;
            fn++;
            ft += sz;
            if (sz > fl) fl = sz;
        }
        for (uint32_t b = rd32(h + 0x14); inMem1(b) && un < 200000; b = rd32(b + 0xC)) {
            uint32_t sz = rd32(b + 0x10);
            if ((int32_t)sz < 0) sz = -sz; /* fn_800C55B0 (from the top) stores -size */
            un++;
            ut += sz;
            uint32_t s = g_blockSite[(b - FE9_MEM1_LO) >> 5];
            if (!s) unk += sz;
            acc[s].count++;
            acc[s].bytes += sz;
            bool hit = false;
            for (auto& p : mine)
                if (p.site == s) { p.count++; p.bytes += sz; hit = true; break; }
            if (!hit) mine.push_back({s, 1, sz});
        }
        char name[16] = {0};
        memcpy(name, FE9_WII(h + 4), 15);
        for (char& c : name) if (c && (c < 32 || c > 126)) c = '?';
        fprintf(stderr, "fe9-heap:  [%d] %#x %-12s extent %#9x free %5u nodes %#9x (largest %#9x) used %6u blocks %#9x\n",
                i, h, name, ext, fn, ft, fl, un, ut);
        std::sort(mine.begin(), mine.end(), [](const Mine& a, const Mine& b) { return a.bytes > b.bytes; });
        for (size_t k = 0; k < mine.size() && k < 5; k++) {
            char a[96], b[96], c[96];
            symName(g_sites[mine[k].site].bt[0], a, sizeof a);
            symName(g_sites[mine[k].site].bt[1], b, sizeof b);
            symName(g_sites[mine[k].site].bt[2], c, sizeof c);
            fprintf(stderr, "fe9-heap:      %5u blocks %#9x: site %u %s < %s < %s\n", mine[k].count, mine[k].bytes,
                    mine[k].site, a, b, c);
        }
    }
    dumpFileCache(getenv("FE9_HEAPLOG_FILES") != NULL);
    std::vector<int> order;
    for (int s = 0; s < g_nsites; s++)
        if (acc[s].count || g_sites[s].prevCount) order.push_back(s);
    std::sort(order.begin(), order.end(), [](int a, int b) { return acc[a].bytes > acc[b].bytes; });
    int shown = 0;
    for (int s : order) {
        if (shown >= 20) break;
        shown++;
        char a[96], b[96], c[96], d[96];
        symName(g_sites[s].bt[0], a, sizeof a);
        symName(g_sites[s].bt[1], b, sizeof b);
        symName(g_sites[s].bt[2], c, sizeof c);
        symName(g_sites[s].bt[3], d, sizeof d);
        fprintf(stderr, "fe9-heap:   site %4d %6u blocks %#9x bytes (%+d, %+d) %s < %s < %s < %s\n", s, acc[s].count,
                acc[s].bytes, (int)(acc[s].count - g_sites[s].prevCount), (int)(acc[s].bytes - g_sites[s].prevBytes),
                a, b, c, d);
    }
    /* sites whose count grew the most since the last summary (leak candidates) */
    std::sort(order.begin(), order.end(), [](int a, int b) {
        return (int)(acc[a].count - g_sites[a].prevCount) > (int)(acc[b].count - g_sites[b].prevCount);
    });
    shown = 0;
    for (int s : order) {
        int dc = (int)(acc[s].count - g_sites[s].prevCount);
        if (shown >= 8 || dc <= 0) break;
        shown++;
        char a[96], b[96], c[96], d[96];
        symName(g_sites[s].bt[0], a, sizeof a);
        symName(g_sites[s].bt[1], b, sizeof b);
        symName(g_sites[s].bt[2], c, sizeof c);
        symName(g_sites[s].bt[3], d, sizeof d);
        fprintf(stderr, "fe9-heap:   grew site %4d %+d blocks -> %u (%#x bytes) %s < %s < %s < %s\n", s, dc,
                acc[s].count, acc[s].bytes, a, b, c, d);
    }
    for (int s = 0; s < g_nsites; s++) {
        g_sites[s].prevCount = acc[s].count;
        g_sites[s].prevBytes = acc[s].bytes;
    }
}
}  // namespace

extern "C" void fe9_heapmon_note(uint32_t heap, void* blk) {
    if (g_period < 0) {
        const char* e = getenv("FE9_HEAPLOG");
        g_period = e ? atoi(e) : 0;
        if (g_period > 0) {
            g_blockSite = (uint32_t*)calloc((FE9_MEM1_HI - FE9_MEM1_LO) >> 5, 4);
            g_next = nowSec() + g_period;
            fprintf(stderr, "fe9-heap: monitor on, summary every %d s\n", g_period);
        }
    }
    if (g_period <= 0) return;
    (void)heap;
    uint32_t b = (uint32_t)(uintptr_t)blk;
    if (inMem1(b)) {
        void* fr[16];
        int n = backtrace(fr, 16);
        int k = 1;
        while (k < n && allocatorFrame(fr[k])) k++;
        g_blockSite[(b - FE9_MEM1_LO) >> 5] = (uint32_t)siteFor(fr + k, n - k);
    }
    if ((++g_tick & 63) == 0) {
        long now = nowSec();
        if (now >= g_next) {
            g_next = now + g_period;
            dump();
        }
    }
}

/* out of memory (fn_800C5A48): the full picture, monitor on or not */
extern "C" void fe9_heapmon_oom(void) {
    static int once;
    if (once++) return;
    if (!g_blockSite) g_blockSite = (uint32_t*)calloc((FE9_MEM1_HI - FE9_MEM1_LO) >> 5, 4);
    dump();
    dumpFileCache(true);
}

/* fn_800C9BC4 (vector<s32> insert): report a vector growing past 1024 entries, once per
   capacity doubling, with its caller chain */
extern "C" void fe9_heapmon_vec(void* vec, uint32_t capacity) {
    static uint32_t worst = 512;
    if (capacity <= worst) return;
    worst = capacity;
    void* fr[8];
    int n = backtrace(fr, 8);
    char a[96], b[96], c[96], d[96];
    symName(n > 1 ? fr[1] : 0, a, sizeof a);
    symName(n > 2 ? fr[2] : 0, b, sizeof b);
    symName(n > 3 ? fr[3] : 0, c, sizeof c);
    symName(n > 4 ? fr[4] : 0, d, sizeof d);
    fprintf(stderr, "fe9-heap: vector %p grows to %u entries: %s < %s < %s < %s\n", vec, capacity, a, b, c, d);
}
