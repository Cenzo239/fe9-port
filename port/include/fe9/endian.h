/* fe9/endian.h: big-endian file fields and 32-bit pointer fields for the native port.
 *
 * Two problems, one header:
 *
 *  1. Disc data is big-endian. Game code that reads it with plain loads (`*(u32*)p`,
 *     struct members over file data) needs a byte swap on the host.
 *  2. The game keeps pointers in 32-bit slots: relocated pointer fields inside loaded
 *     files, `u32`/`s32` struct fields and arguments, Wii-layout runtime structs that
 *     other code addresses by raw offset. A 64-bit pointer does not fit.
 *
 * Strategy chosen for M1 ("compressed pointers", see docs/port/M1_NOTES.md):
 *  - All game memory (heaps, loaded files) lives in one 4 GB-aligned window of the
 *    host address space starting at fe9_win (see port/rvl-extra/os_min.cpp).
 *  - A 32-bit pointer value is the offset inside that window. Because the window is
 *    4 GB-aligned, the game's own `(u32)ptr` truncation already yields that offset, so
 *    the IS-container relocation (`field += (u32)base`) keeps working unchanged.
 *  - Going back (u32 -> pointer) needs fe9_p32() on the host. 0 stays NULL (the first
 *    page of the window is never handed out).
 *
 * On MWCC (TARGET_PC undefined) every macro here reduces to the plain type or a plain
 * cast, so a header that uses them compiles to the same code as before.
 */
#ifndef FE9_ENDIAN_H
#define FE9_ENDIAN_H

#if TARGET_PC
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
extern uintptr_t fe9_win;              /* base of the 4 GB game window */
#if (defined(__linux__) || defined(_WIN32)) && defined(__x86_64__) && !defined(FE9_LOWWIN)
#define FE9_LOWWIN 1   /* window at address 0, executable below 4 GB (fe9/host.h) */
#endif
#ifdef FE9_LOWWIN
extern uintptr_t fe9_text_lo, fe9_text_hi; /* ELF .text bounds: function pointers map via fe9_fn2wii */
#endif
extern uint32_t fe9_img_lo32, fe9_img_len; /* host image alias in the window (os_min.cpp aliasImage) */
extern uintptr_t fe9_img_hi;           /* upper half of the host image's real addresses */
void fe9_p32_fail(const void* p);      /* aborts: pointer outside the window */
uint32_t fe9_fn2wii(const void* fn);   /* P3 handle table: host function -> Wii address */
void* fe9_wii2fn(uint32_t wii);        /* Wii text address -> host function */
uint32_t fe9_c32_slow(const void* p);  /* host global (data alias) or host function -> 32-bit; else abort */
void* fe9_pool(const void* base, unsigned off);   /* pooled base+off across window objects (os_min.cpp) */
void fe9_tpl_to_host(void* file);      /* formats.cpp: TPL header words -> host order (once) */
void fe9_font_to_host(void* file);
void fe9_pack_to_host(void* pack);     /* formats.cpp: .cmp "pack" archive header + entries */
void fe9_isbin_to_host(void* file);    /* formats.cpp: record fields of an IS container, by label
                                          (layout table), right after fn_8003F87C turned its
                                          header / relocations into host order */
int fe9_isbin_word_is_ptr(const void* p); /* formats.cpp: a relocated pointer word of a loaded
                                          IS container (host order; the rest is big-endian) */
void fe9_g_to_host(void* g);           /* formats.cpp: .g node hierarchy (fn_80065F48) */
void fe9_ga_to_host(void* anim);       /* formats.cpp: .ga animation, converted and relocated
                                          (replaces fn_80063A14 on the host) */
#ifdef __cplusplus
}
#endif

