/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210c0c4[];

s32 func_02071120(void) {
    return *(u32 *)data_0210c0c4;
}

#pragma thumb reset
