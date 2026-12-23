/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OS_InitMessageQueue(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = p1;
    *(u32 *)((u8 *)p0 + 0x14) = p2;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x1c) = 0;
}

#pragma thumb reset
