/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DC_FlushRange();
s32 CTRDG_SendToARM7();

void VIBi_PulseEdgeUpdate(u8 *p0) {
    DC_FlushRange(p0, 0x4c);
    if (*(u32 *)((u8 *)p0 + 0x3c) == 1) {
        CTRDG_SendToARM7(p0);
        return;
    }
    CTRDG_SendToARM7(0);
}

#pragma thumb reset
