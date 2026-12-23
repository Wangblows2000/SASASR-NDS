#include <nitro/types.h>

extern u8 sNewChallenges[];

#pragma thumb on
s32 SaveData_GetNextNewChallenge(void)
{
    u32 i;
    for (i = 0; i < 7; i++) {
        u8 b = sNewChallenges[i];
        if (b != 0) {
            u8 m = 0x80;
            s32 j = 0;
            do {
                if (m & b)
                    return (i << 3) + j;
                j++;
                m = 0x80 >> j;
            } while (m != 0);
        }
    }
    return -1;
}
#pragma thumb reset
