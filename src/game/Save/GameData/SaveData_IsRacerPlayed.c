#include <nitro/types.h>

#pragma thumb on

BOOL SaveData_IsRacerPlayed(u8 *o, s32 i)
{
    if (i < 0x14) {
        if ((u8)((o[0x4d + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

#pragma thumb reset
