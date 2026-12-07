/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212c288[];

void func_020e0378(s32 p0) {
    *(u32 *)((u8 *)data_0212c288 + 0x18) = p0;
}

#pragma thumb reset
