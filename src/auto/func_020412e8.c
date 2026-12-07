/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02108070[];

void func_020412e8(s32 p0) {
    *(u8 *)data_02108070 = p0;
}

#pragma thumb reset
