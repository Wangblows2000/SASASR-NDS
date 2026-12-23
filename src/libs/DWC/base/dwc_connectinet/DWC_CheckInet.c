/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sInet_dwc_connectinet[];
s32 DWC_GetInetStatus();

s32 DWC_CheckInet(void) {
    s32 t0 = *(u32 *)((u8 *)sInet_dwc_connectinet + 0x4);
    if (t0 == 0) {
        return 0;
    }
    if (*(u32 *)t0 != 0) {
        *(u16 *)((u8 *)t0 + 0x4) = 3;
        DWC_GetInetStatus(3, t0);
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)sInet_dwc_connectinet + 0x4) + 0x11) != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

#pragma thumb reset
