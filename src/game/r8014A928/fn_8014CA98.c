#include "m2c_prelude.h"

typedef struct { char s[0xc]; } E;
typedef struct { u8 pad[0x20]; E e[1]; } S;
char *strcpy(char *, const char *);
void fn_8014CA98(S *s, s32 i, const char *str) { if (str != 0) strcpy(s->e[i].s, str); }