/* graphics.aspect = 16:9 (gx_aurora.cpp "16:9", docs/port/WIDESCREEN.md) */
#ifdef __cplusplus
extern "C" {
#endif
int fe9_wide(void);
float fe9_wide_aspect(float a);
void fe9_wide_vp(float* vp);
void fe9_wide_squeeze(int on);
void fe9_wide_next_full(void);
void fe9_wide_node_new(unsigned char* node);
void fe9_wide_node_draw(const unsigned char* node);
int fe9_wide_anchor(int side);
void fe9_wide_proc(const unsigned char* proc);
int fe9_wide_menu_shift(const void* menu);   /* E_Menu: the x distance it is drawn away from its position */
void fe9_wide_hook(int kind, const void* obj, int x);   /* gx_aurora.cpp enum WideHook */
#ifdef __cplusplus
}
#endif
/* u32 window offset -> pointer
   (P3: the value is the Wii address; Wii text addresses are code handles and map to the
   host function, docs/port/P3_BOOT.md 2) */
static inline void* fe9_p32(uint32_t v) {
    if (v - 0x80003100u < 0x00264980u) return fe9_wii2fn(v); /* GFEE01 .init+.text 0x80003100..0x80267A80 */
    /* the host image's alias (32-bit values of host functions / globals): the real address.
       Code run through the alias calls the OS layer and pthread mutexes at alias addresses: the
       kernel keys mutex waits by address, so a wait through one mapping and an unlock through
       the other never met (the intermittent stalls). */
    if (v - fe9_img_lo32 < fe9_img_len) return (void*)(fe9_img_hi | v);
    return v ? (void*)(fe9_win + v) : (void*)0;
}
/* integer that the code hands to a pointer parameter (tools/port/argptr.py --values): a Wii
   address (or the low half of a window pointer) -> the window pointer; small values (NULL,
   sentinels like 3 for "process layer 3") stay raw */
static inline void* fe9_i2p(uint32_t v) {
    return v < 0x10000u ? (void*)(uintptr_t)v : fe9_p32(v);
}
/* pointer -> u32 window offset (checked; host globals -> their alias in the window, host
   functions -> their Wii address: fe9_c32_slow, docs/port/P3_BOOT.md 2) */
static inline uint32_t fe9_c32(const void* p) {
    uintptr_t a = (uintptr_t)p;
    if (a + 0x10000u < 0x20000u) return (uint32_t)a;   /* NULL and small integers (also -1 and
                                                         other small negative sentinels) kept in
                                                         pointer slots */
#ifdef FE9_LOWWIN
    if (a >= fe9_text_lo && a < fe9_text_hi) return fe9_c32_slow(p);
#endif
    if (a - fe9_win >= 0x100000000ull) return fe9_c32_slow(p);
    return (uint32_t)(a - fe9_win);
}
/* Wii absolute address in game code (`*(u32*)0x800000F8`, OS globals / low memory) -> its
   window address (P3 identity model, docs/port/P3_BOOT.md 1) */
#define FE9_ABS(a) (fe9_win + (uint32_t)(a))
#define FE9_POOL(base, off) ((u8*)fe9_pool((base), (off)))
/* pointer -> integer of pointer width, for alignment arithmetic like `(u32)p & ~3` */
#define FE9_PTRINT(p) ((uintptr_t)(p))

/* big-endian loads/stores from byte pointers */
static inline uint16_t fe9_ld16(const void* p) { const uint8_t* b = (const uint8_t*)p; return (uint16_t)(b[0] << 8 | b[1]); }
static inline uint32_t fe9_ld32(const void* p) {
    const uint8_t* b = (const uint8_t*)p;
    return (uint32_t)b[0] << 24 | (uint32_t)b[1] << 16 | (uint32_t)b[2] << 8 | b[3];
}
/* word of a table that is either game file data (big-endian) or its DOL default table
   (wii_data.txt: native words, e.g. the forge list lbl_803715F0): the word's own window
   offset (= Wii address) tells them apart */
