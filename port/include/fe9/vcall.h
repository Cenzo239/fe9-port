/* fe9/vcall.h: MWCC-layout virtual dispatch for the host (P3, docs/port/P3_BOOT.md 3).
 *
 * For class families whose code mixes clang-compiled virtual calls with raw-offset code
 * written against the MWCC layout (vptr = one 32-bit word, members right after it), the host
 * declaration (TARGET_PC branch of the class header) drops `virtual`: the vptr becomes an
 * explicit `u32` member at its MWCC offset, holding the 32-bit window address of the
 * generated vtable (gen_data.py: GameCube layout, 8-byte header kept, 32-bit function words =
 * GameCube text addresses, mapped to the host function by fe9_p32), and each virtual method
 * becomes an inline dispatcher through that table (tools/port/host_tu.py vconv pass).
 * Hand-written vtable stores (`*(void***)p = lbl_X`) become FE9_SETVT (4-byte store).
 * Only included under TARGET_PC.
 */
#ifndef FE9_VCALL_H
#define FE9_VCALL_H
#include <stdint.h>
#include "fe9/endian.h"

/* the generated vtable at window address `vt`; MWCC slot offset `slot` (0x08 = first) */
static inline void* fe9_vslot(uint32_t vt, unsigned slot) {
    return fe9_p32(*(const uint32_t*)((const char*)fe9_p32(vt) + slot));
}
/* -DFE9_VCALL_POISON (test build on arm64): fills x1..x7 before every virtual call, so an
   argument the C forgot to pass arrives as a bad pointer instead of the caller's leftover value.
   The first two instructions name the slot and the number of integer arguments after `this`,
   for tools/port/vcallargs.py (docs/port/WIN64_ABI.md, "Virtual calls that drop an argument") */
#if defined(FE9_VCALL_POISON) && defined(__aarch64__)
#define FE9_VINLINE static inline __attribute__((always_inline))
#define FE9_VPOISON(slot, n) __asm__ volatile( \
    "movz x1, #%0\n movz x1, #%1\n movz x1, #0x5a5a, lsl #48\n movk x1, #0x5a5a\n" \
    "mov x2, x1\n mov x3, x1\n mov x4, x1\n mov x5, x1\n mov x6, x1\n mov x7, x1" \
    :: "i"(slot), "i"(n) : "x1", "x2", "x3", "x4", "x5", "x6", "x7")
#else
#define FE9_VINLINE static inline
#define FE9_VPOISON(slot, n) ((void)0)
#endif
#ifdef __cplusplus
/* classes that stand for a scalar result (returned in r3 / f1 on the console) */
template <class R> struct fe9_vret_inreg { static const bool v = false; };
template <class T> struct fe9_vret_inreg<ptr32<T>> { static const bool v = true; };
template <class T> struct fe9_vret_inreg<pp32<T>> { static const bool v = true; };
template <class T> struct fe9_vret_inreg<i32ret<T>> { static const bool v = true; };
template <class T> struct fe9_vret_inreg<bptr32<T>> { static const bool v = true; };
template <> struct fe9_vret_inreg<be32> { static const bool v = true; };
template <> struct fe9_vret_inreg<be16> { static const bool v = true; };
template <> struct fe9_vret_inreg<bes32> { static const bool v = true; };
template <> struct fe9_vret_inreg<bes16> { static const bool v = true; };
template <> struct fe9_vret_inreg<bef32> { static const bool v = true; };
template <> struct fe9_vret_inreg<be64> { static const bool v = true; };
template <> struct fe9_vret_inreg<p32ret> { static const bool v = true; };
/* Arguments: MWCC passes a struct argument by value as the address of a copy; clang (arm64)
   passes a trivially copyable struct of up to 16 bytes in registers (fn_8011CC38's Rect to
   fn_800E2A00 arrived as x0..x3 bytes, read as a pointer), a larger or non-trivial one as the
   address of a copy (same as MWCC). The dispatchers below pass every class argument as the
   address of their own by-value copy, so both cases leave as the MWCC form. Checked over all
   host TUs with tools/port/abiscan.py (P3_STUBS round 16): no game function reachable through
   a vtable or a function pointer word takes a register-passed struct by value; every callee of
   a virtual call with a struct argument takes a pointer. Scalar wrappers (ptr32, be32, fe9_parg,
   ...) stay values. */
