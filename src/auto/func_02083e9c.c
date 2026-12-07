/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120308[];

void func_02083e9c(s32 p0) {
    *(u32 *)data_02120308 = p0;
}

#pragma thumb reset