static inline uint32_t fe9_ld32_fd(const void* p) {
    uint32_t a = (uint32_t)(uintptr_t)p;
    return a < 0x8036C540u ? /* end of GFEE01 DOL data+bss */ *(const uint32_t*)p : fe9_ld32(p);
}
static inline void fe9_st32(void* p, uint32_t v) {
    uint8_t* b = (uint8_t*)p; b[0] = (uint8_t)(v >> 24); b[1] = (uint8_t)(v >> 16); b[2] = (uint8_t)(v >> 8); b[3] = (uint8_t)v;
}
static inline void fe9_st16(void* p, uint16_t v) { uint8_t* b = (uint8_t*)p; b[0] = (uint8_t)(v >> 8); b[1] = (uint8_t)v; }

#ifdef __cplusplus
#include <type_traits>
/* FE9_VARARG_SCAN (tools/port/varscan.py only, never in the build): the wrapper types get a
   user-provided destructor, so clang rejects every place that passes one through `...`
   (printf-style game functions read a pointer / int there, not the 4-byte wrapper object). */
#ifdef FE9_VARARG_SCAN
#define FE9_SCAN_DTOR(n) ~n() {}
#else
#define FE9_SCAN_DTOR(n)
#endif
/* Big-endian integer as a struct member over file data. */
struct alignas(4) be32 {
    FE9_SCAN_DTOR(be32)
    uint8_t b[4];
    operator uint32_t() const { return fe9_ld32(b); }
    be32& operator=(uint32_t v) { fe9_st32(b, v); return *this; }
    be32& operator+=(uint32_t v) { fe9_st32(b, fe9_ld32(b) + v); return *this; }
    be32& operator|=(uint32_t v) { fe9_st32(b, fe9_ld32(b) | v); return *this; }
};
struct alignas(2) be16 {
    FE9_SCAN_DTOR(be16)
    uint8_t b[2];
    operator uint16_t() const { return fe9_ld16(b); }
    be16& operator=(uint16_t v) { fe9_st16(b, v); return *this; }
};

