/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020104ac(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)p0 = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)p2;
}

#pragma thumb reset
