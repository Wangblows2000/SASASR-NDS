/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiGroup_GetPosition(s32 p0, u8 *p1) {
    *(u32 *)p1 = *(u32 *)((u8 *)p0 + 0x148);
    *(u32 *)((u8 *)p1 + 0x4) = *(u32 *)((u8 *)p0 + 0x14c);
}

#pragma thumb reset