/* Big-endian float field (file data) */
struct alignas(4) bef32 {
    FE9_SCAN_DTOR(bef32)
    uint8_t b[4];
    operator float() const { uint32_t u = fe9_ld32(b); float f; __builtin_memcpy(&f, &u, 4); return f; }
    bef32& operator=(float f) { uint32_t u; __builtin_memcpy(&u, &f, 4); fe9_st32(b, u); return *this; }
};
/* Big-endian 64-bit field (file data: save headers) */
struct alignas(8) be64 {
    FE9_SCAN_DTOR(be64)
    uint8_t b[8];
    operator uint64_t() const { return (uint64_t)fe9_ld32(b) << 32 | fe9_ld32(b + 4); }
    be64& operator=(uint64_t v) { fe9_st32(b, (uint32_t)(v >> 32)); fe9_st32(b + 4, (uint32_t)v); return *this; }
};
/* Signed big-endian 16-bit field (file data) */
struct alignas(2) bes16 {
    FE9_SCAN_DTOR(bes16)
    uint8_t b[2];
    operator int16_t() const { return (int16_t)fe9_ld16(b); }
    bes16& operator=(int16_t v) { fe9_st16(b, (uint16_t)v); return *this; }
};
/* Signed big-endian 32-bit field (data: AI script commands, opcode tables) */
struct alignas(4) bes32 {
    FE9_SCAN_DTOR(bes32)
    uint8_t b[4];
    operator int32_t() const { return (int32_t)fe9_ld32(b); }
    bes32& operator=(int32_t v) { fe9_st32(b, (uint32_t)v); return *this; }
};
/* Native-endian 32-bit pointer slot (runtime structs that keep the Wii layout). */
template <class T> struct ptr32 {
    uint32_t v;
    FE9_SCAN_DTOR(ptr32)
    ptr32() = default;
    ptr32(T* p) : v(fe9_c32((const void*)p)) {}
    template <class U> ptr32(const ptr32<U>& o) : v(o.v) {}   /* ptr32<T> -> ptr32<const void> */
    /* one conversion function (const volatile: also `volatile ptr32<T>` slots); two would make
       calls through function-pointer slots `p->fn(x)` ambiguous */
    operator T*() const volatile { return (T*)fe9_p32(v); }
    T* operator->() const { return (T*)fe9_p32(v); }
    T* operator->() const volatile { return (T*)fe9_p32(v); }
    ptr32& operator=(T* p) { v = fe9_c32((const void*)p); return *this; }
    void operator=(T* p) volatile { v = fe9_c32((const void*)p); }
    /* C conversions game code relies on: `slot = NULL` with NULL = ((void*)0) for function-
       pointer slots, `slot = voidptr` for data slots */
    template <class V, class = typename std::enable_if<std::is_void<V>::value && !std::is_void<T>::value>::type>
    ptr32& operator=(V* p) { v = fe9_c32((const void*)p); return *this; }
    template <class V, class = typename std::enable_if<std::is_void<V>::value && !std::is_void<T>::value>::type>
    ptr32(V* p) : v(fe9_c32((const void*)p)) {}
    /* C: an integer (a 32-bit game address kept in a u32) stored into a pointer slot */
    template <class I, class = typename std::enable_if<std::is_integral<I>::value>::type, class = void>
    ptr32& operator=(I x) { v = (uint32_t)x; return *this; }
    template <class I, class = typename std::enable_if<std::is_integral<I>::value>::type, class = void>
    bool operator==(I x) const { return v == (uint32_t)x; }
    template <class I, class = typename std::enable_if<std::is_integral<I>::value>::type, class = void>
    bool operator!=(I x) const { return v != (uint32_t)x; }
    template <class U> ptr32& operator=(const ptr32<U>& o) { v = o.v; return *this; }  /* slot to slot */
    /* ptr32<ptr32<U>> (a `U **` member in the GameCube layout): stores of a `U **` value */
    template <class U, class = typename std::enable_if<std::is_same<T, ptr32<U>>::value>::type>
    ptr32& operator=(U** p) { v = fe9_c32((const void*)p); return *this; }
    /* pointer arithmetic on the slot (script cursors: `p->cur++`, `p->cur += 2`) */
    T* operator++(int) { T* o = *this; *this = o + 1; return o; }
    ptr32& operator++() { *this = (T*)*this + 1; return *this; }
    T* operator--(int) { T* o = *this; *this = o - 1; return o; }
    ptr32& operator--() { *this = (T*)*this - 1; return *this; }
    ptr32& operator+=(long n) { *this = (T*)*this + n; return *this; }
    ptr32& operator-=(long n) { *this = (T*)*this - n; return *this; }
    /* C-style casts in game code: (OtherT*)slot, (u32)slot (= the window offset) */
    template <class U> explicit operator U*() const { return (U*)fe9_p32(v); }
    explicit operator uint32_t() const { return v; }
    explicit operator int32_t() const { return (int32_t)v; }
    explicit operator long() const { return (long)v; }
    explicit operator unsigned long() const { return v; }
#ifdef _WIN32   /* LLP64: uintptr_t / intptr_t are long long */
    explicit operator long long() const { return (long long)v; }
    explicit operator unsigned long long() const { return v; }
#endif
    explicit operator bool() const { return v != 0; }
};
/* A `T **` local / parameter over GameCube data (host_tu dptr fallback): indexing and
   dereferencing read 32-bit slots, while it still converts to and from `T **` for calls
   (the plain `ptr32<T> *` form did not compile there). */
