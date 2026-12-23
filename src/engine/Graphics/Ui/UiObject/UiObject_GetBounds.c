/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiObject_GetBounds(s32 p0, u8 *p1) {
    *(u32 *)p1 = -1;
    *(u32 *)((u8 *)p1 + 0x4) = -1;
    *(u32 *)((u8 *)p1 + 0x8) = -1;
    *(u32 *)((u8 *)p1 + 0xc) = -1;
    *(u32 *)((u8 *)p1 + 0x10) = -1;
    *(u32 *)((u8 *)p1 + 0x14) = -1;
    *(u32 *)((u8 *)p1 + 0x18) = -1;
    *(u32 *)((u8 *)p1 + 0x1c) = -1;
    *(u8 *)((u8 *)p1 + 0x20) = 0;
}

#pragma thumb reset
