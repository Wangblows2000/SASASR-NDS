/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sInitState_dwc_init[];

s32 DWCi_GetGameCode(void) {
    return *(u32 *)sInitState_dwc_init;
}

#pragma thumb reset
