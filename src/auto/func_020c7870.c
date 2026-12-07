/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020c7870(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p2 + 0x90) = 0;
}

#pragma thumb reset
