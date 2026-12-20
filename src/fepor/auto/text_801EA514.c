// Segment 0x801ea514-0x801ea618 of fepor unit text_801E4540 (tools/carve.py).
/* Functions from 0x801E4540 to 0x801EA8C0, found by decomp-toolkit. */
#include "common.h"
#include "global.h"


struct UnkStruct {
    u32 field_0[0x10];
    u32 field_8;
};

#pragma global_optimizer off
void fn_801E4540(void);
#pragma global_optimizer on
s32 fn_801E45FC(void);


void fn_801E460C(void *arg0);


void fn_801E4900(s16 *arg0, void *arg1);


s8 fn_801E4A60(void *arg0, u8 arg1);
#pragma global_optimizer off
void fn_801E4C48(void *arg0, s8 arg1);
#pragma global_optimizer on
void fn_801E4CF8(void *arg0);


void fn_801E4D54(void *arg0);
#pragma global_optimizer off
void fn_801E4E8C(void *arg0);
#pragma global_optimizer on

#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_801E4FB8(void *arg0);
#pragma use_lmw_stmw reset
#pragma global_optimizer on
/* Draw the 3-tab menu frame (header + tabs) and the selected tab's contents. */
void fn_801E50E4(void *menu);

void fn_801E551C(void);
#pragma use_lmw_stmw on
void fn_801E554C(void *arg0);

void fn_801E5C1C(s32 unused, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u8 arg5, void *arg6);
#pragma use_lmw_stmw on
void fn_801E601C(void *arg0);
#pragma use_lmw_stmw on
void fn_801E6694(void *arg0);
#pragma peephole off
void fn_801E6CEC(void *arg0);
#pragma peephole on
void fn_801E7D18(void *arg0);


void fn_801E7FC0(void *arg0);


void fn_801E80B4(void *arg0);
#pragma global_optimizer on
s32 fn_801E85A4(void *arg0, s32 arg1);


s32 fn_801E8734(void *arg0);


s32 fn_801E87EC(void *arg0, s32 arg1);
#pragma opt_propagation off
s8 fn_801E8920(void *arg0, s32 arg1);
#pragma opt_propagation on
s32 fn_801E8B38(void *arg0, u8 *arg1, s8 arg2);
#pragma optimization_level reset
#pragma global_optimizer on
void fn_801E8D34(u8 *arg0);
#pragma optimization_level 2
#pragma optimization_level reset
#pragma optimization_level 2
#pragma optimization_level reset


s32 fn_801E91E8(void *arg0, u8 *arg1);
#pragma opt_propagation off
s32 fn_801E9410(void *arg0);

/* Clear the status under the tab-menu cursor and run its clear event. */
void fn_801E960C(void *menu);


void fn_801E96D0(void *menu);
#pragma optimization_level 2
void fn_801E97D4(void *arg0);


void fn_801E9864(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma optimization_level reset
void fn_801E9958(void *);
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Initialize a tab menu: look up assets, copy defaults, build text widgets, attach draw callbacks. */
void fn_801E9978(void *menu);


void fn_801E9B80(void *arg0);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

void fn_801E9C24(void);


void *fn_801E9C70(void *arg0);


void fn_801E9D0C(void);


void fn_801E9D3C(s32 arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Reload four map resources and refresh the unit map, preserving unit bitmasks. */
void fn_801E9D68(void);
#pragma global_optimizer on
#pragma use_lmw_stmw reset

void fn_801E9E30(s32 *arg0, u8 *arg1);


void fn_801EA018(s32 *arg0, u8 *arg1);
#pragma optimization_level 3
void fn_801EA248(s32 *arg0, u8 *arg1);
#pragma optimization_level reset
void fn_801EA430(void *arg0);
#pragma optimization_level reset
void fn_801EA514(s32 *arg0, s32 *arg1) {
    void fn_80182514(s32 *, void **, s32 *);

    void **node;
    void *sentinel1;
    void **node2;
    void *sentinel2;
    void **walk;
    void *last;
    void *previous;
    void *remaining;
    s8 key;
    unsigned count;

    if (arg0 == arg1) {
        return;
    }

    node = (void **)arg0[2];
    sentinel1 = arg0 + 1;
    node2 = (void **)arg1[2];
    sentinel2 = arg1 + 1;

    while (node != sentinel1 && node2 != sentinel2) {
        if (*(s8 *)node2[2] < *(s8 *)node[2]) {
            walk = (void **)node2[1];
            count = 1;
            key = *(s8 *)node[2];

            while (walk != sentinel2) {
                if (*(s8 *)walk[2] >= key) {
                    break;
                }
                walk = (void **)walk[1];
                count++;
            }

            last = walk[0];
            previous = node2[0];

            ((void **)previous)[1] = ((void **)last)[1];
            ((void **)((void **)last)[1])[0] = node2[0];

            ((void **)node[0])[1] = node2;
            node2[0] = node[0];

            node2 = walk;
            node[0] = last;
            ((void **)last)[1] = node;

            *arg1 -= count;
            *arg0 += count;
        }

        node = (void **)node[1];
    }

    if (node2 != sentinel2) {
        remaining = node;
        fn_80182514(arg0, &remaining, arg1);
    }
}

void fn_801EA618(s32 *arg0,s32 *arg1,u8 *unused);


void fn_801EA7BC(void *arg0, void *arg1);


/* Functions from 0x801E4540 to 0x801EA8C0, found by decomp-toolkit. */
#include "common.h"
#include "global.h"

extern f32 lbl_8036B6E8;
#include "global.h"
#include "ef.h"

extern u16* lbl_80332020;
