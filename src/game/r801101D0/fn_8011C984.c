#include "m2c_prelude.h"

typedef struct { u8 pad[0xbc]; u32 n; void **arr; } V;
void *fn_8011C984(V *v, u32 i) {
    if (i < v->n) return v->arr[i];
    return 0;
}
