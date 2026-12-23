/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PM_SendUtilityCommand();

void PMi_SendLEDPatternCommand(s32 p0) {
    PM_SendUtilityCommand(0x12, ((u32)((s32)p0 << 0x10) >> 0x10), 0);
}

#pragma thumb reset
