/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_IsError();
s32 DWCi_SetError();
extern u8 sWork_dwc_gamestats2[];

void DWCi_Gamestats2SetError(void) {
    s32 t0 = DWCi_IsError();
    if (t0 == 0) {
        DWCi_SetError(6, 0xfffea048);
    }
    *(u32 *)sWork_dwc_gamestats2 = 1;
}

#pragma thumb reset
