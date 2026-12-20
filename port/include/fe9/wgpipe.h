/* P4: the GX write-gather pipe (0xCC008000) for game code that writes it through a volatile
   object (`WGPIPE.f32 = x; WGPIPE.u8 = c;`). Each store goes to the GX layer
   (fe9_wgpipe_write, port/rvl-extra/gx_aurora.cpp) like the store-fault path of os_min.cpp,
   without the fault. Lanes: .u8 .u16 .u32 .s8 .s16 .s32 .f32 (and .b .h .w .f .s, and .u8v
   .f32v as some game unions name them). Usable inside `extern "C"` blocks (C files compiled as
   C++ through the host wrapper): the header switches back to C++ linkage. */
#ifndef FE9_WGPIPE_H
#define FE9_WGPIPE_H
#if TARGET_PC
/* the literal form `*(volatile f32 *)0xCC008000 = x;` (C and C++ TUs): tools/port/host_tu.py
   (prepass, wgpipe-call) rewrites it to these calls; before, every such store went through the
   store fault of os_min.cpp (a signal per vertex component: the text renderer alone spent half
   of the game thread there) */
#ifdef __cplusplus
extern "C" {
#endif
void fe9_wgpipe_write(unsigned size, unsigned long long v);
#ifdef __cplusplus
}
#endif
static inline void fe9_wgp_1(unsigned v) { fe9_wgpipe_write(1, (unsigned char)v); }
static inline void fe9_wgp_2(unsigned v) { fe9_wgpipe_write(2, (unsigned short)v); }
static inline void fe9_wgp_4(unsigned v) { fe9_wgpipe_write(4, v); }
static inline void fe9_wgp_f(float f) {
    union { float f; unsigned u; } x;
    x.f = f;
    fe9_wgpipe_write(4, x.u);
}
#endif
#if defined(__cplusplus) && TARGET_PC
extern "C++" {
extern "C" void fe9_wgpipe_write(unsigned size, unsigned long long v);
struct fe9_wgpipe_t {
    template <unsigned N, class V> struct Lane {
        void operator=(V v) const volatile {
            if constexpr (sizeof(V) == 4 && V(0.5) != V(0)) {
                union { float f; unsigned u; } x;
                x.f = (float)v;
                fe9_wgpipe_write(4, x.u);
            } else {
                fe9_wgpipe_write(N, (unsigned long long)(V)v);
            }
        }
    };
    Lane<1, unsigned char> u8, b, u8v;
    Lane<1, signed char> s8;
    Lane<2, unsigned short> u16, h;
    Lane<2, short> s16, s;
    Lane<4, unsigned int> u32, w;
    Lane<4, int> s32;
    Lane<4, float> f32, f, f32v;
};
static volatile fe9_wgpipe_t fe9_wgpipe;
}
#endif
#endif