template <class A> struct fe9_varg_inreg { static const bool v = fe9_vret_inreg<A>::v; };
template <> struct fe9_varg_inreg<fe9_parg> { static const bool v = true; };
template <class A>
static inline auto fe9_vabi(A& x) {
    if constexpr (__is_class(A) && !fe9_varg_inreg<A>::v) return (const void*)&x;
    else return x;
}
/* integer registers the arguments take */
template <class... A> struct fe9_vints { static const int n = 0; };
template <class A, class... B> struct fe9_vints<A, B...> {
    static const int n = !(__is_floating_point(A) || __is_same(A, bef32)) + fe9_vints<B...>::n;
};
template <class R, class T, class... A>
FE9_VINLINE R fe9_vcall(T* obj, unsigned vptrOff, unsigned slot, A... a) {
    uint32_t vt = *(const uint32_t*)((const char*)obj + vptrOff);
    { auto fe9_f = (R(*)(T*, decltype(fe9_vabi(a))...))fe9_vslot(vt, slot); FE9_VPOISON(slot, fe9_vints<A...>::n); return fe9_f(obj, fe9_vabi(a)...); }
}
/* same, with the vptr word passed directly (classes converted by tools/port/vconv.py
   declare it as the member `fe9_vt` at the MWCC position) */
template <class R, class T, class... A>
FE9_VINLINE R fe9_vcall_vt(T* obj, uint32_t vt, unsigned slot, A... a) {
    if constexpr (__is_pointer(R)) {
        /* the implementation may be declared with a 32-bit result (u32 / int holding a Wii-layout
           pointer, e.g. fn_80024E80): a value without the upper half is a window offset */
        auto fe9_f = (uintptr_t(*)(T*, decltype(fe9_vabi(a))...))fe9_vslot(vt, slot); FE9_VPOISON(slot, fe9_vints<A...>::n); uintptr_t r = fe9_f(obj, fe9_vabi(a)...);
        /* (an s32 result may also come back sign-extended: 0xFFFFFFFF8xxxxxxx) */
        if ((r >> 32 == 0 || r >> 32 == 0xFFFFFFFFu) && (uint32_t)r >= 0x10000) return (R)fe9_p32((uint32_t)r);
        return (R)r;
    } else if constexpr (__is_class(R)) {
        /* a struct returned by value (Vec3, String, ...): MWCC passes the result slot as a
           hidden first argument, `this` second (clang would return it in registers / x8);
           the scalar wrappers (ptr32, pp32, i32ret, be32 ...) stand for values returned in r3 */
        if constexpr (!fe9_vret_inreg<R>::v) {
            alignas(R) unsigned char fe9_r[sizeof(R)];
            { auto fe9_f = (void (*)(void*, T*, decltype(fe9_vabi(a))...))fe9_vslot(vt, slot); FE9_VPOISON(slot, fe9_vints<A...>::n + 1); fe9_f(fe9_r, obj, fe9_vabi(a)...); }
            return *(R*)fe9_r;
        } else {
            { auto fe9_f = (R(*)(T*, decltype(fe9_vabi(a))...))fe9_vslot(vt, slot); FE9_VPOISON(slot, fe9_vints<A...>::n); return fe9_f(obj, fe9_vabi(a)...); }
        }
    } else {
        { auto fe9_f = (R(*)(T*, decltype(fe9_vabi(a))...))fe9_vslot(vt, slot); FE9_VPOISON(slot, fe9_vints<A...>::n); return fe9_f(obj, fe9_vabi(a)...); }
    }
}
#endif
#ifdef __cplusplus
/* `delete p` of an MWCC-layout object: its virtual deleting destructor (this, 1) at MWCC slot
   `slot`, vptr word at byte `vptrOff` (a host `delete` would free() game heap memory) */
template <class T>
static inline void fe9_vdelete(T* obj, unsigned vptrOff, unsigned slot) {
    if (obj) fe9_vcall<void>(obj, vptrOff, slot, 1);
}
#endif
/* store a vtable address into the 32-bit vptr word at `p` */
#define FE9_SETVT(p, vtbl) (*(uint32_t*)(void*)(p) = fe9_c32((const void*)(vtbl)))
#endif
