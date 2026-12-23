/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSpotScan_ac_spotscan[];

void DWCi_SpotScan_OnScanned(void) {
    *(u32 *)((u8 *)sSpotScan_ac_spotscan + 0x8) = 4;
}

#pragma thumb reset
