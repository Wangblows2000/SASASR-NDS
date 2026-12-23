/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210ef34[];

void Util_RandSeed(s32 p0) {
    s32 v0;
    if ((s32)p0 != 0) {
        v0 = (0x7fffffff & (s32)p0);
    } else {
        v0 = 1;
    }
    *(u32 *)((u8 *)data_0210ef34 + 0x4) = v0;
}

#pragma thumb reset
