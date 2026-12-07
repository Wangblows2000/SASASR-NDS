/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02036a3c(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xc6c) = 1;
}

#pragma thumb reset
