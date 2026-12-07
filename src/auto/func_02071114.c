/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210c0c4[];

void func_02071114(s32 p0) {
    *(u32 *)data_0210c0c4 = p0;
}

#pragma thumb reset
