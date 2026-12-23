/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_Terminate();

void WMi_SleepCallback(void) {
    OS_Terminate();
}

#pragma thumb reset
