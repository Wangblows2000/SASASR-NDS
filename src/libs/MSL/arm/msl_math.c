#include <nitro/types.h>
#include "libs/MSL/arm/msl_math.h"
#include "libs/Runtime/fp/f_ftod.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void nan(void) {
    ((s32 (*)())_f2d)(*(u32 *)((u8 *)&__float_nan));
}

#pragma thumb reset
