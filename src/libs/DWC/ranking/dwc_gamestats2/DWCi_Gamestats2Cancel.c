/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_gamestats2[];
s32 DWC_CancelGHTTPRequest();

void DWCi_Gamestats2Cancel(void) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_gamestats2 + 0x8);
    if (t0 >= 0) {
        DWC_CancelGHTTPRequest(t0);
    }
    *(u32 *)sWork_dwc_gamestats2 = 0;
}

#pragma thumb reset
