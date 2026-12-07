/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd74[];

void func_02076708(s32 p0) {
    *(u32 *)((u8 *)data_0211dd74 + 0x10) = p0;
}

#pragma thumb reset
