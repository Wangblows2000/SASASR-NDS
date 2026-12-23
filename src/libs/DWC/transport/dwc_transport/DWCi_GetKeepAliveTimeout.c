/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTransWork_dwc_transport[];

s32 DWCi_GetKeepAliveTimeout(void) {
    s32 t0 = *(u32 *)sTransWork_dwc_transport;
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x724);
    }
    return 0;
}

#pragma thumb reset
