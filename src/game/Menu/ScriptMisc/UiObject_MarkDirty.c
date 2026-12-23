/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiObject_MarkDirty(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xce) = (0x10 | *(u8 *)((u8 *)p0 + 0xce));
}

#pragma thumb reset
