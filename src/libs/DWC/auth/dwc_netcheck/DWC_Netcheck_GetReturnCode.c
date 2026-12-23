/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNetcheck_dwc_netcheck[];

s32 DWC_Netcheck_GetReturnCode(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)sNetcheck_dwc_netcheck + 0x4) + 0x1004);
}

#pragma thumb reset
