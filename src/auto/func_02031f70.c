/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02031f70(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x7c4) = p1;
    *(u8 *)((u8 *)p0 + 0x7c8) = p2;
    *(u32 *)((u8 *)p0 + 0x7cc) = ((s32)p1 + *(u32 *)0x2fffc3c);
}

#pragma thumb reset
