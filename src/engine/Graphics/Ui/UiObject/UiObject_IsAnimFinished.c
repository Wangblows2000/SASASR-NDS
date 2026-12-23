/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiObject_IsAnimFinished(s32 p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1c) >> 0x1f) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
