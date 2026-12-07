/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113a58[];

void func_020c300c(s32 p0) {
    *(u32 *)data_02113a58 = p0;
}

#pragma thumb reset
