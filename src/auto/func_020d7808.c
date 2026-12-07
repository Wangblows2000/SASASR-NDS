/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020d7808(s32 p0, s32 p1) {
    *(u32 *)((u8 *)((s32)p0 << 2) + 0x2fffda0) = p1;
}

#pragma thumb reset
