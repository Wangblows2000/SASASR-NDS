/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSpotScan_ac_spotscan[];

void DWCi_SpotScan_OnEnded(void) {
    *(u32 *)((u8 *)sSpotScan_ac_spotscan + 0x8) = 9;
}

#pragma thumb reset
