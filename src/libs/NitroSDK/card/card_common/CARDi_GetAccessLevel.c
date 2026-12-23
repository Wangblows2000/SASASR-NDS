/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_GetBootType();

s32 CARDi_GetAccessLevel(void) {
    s32 t0 = OS_GetBootType();
    if (t0 == 1) {
        return 7;
    }
    return 3;
}

#pragma thumb reset
