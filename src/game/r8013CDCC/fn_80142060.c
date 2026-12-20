#include "m2c_prelude.h"

typedef struct Link { struct Link *next, *prev; } Link;
typedef struct { s32 count; Link head; } List;
void fn_80142060(List *l) { Link *h = &l->head; l->count = 0; h->prev = h; h->next = h; }
