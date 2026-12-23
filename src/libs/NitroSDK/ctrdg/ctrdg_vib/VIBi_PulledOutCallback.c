/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 VIB_StopPulse();
extern u8 sPulseEdgeContext_ctrdg_vib[];

s32 VIBi_PulledOutCallback(void) {
    VIB_StopPulse();
    s32 t0 = *(u32 *)((u8 *)sPulseEdgeContext_ctrdg_vib + 0x48);
    if (t0 != 0) {
        ((s32 (*)())t0)(t0);
    }
    return 0;
}

#pragma thumb reset
