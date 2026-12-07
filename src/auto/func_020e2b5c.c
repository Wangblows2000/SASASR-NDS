/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114060[];

void func_020e2b5c(s32 p0) {
    *(u32 *)data_02114060 = p0;
}

#pragma thumb reset
