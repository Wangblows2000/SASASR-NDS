/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiDrawList_Append(u8 *p0, u8 *p1) {
    if (*(u32 *)((u8 *)p0 + 0x4) == 0) {
        *(u32 *)p0 = p1;
        *(u32 *)((u8 *)p0 + 0x4) = p1;
        *(u32 *)((u8 *)p1 + 0x4) = 0;
        *(u32 *)((u8 *)p1 + 0x8) = 0;
    } else {
        *(u32 *)((u8 *)p1 + 0x4) = 0;
        *(u32 *)((u8 *)p1 + 0x8) = *(u32 *)((u8 *)p0 + 0x4);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x4) + 0x4) = (u32)p1;
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
    }
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + 0x1);
}

#pragma thumb reset
