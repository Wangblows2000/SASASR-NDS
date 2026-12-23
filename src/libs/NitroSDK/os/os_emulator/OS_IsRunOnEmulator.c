/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_GetConsoleType();

s32 OS_IsRunOnEmulator(void) {
    s32 t0 = OS_GetConsoleType();
    if ((t0 & 0x10000000) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
