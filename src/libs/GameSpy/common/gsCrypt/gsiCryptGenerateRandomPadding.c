#include <nitro/types.h>

#pragma thumb on

u32 current_time(void);
void Util_RandSeed(u32 seed);
s32 Util_RandInt(s32 lo, s32 hi);

void gsiCryptGenerateRandomPadding(u8 *buf, u32 n) {
    u32 i;
    Util_RandSeed(current_time());
    for (i = 0; i < n; i++) {
        buf[i] = Util_RandInt(0, 0xff) + 1;
    }
}

#pragma thumb reset
