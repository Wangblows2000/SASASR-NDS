/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSpotScan_ac_spotscan[];
s32 DWC_Free();

void DWCi_SpotScan_Free(void) {
    s32 t0 = *(u32 *)((u8 *)sSpotScan_ac_spotscan + 0x4);
    if (t0 != 0) {
        DWC_Free(1, t0, 0);
        *(u32 *)((u8 *)sSpotScan_ac_spotscan + 0x4) = 0;
    }
    s32 t1 = *(u32 *)sSpotScan_ac_spotscan;
    if (t1 != 0) {
        DWC_Free(1, t1, 0);
        *(u32 *)sSpotScan_ac_spotscan = 0;
    }
}

#pragma thumb reset
