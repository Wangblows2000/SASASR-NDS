/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GX_SendFifo128B();

void G3_Shininess(s32 p0) {
    *(volatile u32 *)0x4000400 = 0x34;
    GX_SendFifo128B(p0, 0x4000400, 0x34);
}

#pragma thumb reset
