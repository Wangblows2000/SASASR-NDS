/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sInitState_dwc_init[];

void DWCi_SetInitialized(s32 p0) {
    *(u32 *)((u8 *)sInitState_dwc_init + 0x4) = p0;
}

#pragma thumb reset
