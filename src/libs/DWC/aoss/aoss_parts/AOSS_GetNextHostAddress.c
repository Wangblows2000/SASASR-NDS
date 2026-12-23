#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 AOSS_GetNextHostAddress(s32 p0, s32 p1) {
    s32 v0 = ((((s32)p0 & ~(s32)p1) + 0x1) | ((s32)p0 & (s32)p1));
    if ((u32)((((s32)p0 & ~(s32)p1) + 0x1) | ((s32)p0 & (s32)p1)) >= (u32)(~(s32)p1 | ((s32)p0 & (s32)p1))) {
        v0 = (1 | ((s32)p0 & (s32)p1));
    }
    return v0;
}

#pragma thumb reset
