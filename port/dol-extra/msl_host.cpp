/* msl_host.cpp: MSL C library entry points the game calls by address that the host maps to
 * its own C library (P3 stubs, docs/port/P3_STUBS.md).
 *
 * fn_80232058 is MSL's fprintf(FILE *, const char *, ...). The game uses it on its standard
 * streams (the String class's error paths, debug output); the FILE argument is an MSL
 * __files entry in the window, so the text always goes to the host's stderr. Arguments are
 * formatted by os_dol.cpp's fe9_vformat (32-bit %s window addresses).
 */
#include <math.h>

#include <cstdarg>
#include <cstdio>

extern "C" int fe9_vformat(char* out, size_t cap, const char* fmt, va_list ap);

extern "C" int fn_80232058(void* file, const char* fmt, ...) {
    (void)file;
    char buf[2048];
    va_list ap;
    va_start(ap, fmt);
    int n = fe9_vformat(buf, sizeof buf, fmt, ap);
    va_end(ap);
    fputs(buf, stderr);
    return n;
}

/* fn_8023108C: MSL's itoa(value, buf, base) (digits 0-9 A-Z, '-' for negatives; the wip C in
   src/MSL_C/wip is not built, so the call ended in the strict stub: chapter 27 (C27) text) */
extern "C" char* fn_8023108C(int value, char* buf, unsigned base) {
    unsigned v = value < 0 ? 0u - (unsigned)value : (unsigned)value;
    char tmp[40];
    int n = 0;
    do {
        unsigned d = v % base;
        tmp[n++] = (char)(d > 9 ? d + 0x37 : d + 0x30);
    } while ((v /= base) != 0);
    if (value < 0) tmp[n++] = '-';
    for (int i = 0; i < n; i++) buf[i] = tmp[n - 1 - i];
    buf[n] = 0;
    return buf;
}

/* MSL math kernels (__ieee754_pow / sqrt / fmod, tools/port/gen_data.py MSL_FORWARDS): the game
   defines its own pow / sqrt / fmod, which call these, so they use the host's long double versions.
   Called through a variable: where long double is double the compiler turns a direct powl() into
   pow(), which would be the game's own function again. */
static long double (*volatile sPow)(long double, long double) = powl;
static long double (*volatile sSqrt)(long double) = sqrtl;
static long double (*volatile sFmod)(long double, long double) = fmodl;
extern "C" double fe9_msl_pow(double x, double y) { return (double)sPow(x, y); }
extern "C" double fe9_msl_sqrt(double x) { return (double)sSqrt(x); }
extern "C" double fe9_msl_fmod(double x, double y) { return (double)sFmod(x, y); }
