/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02012ca0(s32 p0) {
    *(u8 *)((u8 *)p0 + 0x5c) = 1;
}

#pragma thumb reset
