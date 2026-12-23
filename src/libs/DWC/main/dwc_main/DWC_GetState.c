/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_main[];

s32 DWC_GetState(void) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_main + 0x4);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x24);
    }
    return 0;
}

#pragma thumb reset
