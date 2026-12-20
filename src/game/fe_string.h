#ifndef FE_STRING_H
#define FE_STRING_H
/* The game's string class (MSL basic_string layout: size, capacity, data).
   Constructors and the destructor are out-of-line functions with plain
   fn_ names, so the class wraps them in inline members: a call through
   the wrapper compiles to the same code as a call to the real member.
   Caveat: the inline destructor makes MWCC emit a weak out-of-line
   __dt__6StringFv into every object that destroys a String. That is fine
   for NonMatching units; before such a unit is linked, ~String() must
   become an out-of-line function (rename fn_800C9A60 to __dt__6StringFv
   in symbols.txt and the C units that call it). Writing the destructor
   calls by hand instead does not match (temporaries are destroyed in a
   different order). */
struct StrAlloc { StrAlloc() {} };
struct String;
extern "C" {
void fn_800C9ABC(String *, const char *, const StrAlloc *); /* String(const char *) */
void fn_800C9B6C(String *, const String *);                 /* String(const String &) */
void fn_800C9A60(String *, s32);                            /* ~String() */
String *fn_800C9758(String *, const String *, u32, u32);     /* assign(s, pos, n) */
}
struct String {
    u32 size;
    u32 cap;
#if TARGET_PC
    ptr32<char> data;   /* 12-byte GameCube layout: arrays of String (SVec) step 0xC */
#else
    char *data;
#endif
    String() { cap = 0; size = 0; data = 0; cap = 0; }
    String(const char *s, const StrAlloc &a = StrAlloc()) { fn_800C9ABC(this, s, &a); }
    String(const String &o) { fn_800C9B6C(this, &o); }
    ~String() { fn_800C9A60(this, -1); }
    String &operator=(const String &o) { return *fn_800C9758(this, &o, 0, (u32)-1); }
};
#if TARGET_PC
/* Functions returning a String by value: MWCC passes the result slot as a hidden first
   argument (r3), clang (arm64) in x8 / registers. On the host the game's definitions take the
   slot as their first parameter, so the C++ units call them through these shims (their own
   declarations are under #if !TARGET_PC); fn_801134EC / fn_801165B4 are defined in C++ and
   get an extern "C" slot-first entry in their units. */
#define FE9_SRET_BODY(name, ...) { String r_; name##__sret(&r_, __VA_ARGS__); return r_; }
extern "C" void fn_800CBF24__sret(String *, const char *, const String *) __asm__(HTU_SYM("fn_800CBF24"));
extern "C" void fn_800CB90C__sret(String *, const String *, const char *) __asm__(HTU_SYM("fn_800CB90C"));
extern "C" void fn_800CB8A4__sret(String *, const String *, const String *) __asm__(HTU_SYM("fn_800CB8A4"));
extern "C" void fn_800D5D04__sret(String *, const String *, u32, u32) __asm__(HTU_SYM("fn_800D5D04"));
extern "C" void fn_80199318__sret(String *, void *) __asm__(HTU_SYM("fn_80199318"));
static inline String fn_800CBF24(const char *a, const String &b) FE9_SRET_BODY(fn_800CBF24, a, &b)
static inline String fn_800CB90C(const String &a, const char *b) FE9_SRET_BODY(fn_800CB90C, &a, b)
static inline String fn_800CB90C(const void *a, const char *b) FE9_SRET_BODY(fn_800CB90C, (const String *)a, b)
static inline String fn_800CB8A4(const String &a, const String &b) FE9_SRET_BODY(fn_800CB8A4, &a, &b)
static inline String fn_800D5D04(const String &a, u32 p, u32 n) FE9_SRET_BODY(fn_800D5D04, &a, p, n)
static inline String fn_80199318(void *a) FE9_SRET_BODY(fn_80199318, a)
extern "C" void fn_80198F8C__sret(String *, void *) __asm__(HTU_SYM("fn_80198F8C"));
static inline String fn_80198F8C(void *a) FE9_SRET_BODY(fn_80198F8C, a)
#ifndef FE9_DEF_fn_801134EC
extern "C" void fn_801134EC__sret(String *, void *, const String *) __asm__(HTU_SYM("fn_801134EC"));
static inline String fn_801134EC(void *o, const String &n) FE9_SRET_BODY(fn_801134EC, o, &n)
#endif
#ifndef FE9_DEF_fn_801165B4
extern "C" void fn_801165B4__sret(String *, u8 *) __asm__(HTU_SYM("fn_801165B4"));
static inline String fn_801165B4(u8 *o) FE9_SRET_BODY(fn_801165B4, o)
#endif
#endif
#endif