template <class T> struct pp32 {
    ptr32<T>* p;
    pp32() = default;
    pp32(decltype(nullptr)) : p(nullptr) {}
    pp32(T** q) : p((ptr32<T>*)(void*)q) {}
    pp32(ptr32<T>* q) : p(q) {}
    template <class I, class = typename std::enable_if<std::is_integral<I>::value>::type>
    pp32(I x) : p((ptr32<T>*)fe9_p32((uint32_t)x)) {}   /* `pp = 0` / a 32-bit address */
    operator T**() const { return (T**)(void*)p; }
    template <class U> explicit operator U*() const { return (U*)(void*)p; }
    explicit operator uint32_t() const { return fe9_c32((const void*)p); }
    ptr32<T>& operator*() const { return *p; }
#ifdef _WIN32   /* LLP64: any integer index (int, long, intptr_t = long long) without ambiguity */
    template <class I, class = typename std::enable_if<std::is_integral<I>::value>::type>
    ptr32<T>& operator[](I i) const { return p[i]; }
#else
    ptr32<T>& operator[](long i) const { return p[i]; }
#endif
    pp32 operator+(long i) const { return pp32(p + i); }
    pp32 operator-(long i) const { return pp32(p - i); }
    long operator-(const pp32& o) const { return p - o.p; }
    pp32& operator++() { ++p; return *this; }
    pp32 operator++(int) { pp32 o = *this; ++p; return o; }
    pp32& operator--() { --p; return *this; }
    pp32 operator--(int) { pp32 o = *this; --p; return o; }
    pp32& operator+=(long i) { p += i; return *this; }
    pp32& operator-=(long i) { p -= i; return *this; }
    bool operator!() const { return !p; }
    bool operator==(const pp32& o) const { return p == o.p; }
    bool operator!=(const pp32& o) const { return p != o.p; }
#ifdef _WIN32   /* NULL is 0LL (a null pointer constant, but no __null): pp != NULL */
    template <class I, class = typename std::enable_if<std::is_integral<I>::value>::type>
    bool operator==(I x) const { return p == (ptr32<T>*)fe9_p32((uint32_t)x); }
    template <class I, class = typename std::enable_if<std::is_integral<I>::value>::type>
    bool operator!=(I x) const { return p != (ptr32<T>*)fe9_p32((uint32_t)x); }
#endif
};
/* Pass a 32-bit slot to a function that takes `T**` (a cursor it advances, an out
   parameter): `fn(fe9_slot(&obj->cur))`. The callee works on a host copy; the temporary
   writes it back to the slot at the end of the full expression. */
template <class T> struct fe9_slotref {
    ptr32<T>* s;
    T* t;
    ~fe9_slotref() { *s = t; }
    operator T**() { return &t; }
    operator T*&() { return t; }   /* `T*&` parameters (swap helpers) */
    template <class U> explicit operator U**() { return (U**)&t; }
};
template <class T> static inline fe9_slotref<T> fe9_slot(ptr32<T>* p) { return fe9_slotref<T>{p, (T*)*p}; }
template <class T> static inline fe9_slotref<T> fe9_ref(ptr32<T>& p) { return fe9_slotref<T>{&p, (T*)p}; }
/* Big-endian 32-bit pointer slot (relocated pointer fields inside loaded files). */
template <class T> struct alignas(4) bptr32 {
    FE9_SCAN_DTOR(bptr32)
    uint8_t b[4];
    operator T*() const { return (T*)fe9_p32(fe9_ld32(b)); }
    T* operator->() const { return (T*)fe9_p32(fe9_ld32(b)); }
    bptr32& operator=(T* p) { fe9_st32(b, fe9_c32(p)); return *this; }
    template <class U> explicit operator U*() const { return (U*)fe9_p32(fe9_ld32(b)); }
    explicit operator uint32_t() const { return fe9_ld32(b); }
};
/* Parameter type for prototypes that declare a pointer argument as u32/s32.
   Callers keep passing the 32-bit value; the callee (defined with a real pointer
   parameter) receives the expanded pointer. One pointer member -> passed in x0..x7
   exactly like a pointer under AAPCS64. */
struct p32arg {
    void* p;
    p32arg(uint32_t v) : p(fe9_p32(v)) {}
    p32arg(const void* q) : p((void*)q) {}
    p32arg(const be32& b) : p(fe9_p32(fe9_ld32(b.b))) {}   /* big-endian data word holding a Wii address */
    /* exact matches, so that `0`, `s32`, `u16`, LP64 `long` arguments are not ambiguous */
    p32arg(int v) : p(fe9_p32((uint32_t)v)) {}
    p32arg(long v) : p(fe9_p32((uint32_t)v)) {}
    p32arg(unsigned long v) : p(fe9_p32((uint32_t)v)) {}
    /* callbacks passed where a 32-bit value was declared */
    template <class R, class... A> p32arg(R (*f)(A...)) : p((void*)f) {}
    template <class R, class... A> p32arg(R (*f)(A..., ...)) : p((void*)f) {}
};
/* Return type for C++ prototypes whose caller code treats a returned pointer as a 32-bit
   integer (`int h = fn_X(); ... (T*)h`): the callee returns a real pointer (x0); the caller
   converts it to the window offset (checked) where it needs an integer, or uses it as a
   pointer. One pointer member -> returned in x0 exactly like a pointer under AAPCS64. */
