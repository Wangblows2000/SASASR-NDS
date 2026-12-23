#include <nitro/types.h>

#pragma thumb on

u32 current_time(void);
void srand(u32 seed);
s32 rand(void);

u8 *gti2GetChallenge(u8 *p) {
    s32 i;
    s32 acc;
    srand(current_time());
    p[0] = rand() % 0x5d + 0x21;
    acc = 0;
    for (i = 1; i < 0x20; i++) {
        s32 lt = p[i - 1] < p[0] ? 1 : 0;
        s32 big = p[0] < 0x4f ? 1 : 0;
        acc = (p[0] & 1) ^ (acc ^ ((i ^ p[i - 1]) & 1)) ^ big;
        acc ^= lt;
        p[i] = rand() % 0x5d + 0x21;
        if ((acc != 0 && (p[i] & 1) == 0) || (acc == 0 && (p[i] & 1) == 1)) {
            p[i]++;
        }
    }
    return p;
}

#pragma thumb reset
