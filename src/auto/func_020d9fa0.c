/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6a4[];

s32 func_020d9fa0(void) {
    return *(u16 *)((u8 *)data_0212b6a4 + 0x10);
}

#pragma thumb reset
