#include <nitro/types.h>

#pragma thumb on

BOOL SaveData_IsTimeTrialCompleted(u8 *o, s32 i)
{
    if ((u8)((o[0x53 + ((u32)i >> 3)] >> (i & 7)) & 1)) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
