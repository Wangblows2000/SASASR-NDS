/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_gamestats2[];
s32 DWC_Free();
s32 DWCi_GsFree();
s32 DWC_ShutdownGHTTP();

void DWCi_Gamestats2Shutdown(void) {
    if (*(u32 *)((u8 *)sWork_dwc_gamestats2 + 0x4) != 0) {
        s32 t0 = *(u32 *)((u8 *)sWork_dwc_gamestats2 + 0x54);
        if (t0 != 0) {
            DWC_Free(8, t0, 0);
            *(u32 *)((u8 *)sWork_dwc_gamestats2 + 0x54) = 0;
        }
        s32 t1 = *(u32 *)((u8 *)sWork_dwc_gamestats2 + 0x60);
        s32 v2 = t1;
        if (t1 != 0) {
            DWCi_GsFree(v2);
            *(u32 *)((u8 *)sWork_dwc_gamestats2 + 0x64) = 0;
            *(u32 *)((u8 *)sWork_dwc_gamestats2 + 0x60) = 0;
            v2 = 0;
        }
        DWC_ShutdownGHTTP(v2);
        *(u32 *)sWork_dwc_gamestats2 = 2;
        *(u32 *)((u8 *)sWork_dwc_gamestats2 + 0x4) = 0;
    }
}

#pragma thumb reset
