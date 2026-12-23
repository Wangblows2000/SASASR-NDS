/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_ghttp[];
s32 ghttpCleanup();
s32 DWCi_RemoveAllGHTTPRequests();

s32 DWC_ShutdownGHTTP(void) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_ghttp + 0x4);
    if (t0 <= 0) {
        return 1;
    }
    ghttpCleanup(t0);
    s32 t1 = (*(u32 *)((u8 *)sWork_dwc_ghttp + 0x4) - 0x1);
    *(u32 *)((u8 *)sWork_dwc_ghttp + 0x4) = t1;
    if (t1 == 0) {
        DWCi_RemoveAllGHTTPRequests(t1);
    }
    return 1;
}

#pragma thumb reset
