/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GX_SendFifo48B();

void G3_LoadMtx43(s32 p0) {
    *(volatile u32 *)0x4000400 = 0x17;
    GX_SendFifo48B(p0, 0x4000400, 0x17);
}

#pragma thumb reset
