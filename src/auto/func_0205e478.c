/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118b74[];

s32 func_0205e478(void) {
    return *(u32 *)((u8 *)data_02118b74 + 0x4);
}

#pragma thumb reset
