#include <nitro/types.h>

#pragma thumb on

BOOL SaveData_IsChallengeUnlocked(u8 *o, s32 i)
{
    if (i < 0x32) {
        if ((u8)((o[0x3d + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

#pragma thumb reset
