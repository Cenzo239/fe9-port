#include "m2c_prelude.h"

char *strcat(char *, const char *);
u32 strlen(const char *);
void fn_801CDDC8(u8 *o, char *buf) { u32 *q = (u32 *)(o + 0x3c); buf[0] = 0; while (*q != 0) { strlen((char *)q); strcat(buf, (char *)q); q++; } }
