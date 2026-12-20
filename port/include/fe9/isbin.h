/* fe9/isbin.h: per-label converters for IS relocatable containers (port/dol-extra/formats.cpp).
 *
 * fn_8003F87C (the game's container loader) turns the header, the relocation table, the label
 * table and every relocated pointer word into host order, then calls fe9_isbin_to_host. That
 * walks the labels and hands each one whose name matches a registered pattern to its walker.
 * A walker converts the records with layout strings (fe9_isbin_conv); words in the relocation
 * table (pointers, already host order) are never touched, and every halfword is converted at
 * most once per load (records shared by several labels are safe).
 *
 * Layout string: 'b' byte, 'h' 16-bit, 'w' 32-bit (integer or float), 'p' pointer word
 * (skipped), 'x' 4 bytes left alone; a decimal count after a letter repeats it.
 *
 * Register from any port source, before the file loads (e.g. a static initialiser):
 *     static void sfx(Fe9IsCtx& c, uint32_t off) { ... fe9_isbin_conv(c, off + 4 * i, "h2 w"); }
 *     static const bool r = fe9_isbin_register("SFXTable$", sfx);
 * Pattern: a label prefix, or the whole label when it ends with '$'.
 * Built-in layouts: RID_* (rect / window layouts), TUT_DATA, .gs models (formats.cpp).
 */
#ifndef FE9_ISBIN_H
#define FE9_ISBIN_H
#include <stdint.h>

struct Fe9IsCtx {
    uint8_t* data;          /* container data (file + 0x20); offsets are relative to it */
    uint32_t size;          /* data size */
    const uint8_t* ptrbit;  /* bit per data word: relocated pointer */
    uint8_t* done;          /* bit per data halfword: converted already */
};
typedef void (*Fe9IsWalker)(Fe9IsCtx& c, uint32_t off);

bool fe9_isbin_register(const char* pattern, Fe9IsWalker walk);
/* converts the record at off with a layout string; returns its length in bytes */
uint32_t fe9_isbin_conv(Fe9IsCtx& c, uint32_t off, const char* spec);
/* the data offset the pointer word at off holds (not yet relocated), or ~0u */
uint32_t fe9_isbin_ptr(const Fe9IsCtx& c, uint32_t off);
bool fe9_isbin_is_ptr(const Fe9IsCtx& c, uint32_t off);
/* first conversion of the halfword at off? (marks it) */
bool fe9_isbin_take(Fe9IsCtx& c, uint32_t off);
#endif
