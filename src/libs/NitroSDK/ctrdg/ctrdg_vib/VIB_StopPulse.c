/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPulseEdgeContext_ctrdg_vib[];
s32 VIBi_PulseEdgeUpdate();

void VIB_StopPulse(void) {
    if (*(u32 *)((u8 *)sPulseEdgeContext_ctrdg_vib + 0x3c) != 0) {
        *(u32 *)((u8 *)sPulseEdgeContext_ctrdg_vib + 0x3c) = 0;
        VIBi_PulseEdgeUpdate(sPulseEdgeContext_ctrdg_vib, 0);
    }
}

#pragma thumb reset
