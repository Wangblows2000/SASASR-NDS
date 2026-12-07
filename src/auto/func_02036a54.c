/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02036a54(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xc6f) = 1;
    *(u8 *)((u8 *)p0 + 0xc70) = 1;
}

#pragma thumb reset
