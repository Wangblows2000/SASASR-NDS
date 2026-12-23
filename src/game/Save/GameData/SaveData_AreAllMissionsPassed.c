#include <nitro/types.h>

static inline BOOL Bit1(u8 *o, s32 i)
{
    if (i < 0x37) {
        return (o[i + 6] & 2) ? TRUE : FALSE;
    }
    return FALSE;
}

#pragma thumb on

BOOL SaveData_AreAllMissionsPassed(u8 *o)
{
    s32 i;
    for (i = 0; i < 0x37; i++) {
        if (!Bit1(o, i)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