struct p32ret {
    FE9_SCAN_DTOR(p32ret)
    void* p;
    operator uint32_t() const { return fe9_c32(p); }
    template <class T> operator T*() const { return (T*)p; }
};
/* Return type for C++ prototypes declaring a pointer result of a function that is defined
   returning a 32-bit integer (host_tu i32ret pass): the callee leaves the Wii address in w0
   (upper half undefined); the caller gets the window pointer (fe9_i2p: small values such as
   NULL stay raw). One 32-bit member -> returned in w0 like the integer. */
template <class T> struct i32ret {
    uint32_t v;
    operator T*() const { return (T*)fe9_i2p(v); }
    T* operator->() const { return (T*)fe9_i2p(v); }
    template <class U = T> U& operator*() const { return *(U*)fe9_i2p(v); }
    template <class U> explicit operator U*() const { return (U*)fe9_i2p(v); }
    explicit operator uint32_t() const { return v; }
    explicit operator int32_t() const { return (int32_t)v; }
    explicit operator unsigned long() const { return v; }
    explicit operator long() const { return (long)v; }
    explicit operator bool() const { return v != 0; }
    bool operator==(decltype(nullptr)) const { return v == 0; }
    bool operator!=(decltype(nullptr)) const { return v != 0; }
    template <class I, class = typename std::enable_if<std::is_integral<I>::value>::type>
    bool operator==(I x) const { return v == (uint32_t)x; }
    template <class I, class = typename std::enable_if<std::is_integral<I>::value>::type>
    bool operator!=(I x) const { return v != (uint32_t)x; }
    template <class U> bool operator==(U* p) const { return (void*)fe9_i2p(v) == (void*)p; }
    template <class U> bool operator!=(U* p) const { return (void*)fe9_i2p(v) != (void*)p; }
};
/* `T **` declared result of an integer-defined function (item slot getters fn_80037BBC /
   fn_80037BD0): a pointer to 32-bit slots. */
template <class T> struct i32ret<T*> {
    uint32_t v;
    operator T**() const { return (T**)fe9_i2p(v); }
    operator ptr32<T>*() const { return (ptr32<T>*)fe9_i2p(v); }
    operator pp32<T>() const { return pp32<T>((ptr32<T>*)fe9_i2p(v)); }
    ptr32<T>& operator*() const { return *(ptr32<T>*)fe9_i2p(v); }
    ptr32<T>& operator[](long i) const { return ((ptr32<T>*)fe9_i2p(v))[i]; }
    template <class U> explicit operator U*() const { return (U*)fe9_i2p(v); }
    explicit operator uint32_t() const { return v; }
    explicit operator int32_t() const { return (int32_t)v; }
    explicit operator bool() const { return v != 0; }
    bool operator==(decltype(nullptr)) const { return v == 0; }
    bool operator!=(decltype(nullptr)) const { return v != 0; }
};
/* Parameter type for C++ prototypes where the callee is defined with a 32-bit integer that
   holds a pointer (slot model: it stores or compares the window offset) and the callers pass
   pointers or integers. One 32-bit member -> passed in a GPR like a u32. */
