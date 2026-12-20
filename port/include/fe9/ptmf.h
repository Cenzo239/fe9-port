/* fe9/ptmf.h: MWCC pointers to member functions on the host (monkey round 3).
 *
 * MWCC: a pointer to member function is 12 bytes {this delta, vtable offset, data}: vtable
 * offset -1 = non-virtual, data = the function's address; otherwise data = the vptr's offset
 * in the object and vtable offset = the slot's MWCC offset (0x08 = first virtual). The drafts
 * either index the vtable with raw 8-byte loads (`*(void **)(*(u8 **)(obj + data) + voff)`:
 * reads the 32-bit vptr and the next word, e.g. the refcount, as one pointer) or use a clang
 * member pointer `(o->*pm)(..)` on the constant (clang's is {fn, adj}, 16 bytes, and vconv
 * classes have no clang vtable). Both crash. fe9_ptmf_fn() resolves the constant by hand:
 * vptr and slots are 32-bit (fe9_vslot), the words of the constant are in host order or still
 * big-endian (gen_data.py emits relocation-free data without an access hint as on disc), and
 * a host-form constant {void *fn, long adj} (gen_data.py `ptmf` kind) is recognised too.
 * Only included under TARGET_PC.
 */
#ifndef FE9_PTMF_H
#define FE9_PTMF_H
#include <stdint.h>
#include "fe9/vcall.h"

/* -> the function to call; *self = the adjusted `this` */
static inline int fe9_ptmf_slot_ok(uint32_t v) { return v == 0xFFFFFFFFu || (v >= 8 && v < 0x10000u && !(v & 3)); }
/* the constant at pm -> its MWCC words {delta, vtable offset, data} in host order */
static inline void fe9_ptmf_decode(const void* pm, uint32_t out[3]) {
    const uint32_t* w = (const uint32_t*)pm;
    uint32_t d = w[0], v = w[1], f = w[2];
    if (v == 0xFFFFFFFFu ? (f & 0xFFu) == 0x80u && (f >> 24) != 0x80u : !fe9_ptmf_slot_ok(v)) {
        if (fe9_ptmf_slot_ok(__builtin_bswap32(v))) {   /* big-endian as on disc */
            d = __builtin_bswap32(d);
            v = __builtin_bswap32(v);
            f = __builtin_bswap32(f);
        } else {   /* host form {void *fn, long adj} (Itanium: adj = 2 * delta on arm64, delta on x86-64) */
            uint64_t fn = (uint64_t)w[0] | ((uint64_t)w[1] << 32);
            /* adj's low word only: the drafts copy these constants as 12-byte MWCC structs
               (fn_8014017C: struct Vec {s32 x, y, z}), so the fourth word is whatever follows
               on the stack (an odd one made delta 0x80000000: forge purchase crash) */
            int32_t adj = (int32_t)w[2];
#if defined(__x86_64__)
            d = (uint32_t)adj;          /* Itanium x86-64: adj = delta (gen_data.py IS_X86) */
#else
            d = (uint32_t)(adj >> 1);   /* Itanium arm64: adj = 2 * delta */
#endif
            v = 0xFFFFFFFFu;
            f = fe9_c32((const void*)(uintptr_t)fn);
        }
    }
    out[0] = d;
    out[1] = v;
    out[2] = f;
}
/* copy a constant into a 12-byte MWCC slot (normalized: host order, 32-bit function) */
static inline void fe9_ptmf_store(void* dst, const void* src) {
    uint32_t w[3];
    fe9_ptmf_decode(src, w);
    ((uint32_t*)dst)[0] = w[0];
    ((uint32_t*)dst)[1] = w[1];
    ((uint32_t*)dst)[2] = w[2];
}
/* -> the function to call; *self = the adjusted `this` */
static inline void* fe9_ptmf_fn(const void* pm, void* obj, void** self) {
    uint32_t w[3];
    fe9_ptmf_decode(pm, w);
    char* o = (char*)obj + (int32_t)w[0];
    *self = o;
    if ((int32_t)w[1] < 0) return fe9_p32(w[2]);
    return fe9_vslot(*(const uint32_t*)(o + (int32_t)w[2]), w[1]);
}
static inline void* fe9_ptmf_this(const void* pm, void* obj) {
    void* self;
    (void)fe9_ptmf_fn(pm, obj, &self);
    return self;
}
#ifdef __cplusplus
extern "C++" {   /* (host TUs wrap the game code in extern "C") */
/* (obj->*pm)(args...) for an MWCC constant */
template <class R = void, class... A>
static inline R fe9_ptmf_call(const void* pm, void* obj, A... a) {
    void* self;
    void* fn = fe9_ptmf_fn(pm, obj, &self);
    return ((R(*)(void*, A...))fn)(self, a...);
}
}
#endif
#endif
