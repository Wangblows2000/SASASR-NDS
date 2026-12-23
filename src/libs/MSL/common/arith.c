#include <nitro/types.h>
#include "libs/MSL/common/arith.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 abs(s32 p0) {
    s32 v0 = (s32)p0;
    if ((s32)p0 < 0) {
        v0 = -v0;
    }
    return v0;
}

#pragma thumb reset
