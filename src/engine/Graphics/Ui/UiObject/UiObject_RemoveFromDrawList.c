/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiDrawLayer_Remove();

void UiObject_RemoveFromDrawList(s32 p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1e) >> 0x1f) == 1) {
        UiDrawLayer_Remove(*(u32 *)((u8 *)p0 + 0xec), p0);
        *(u8 *)((u8 *)p0 + 0xce) = (*(u8 *)((u8 *)p0 + 0xce) & ~2);
    }
}

#pragma thumb reset
