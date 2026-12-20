#include "m2c_prelude.h"

#pragma use_lmw_stmw on
void PSMTXConcat(void *, void *, void *);

struct BoneNode {
    struct BoneNode *parent;
    struct BoneNode *sibling;
    struct BoneNode *child;
    u32 pad0C;
    u8 mtx[0x30];
    u8 pad40[0xEC - 0x40];
    u16 idx;
};

void fn_80065AF8(s32 arg0, struct BoneNode *node, u8 *world, u8 *out) {
    if (node->parent != NULL) {
        PSMTXConcat(world + node->parent->idx * 0x30, world + node->idx * 0x30, world + node->idx * 0x30);
    }
    if (out != NULL) {
        PSMTXConcat(world + node->idx * 0x30, node->mtx, out + node->idx * 0x30);
    }
    if (node->child != NULL) {
        fn_80065AF8(arg0, node->child, world, out);
    }
    if (node->sibling != NULL) {
        fn_80065AF8(arg0, node->sibling, world, out);
    }
}
#pragma use_lmw_stmw reset
