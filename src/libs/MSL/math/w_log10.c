#include <nitro/types.h>
#include "libs/MSL/math/w_log10.h"
#include "libs/MSL/math/e_log10.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void log10(void) {
    ((s32 (*)())__ieee754_log10)();
}

#pragma thumb reset
