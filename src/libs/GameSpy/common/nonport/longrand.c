/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210ef34[];
s32 nextlongrand();

void longrand(void) {
    s32 t0 = nextlongrand(*(u32 *)((u8 *)data_0210ef34 + 0x4));
    *(u32 *)((u8 *)data_0210ef34 + 0x4) = t0;
}

#pragma thumb reset
