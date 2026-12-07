/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021149f8[];

s32 func_02018270(void) {
    return *(u8 *)((u8 *)data_021149f8 + 0x1);
}

#pragma thumb reset
