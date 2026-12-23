#include <nitro/types.h>
#include "libs/MSL/math/w_log.h"
#include "libs/MSL/math/e_log.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void log(void) {
    ((s32 (*)())__ieee754_log)();
}

#pragma thumb reset
