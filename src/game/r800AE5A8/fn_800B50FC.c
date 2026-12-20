#include "m2c_prelude.h"

#pragma use_lmw_stmw on

extern s32 (*lbl_80367828)(s32, s32);
extern s32 *lbl_8036782C;
extern s32 *lbl_80367830;
extern s32 *lbl_80367834;
extern s32 *lbl_80367838;
extern s32 lbl_8036783C;

void fn_800B50FC(s32 *base, u32 count) {
    s32 *end;
    s32 *pivot;
    s32 *lo;
    s32 *subPivot;
    u32 step;

    for (;;) {
        end = base + (count - 1);
        lbl_80367838 = end;
        if (count == 2) {
            if (lbl_80367828(*base, *end) > 0) {
                lbl_8036783C = *base;
                *base = *lbl_80367838;
                *lbl_80367838 = lbl_8036783C;
            }
            return;
        }
        if (count == 4) {
            lbl_8036782C = base;
            pivot = end;
            lbl_80367834 = end;
            lbl_80367830 = end - 1;
        } else if (count < 40U) {
            pivot = base + (count >> 1);
            if (lbl_80367828(*base, *end) > 0) {
                if (lbl_80367828(*base, *pivot) < 0) {
                    lbl_8036783C = *lbl_80367838;
                    *lbl_80367838 = *pivot;
                    *pivot = *base;
                    *base = lbl_8036783C;
                } else if (lbl_80367828(*pivot, *lbl_80367838) < 0) {
                    lbl_8036783C = *base;
                    *base = *pivot;
                    *pivot = *lbl_80367838;
                    *lbl_80367838 = lbl_8036783C;
                } else {
                    lbl_8036783C = *base;
                    *base = *lbl_80367838;
                    *lbl_80367838 = lbl_8036783C;
                }
            } else if (lbl_80367828(*base, *pivot) > 0) {
                lbl_8036783C = *base;
                *base = *pivot;
                *pivot = lbl_8036783C;
            } else if (lbl_80367828(*pivot, *lbl_80367838) > 0) {
                lbl_8036783C = *pivot;
                *pivot = *lbl_80367838;
                *lbl_80367838 = lbl_8036783C;
            }
            if (count == 3) {
                return;
            }
            lbl_8036782C = base + 1;
            lbl_80367834 = lbl_80367838;
            lbl_80367830 = lbl_80367838 - 1;
        } else {
            s32 half;
            u32 hit;
            s32 bits;
            s32 shift;
            u32 mask;
            s32 k;
            u32 samples;

            mask = -1U;
            shift = 32;
            bits = 63;

            while (mask != 0) {
                half = shift >> 1;
                hit = mask & count;
                mask &= mask << (half != 0 ? half : 1);
                if (hit != 0) {
                    bits -= shift;
                }
                if (hit == 0) {
                    mask >>= shift;
                }
                shift = half;
            }
            k = (u32)bits > 32U ? 0 : 32 - bits;
            samples = (k & 1) ? (u32)(1 << (k >> 1)) : (count >> (k >> 1));
            step = count / samples;
            lo = base;
            pivot = &base[((s32)samples / 2) * step];
            lbl_80367838 = &base[(samples - 1) * step];

            do {
                lbl_8036782C = lo;
                lbl_80367834 = lbl_80367838;
                lbl_80367830 = lbl_80367838;
                subPivot = &lo[step * ((u32)((s32)(lbl_80367838 - lo) / 2) / step)];

                for (;;) {
                    while (lbl_80367830 >= lbl_8036782C) {
                        s32 c = lbl_80367828(*lbl_80367830, *subPivot);
                        if (c > 0) {
                            lbl_80367834 = lbl_80367830;
                        } else if (c < 0) {
                            goto found_sub;
                        }
                        lbl_80367830 -= step;
                    }
                    break;
                found_sub:
                    while (lbl_8036782C < lbl_80367830) {
                        s32 c2 = lbl_80367828(*lbl_8036782C, *subPivot);
                        if (c2 >= 0) {
                            lbl_8036783C = *lbl_8036782C;
                            *lbl_8036782C = *lbl_80367830;
                            *lbl_80367830 = lbl_8036783C;
                            if (c2 > 0) {
                                lbl_80367834 = lbl_80367830;
                            }
                            if (!(c2 > 0)) {
                                subPivot = lbl_80367830;
                            }
                            lbl_8036782C += step;
                            lbl_80367830 -= step;
                            goto next_sub;
                        }
                        lbl_8036782C += step;
                    }
                    break;
                next_sub:;
                }
                if (lbl_80367834 < subPivot) {
                    lbl_8036783C = *lbl_80367834;
                    *lbl_80367834 = *subPivot;
                    *subPivot = lbl_8036783C;
                    lbl_80367834 += step;
                }
                if (lbl_80367834 <= pivot) {
                    lo = lbl_80367834;
                } else if (lbl_80367830 >= pivot) {
                    lbl_80367838 = lbl_80367830;
                } else {
                    break;
                }
            } while (lo < lbl_80367838);

            lbl_8036782C = base;
            lbl_80367838 = end;
            lbl_80367834 = end;
            lbl_80367830 = end;
        }

        for (;;) {
            while (lbl_80367830 >= lbl_8036782C) {
                s32 c = lbl_80367828(*lbl_80367830, *pivot);
                if (c > 0) {
                    lbl_80367834 = lbl_80367830;
                } else if (c < 0) {
                    goto found_main;
                }
                lbl_80367830 -= 1;
            }
            break;
        found_main:
            while (lbl_8036782C < lbl_80367830) {
                s32 c2 = lbl_80367828(*lbl_8036782C, *pivot);
                if (c2 >= 0) {
                    lbl_8036783C = *lbl_8036782C;
                    *lbl_8036782C = *lbl_80367830;
                    *lbl_80367830 = lbl_8036783C;
                    if (c2 > 0) {
                        lbl_80367834 = lbl_80367830;
                    }
                    if (!(c2 > 0)) {
                        pivot = lbl_80367830;
                    }
                    lbl_8036782C += 1;
                    lbl_80367830 -= 1;
                    goto next_main;
                }
                lbl_8036782C += 1;
            }
            break;
        next_main:;
        }
        if (lbl_80367834 < pivot) {
            lbl_8036783C = *lbl_80367834;
            *lbl_80367834++ = *pivot;
            *pivot = lbl_8036783C;
        }
        {
            s32 *r = lbl_80367830;
            if ((s32)(r - base) < (s32)(lbl_80367838 - lbl_80367834)) {
                lbl_80367830 = base;
                base = lbl_80367834;
                lbl_8036782C = r;
            } else {
                lbl_8036782C = lbl_80367838;
                lbl_80367838 = r;
                lbl_80367830 = lbl_80367834;
            }
        }
        count = (s32)(lbl_80367838 - base) + 1;
        if (lbl_8036782C > lbl_80367830) {
            fn_800B50FC(lbl_80367830, (s32)(lbl_8036782C - lbl_80367830) + 1);
        }
        if (count <= 1U) {
            return;
        }
    }
}
#pragma use_lmw_stmw reset
