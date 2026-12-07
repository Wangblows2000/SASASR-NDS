/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020c5a74(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x2c) = p1;
}

#pragma thumb reset
