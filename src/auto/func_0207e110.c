/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120280[];

s32 func_0207e110(void) {
    return *(u8 *)(*(u32 *)data_02120280 + 0x60);
}

#pragma thumb reset
