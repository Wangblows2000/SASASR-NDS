/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02077d88(s32 p0, u8 *p1) {
    *(u32 *)p1 = p0;
    *(u16 *)((u8 *)p1 + 0x4) = 1;
}

#pragma thumb reset
