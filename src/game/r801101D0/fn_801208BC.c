#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft: fn_801208BC, rewritten from the asm (round 7). Not built; compiles with cflags_game. */
s32 fn_80010428();
s32 fn_80010710(u8 *text);
u8 *fn_80104970(u8 *arg0);
extern u8 lbl_8032FE24[];
extern f32 lbl_8036A248;

/* Copy the text up to the next '|' into the shared name buffer and skip the '|'. */
static inline void copy_arg_801208BC(u8 **pp) {
    u8 *dst = lbl_8032FE24;
    while ((s32)**pp != '|')
        *dst++ = *(*pp)++;
    *dst = 0;
    (*pp)++;
}
#define FN_801208BC_COPY_ARG(p) copy_arg_801208BC(&(p))

/*
 * Width of the widest line that `speaker` says in a script text: control codes are skipped
 * (#F<n> picks the font, $W/$s<n> and $c/$d<n> switch speakers, $P / $N / '\n' end a line,
 * $WD / $d<n> of the speaker end the text), other characters are measured with fn_80010428
 * while the speaker talks and skipped otherwise.
 */
s32 fn_801208BC(u8 *text, s32 speaker)
{
    u8 *p;
    s32 maxWidth;
    s32 width;
    s32 cur;
    s32 font;
    u8 *code;
    u8 c;

    cur = speaker;
    maxWidth = -1;
    font = 2;
    p = text;
    for (;;) {
        width = 0;
        for (;;) {
            if ((s8)*p == 0)
                goto done;
            c = *p;
            if ((s8)c == '\n') {
                p++;
                goto newline;
            }
            if ((s8)c == '#') {
                if ((s32)p[1] == 'F')
                    font = (s8)p[3] - '0';
                p += fn_80010710(p);
            }
            if ((s32)*p == '$') {
                code = ++p;
                p++;
                switch ((s8)*code) {
                case 'N':
                    if ((s32)*p != 'D')
                        goto newline;
                    p++;
                    break;
                case 'W':
                case 's':
                    switch ((s8)*p++) {
                    case '0': cur = 0; break;
                    case '1': cur = 1; break;
                    case '2': cur = 2; break;
                    case '3': cur = 3; break;
                    case '4': cur = 4; break;
                    case 'D':
                        if (cur == speaker)
                            goto done;
                        break;
                    }
                    break;
                case 'c':
                    switch ((s8)*p++) {
                    case '0': cur = 0; break;
                    case '1': cur = 1; break;
                    case '2': cur = 2; break;
                    case '3': cur = 3; break;
                    }
                    FN_801208BC_COPY_ARG(p);
                    break;
                case 'd':
                    switch ((s8)*p++) {
                    case '0': cur = 0; break;
                    case '1': cur = 1; break;
                    case '2': cur = 2; break;
                    case '3': cur = 3; break;
                    }
                    if (cur == speaker)
                        goto done;
                    break;
                case 'D':
                case 'M':
                case 'O':
                case 'S':
                case 'U':
                case 'w':
                    p++;
                    break;
                case '=':
                    p += 4;
                    break;
                case 'F':
                    switch ((s32)*p++) {
                    case 'C':
                        FN_801208BC_COPY_ARG(p);
                        break;
                    }
                    break;
                case 'B':
                case 'R':
                    FN_801208BC_COPY_ARG(p);
                    break;
                case 'P':
                    goto newline;
                }
            } else if (cur == speaker) {
                width += fn_80010428(&p, font, lbl_8036A248);
            } else {
                p = fn_80104970(p);
            }
        }
    newline:
        if (maxWidth < width)
            maxWidth = width;
    }
done:
    if (maxWidth < width)
        maxWidth = width;
    return maxWidth;
}
#pragma use_lmw_stmw reset