struct i32arg {
    uint32_t v;
    i32arg(uint32_t x) : v(x) {}
    i32arg(int x) : v((uint32_t)x) {}
    i32arg(long x) : v((uint32_t)x) {}
    i32arg(unsigned long x) : v((uint32_t)x) {}
    i32arg(const void* q) : v(fe9_c32(q)) {}
    template <class T> i32arg(const ptr32<T>& q) : v(q.v) {}
};
/* Parameter type for C++ prototypes that declare a 32-bit integer where the callee is defined
   with a pointer (host_tu parg pass; m2c callers keep game pointers in s32): passed as is, the
   integer arrived as a raw 32-bit address in x0 (upper half zero or undefined). Loads through
   it were rescued by the fault rebase, but comparisons with window pointers failed (STALL
   fn_8013AD70 < fn_80191224: `&self->sentinel` never met the list's window links). Game
   memory values (MEM1, widened data, host allocations, the image alias) become the window
   pointer fe9_p32 gives; code addresses and other integers stay raw (as before). One pointer
   member -> passed in a GPR exactly like the callee's pointer under AAPCS64.
   The value is zero-extended by an explicit `mov wN, wN`: clang reuses the register that held
   the integer as its 64-bit form, but the fault rebase's register sweep in library code
   (strncmp on the same raw address just before, fn_800BA528) may have turned that register
   into a window pointer already, and adding the window again gave 0xA000_8xxx_xxxx. */
static inline void* fe9_a2p(uint32_t v) {
    uint64_t w;
#if defined(__aarch64__)
    __asm__ volatile("mov %w0, %w1" : "=r"(w) : "r"(v));   /* volatile: not hoisted above the call that swept */
#else
    w = v;
#endif
    if ((uint32_t)w - 0x80003100u < 0x00264980u) return (void*)(uintptr_t)w;   /* code: unchanged */
    if ((uint32_t)w - 0x80000000u < 0x01800000u || (uint32_t)w - 0x84000000u < 0x04000000u ||
        (uint32_t)w - 0x10000000u < 0x20000000u || (uint32_t)w - 0x60000000u < 0x20000000u) {
        if ((uint32_t)w - fe9_img_lo32 < fe9_img_len) return (void*)(fe9_img_hi | w);
        return (void*)(fe9_win + w);
    }
    return (void*)(uintptr_t)w;
}
struct fe9_parg {
    void* p;
    template <class I, class = typename std::enable_if<std::is_integral<I>::value || std::is_enum<I>::value>::type>
    fe9_parg(I x) : p(fe9_a2p((uint32_t)x)) {}
    fe9_parg(const void* q) : p((void*)q) {}
    template <class T> fe9_parg(const ptr32<T>& q) : p(fe9_p32(q.v)) {}
};
/* One word of a process script written in C++ as `static void* s[] = { (void*)0x2003, lbl_X,
   (void*)fn_Y, ... }` (P3 round 2): 32-bit on the host, integers kept, addresses as window
   addresses (code: Wii text address).  Dynamic initialisation (host static init). */
struct fe9_sw {
    uint32_t v;
    fe9_sw(int x) : v((uint32_t)x) {}
    fe9_sw(long x) : v((uint32_t)x) {}
#ifdef FE9_LOWWIN
    fe9_sw(const void* p)
        : v(((uintptr_t)p >= fe9_text_lo && (uintptr_t)p < fe9_text_hi)
                ? fe9_c32(p)
                : ((uintptr_t)p < 0x100000000ull ? (uint32_t)(uintptr_t)p : fe9_c32(p))) {}
#else
    fe9_sw(const void* p) : v((uintptr_t)p < 0x100000000ull ? (uint32_t)(uintptr_t)p : fe9_c32(p)) {}
#endif
    template <class R, class... A> fe9_sw(R (*f)(A...)) : v(fe9_c32((const void*)f)) {}
};
#define FE9_SW fe9_sw
/* A u64 field of a Wii-layout object that other code also reads as two u32 words (item flags
   at +0x38, unit flags at +0x108: `*(u32*)(p + 4) & 0x11`). Stored as two native words in Wii
   order (high word first), so both views agree; the u64 view converts. */
