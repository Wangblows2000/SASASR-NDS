#include <nitro/types.h>

static inline BOOL IsSet(u8 *o, s32 i)
{
    if (i < 50) {
        if ((u8)((o[0x3d + ((u32)i >> 3)] >> (i & 7)) & 1)) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
    return FALSE;
}

#pragma thumb on

s32 SaveData_CountChallenges(u8 *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < 50; i++) {
        if (IsSet(o, i)) {
            n++;
        }
    }
    return n;
}

#pragma thumb reset
