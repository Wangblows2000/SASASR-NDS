/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PMi_PrepareForPowerOff();
s32 PM_SendUtilityCommandAsync();

void PM_ForceToPowerOffAsync(s32 p0, s32 p1) {
    PMi_PrepareForPowerOff();
    PM_SendUtilityCommandAsync(0xe, 0, 0, p0, p1);
}

#pragma thumb reset
