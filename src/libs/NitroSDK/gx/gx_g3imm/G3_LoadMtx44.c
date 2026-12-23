/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GX_SendFifo64B();

void G3_LoadMtx44(s32 p0) {
    *(volatile u32 *)0x4000400 = 0x16;
    GX_SendFifo64B(p0, 0x4000400, 0x16);
}

#pragma thumb reset
