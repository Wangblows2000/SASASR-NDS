#include <nitro/types.h>
#include "libs/MSL/math/w_pow.h"
#include "libs/MSL/math/e_pow.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void pow(s32 p0, s32 p1, s32 p2, s32 p3) {
    ((s32 (*)())__ieee754_pow)(p0, p1, p2, p3);
}

#pragma thumb reset
