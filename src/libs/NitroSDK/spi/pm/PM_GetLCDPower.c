/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PM_GetLCDPower(void) {
    u16 t0 = *(volatile u16 *)0x4000304;
    s32 v1 = 1;
    if ((t0 & 1) == 0) {
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
