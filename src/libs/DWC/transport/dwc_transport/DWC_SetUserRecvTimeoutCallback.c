/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTransWork_dwc_transport[];

s32 DWC_SetUserRecvTimeoutCallback(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)sTransWork_dwc_transport;
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x708) = p0;
    *(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x718) = p1;
    return 1;
}

#pragma thumb reset
