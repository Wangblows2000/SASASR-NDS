/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiPointer_GetLayer(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x15c) + 0x8);
}

#pragma thumb reset