struct fe9_wii_u64 {
    FE9_SCAN_DTOR(fe9_wii_u64)
    uint32_t h, l;
    operator uint64_t() const { return ((uint64_t)h << 32) | l; }
    fe9_wii_u64& operator=(uint64_t v) { h = (uint32_t)(v >> 32); l = (uint32_t)v; return *this; }
    fe9_wii_u64& operator|=(uint64_t v) { h |= (uint32_t)(v >> 32); l |= (uint32_t)v; return *this; }
    fe9_wii_u64& operator&=(uint64_t v) { h &= (uint32_t)(v >> 32); l &= (uint32_t)v; return *this; }
    fe9_wii_u64& operator^=(uint64_t v) { h ^= (uint32_t)(v >> 32); l ^= (uint32_t)v; return *this; }
};
/* a 32-bit function-pointer slot called through an unprototyped m2c type `T (**)()` (vtable
   slots in drafts): calls the function with the argument types of the call, in registers
   (tools/port/host_tu.py m2c-vslot) */
template <class R> struct fe9_anyfn {
    uint32_t v;
    template <class... A> R operator()(A... a) const { return ((R(*)(A...))fe9_p32(v))(a...); }
    /* `fp = M2C_FIELD(o, T (**)(), off)` / `(T (*)())M2C_FIELD(...)`: the function pointer */
    template <class F, class = typename std::enable_if<std::is_function<F>::value>::type>
    operator F*() const { return (F*)fe9_p32(v); }
    /* `if (M2C_FIELD(o, T (**)(..), off))`: a null-slot test */
    explicit operator bool() const { return v != 0; }
};
/* a void* result that converts to any object pointer (C code compiled as C++: `T* p = alloc()`) */
struct fe9_anyptr {
    void* p;
    template <class T> operator T*() const { return (T*)p; }
};
/* field of a Wii-layout object at a byte offset, `F(p, T, off)` in hand-written code: pointer
   fields are 32-bit slots (ptr32), everything else is the type itself */
template <class T> struct fe9_field_s { using type = T; };
template <class T> struct fe9_field_s<T*> { using type = ptr32<T>; };
template <class T> using fe9_field_t = typename fe9_field_s<T>::type;
/* `*(T**)&obj->field` in decomp code: the field is a 32-bit slot (ptr32 / u32) or a host
   pointer; FE9_SLOT(T, field) reads and writes it as T* either way */
template <class T, class F> struct fe9_slot_ref {
    F& f;
    T* get() const {
        if constexpr (sizeof(F) == 4) return (T*)fe9_p32(*(const uint32_t*)(const void*)&f);
        else return *(T* const*)(const void*)&f;
    }
    operator T*() const { return get(); }
    T* operator->() const { return get(); }
    const fe9_slot_ref& operator=(T* p) const {
        if constexpr (sizeof(F) == 4) *(uint32_t*)(void*)&f = fe9_c32((const void*)p);
        else *(T**)(void*)&f = p;
        return *this;
    }
};
template <class T, class F> static inline fe9_slot_ref<T, F> fe9_slot(F& f) { return fe9_slot_ref<T, F>{f}; }
#define FE9_SLOT(T, lv) fe9_slot<T>(lv)
#define FE9_P32(T) ptr32<T>
#define FE9_BP32(T) bptr32<T>
#define FE9_BE32 be32
#define FE9_BE16 be16
#define FE9_BES16 bes16
#define FE9_BES32 bes32
#define FE9_BEF32 bef32
#define FE9_BE64 be64
#define FE9_P32ARG p32arg
#endif /* __cplusplus */

#else /* MWCC: plain types, unchanged code generation */
#define fe9_p32(v) ((void*)(v))
#define fe9_c32(p) ((u32)(p))
#define FE9_PTRINT(p) ((u32)(p))
#define FE9_P32(T) T*
#define FE9_SLOT(T, lv) *(T**)&lv
#define FE9_BP32(T) T*
#define FE9_BE32 u32
#define FE9_BE16 u16
#define FE9_BES16 s16
#define FE9_BES32 s32
#define FE9_BEF32 f32
#define FE9_BE64 u64
#define FE9_P32ARG u32
#endif

#endif /* FE9_ENDIAN_H */
