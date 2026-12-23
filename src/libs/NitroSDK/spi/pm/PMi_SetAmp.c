/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PM_GetLCDPower();
s32 PM_SendUtilityCommand();

s32 PMi_SetAmp(s32 p0) {
    s32 t0 = PM_GetLCDPower();
    if (t0 != 0) {
        s32 t1 = PM_SendUtilityCommand(0x10, ((u32)((s32)p0 << 0x10) >> 0x10), 0);
        return t1;
    }
    return 0;
}

#pragma thumb reset
