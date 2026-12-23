/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G3X_Reset();

void Display_BeginFrame(u8 *p0) {
    G3X_Reset();
    *(u32 *)((u8 *)p0 + 0x4) = 0x14;
}

#pragma thumb reset
