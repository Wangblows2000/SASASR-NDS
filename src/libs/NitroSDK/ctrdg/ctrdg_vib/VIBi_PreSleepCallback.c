/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 VIB_StopPulse();

void VIBi_PreSleepCallback(void) {
    VIB_StopPulse();
}

#pragma thumb reset
