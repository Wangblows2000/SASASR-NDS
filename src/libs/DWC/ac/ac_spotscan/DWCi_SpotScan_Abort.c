/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSpotScan_ac_spotscan[];

void DWCi_SpotScan_Abort(void) {
    if (*(u32 *)((u8 *)sSpotScan_ac_spotscan + 0x8) == 4) {
        *(u32 *)((u8 *)sSpotScan_ac_spotscan + 0x8) = 5;
    }
}

#pragma thumb reset
