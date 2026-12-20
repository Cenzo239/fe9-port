/* MSL signal.c: raise() (fn_80234198's neighbour, called by address name). */
#include "types.h"

void __begin_critical_region(s32 region);
void __end_critical_region(s32 region);
void exit(s32 status);
typedef void (*__signal_func_ptr)(s32);
extern __signal_func_ptr lbl_8033E170[6]; /* signal_funcs */

/* raise */
s32 fn_802340D8(s32 sig)
{
	__signal_func_ptr func;

	if (sig < 1 || sig > 6) {
		return -1;
	}
	__begin_critical_region(4);
	func = lbl_8033E170[sig - 1];
	if (func != (__signal_func_ptr)1) {
		lbl_8033E170[sig - 1] = 0;
	}
	__end_critical_region(4);
	if (func == (__signal_func_ptr)1 || (func == 0 && sig == 1)) {
		return 0;
	}
	if (func == 0) {
		exit(0);
	}
	func(sig);
	return 0;
}
