/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bd0[];

void func_02060ef0(s32 p0) {
    *(u8 *)data_02118bd0 = p0;
}

#pragma thumb reset
