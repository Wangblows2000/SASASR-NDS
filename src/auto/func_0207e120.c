/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120280[];

void func_0207e120(s32 p0) {
    *(u8 *)(*(u32 *)data_02120280 + 0x66) = p0;
}

#pragma thumb reset
