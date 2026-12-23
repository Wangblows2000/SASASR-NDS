/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_friend[];

void DWCi_ClearStatsClosing(void) {
    *(u32 *)((u8 *)sWork_dwc_friend + 0x10) = 0;
}

#pragma thumb reset
