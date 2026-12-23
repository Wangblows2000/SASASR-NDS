/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_Copy32B();

void G3X_SetFogTable(s32 p0) {
    MI_Copy32B(p0, 0x4000360);
}

#pragma thumb reset
