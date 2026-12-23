/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_HandleGPError_dwc_main();

void DWCi_GPErrorCallback(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x4);
    if (t0 != 0x603) {
        if (t0 != 0x901) {
            if (t0 != 0xb01) {
                DWCi_HandleGPError_dwc_main(3, t0);
            }
        }
    }
}

#pragma thumb reset
