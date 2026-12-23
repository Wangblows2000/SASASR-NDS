#include <nitro/types.h>

#pragma thumb on

BOOL SaveData_IsMissionUnlocked(u8 *o, s32 i)
{
    if (i < 0x37) {
        if (o[i + 6] & 1) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

#pragma thumb reset
