/* wip draft (hand): pad_00_800034AC_init. Not built; compiles with cflags_game. */
#include "m2c_prelude.h"

/* Not code: these bytes in .init are the MetroTRK version string
 * ("Metrowerks Target Resident Kernel ...") that the disassembler split as a
 * function. The port ignores it; the body is empty on purpose. */
void pad_00_800034AC_init(void) {
}
