#include <nitro/types.h>

extern u8 sNewChallenges[];

#pragma thumb on
void SaveData_SetChallengeNew(u32 n, BOOL set)
{
    if ((s32)n < 50) {
        u32 i = n >> 3;
        u8 m = 0x80 >> (n & 7);
        if (set)
            sNewChallenges[i] |= m;
        else
            sNewChallenges[i] &= (u8)~m;
    }
}
#pragma thumb reset
