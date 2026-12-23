/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FX_InvAsync();
s32 FX_GetDivResult();

void FX_Inv(void) {
    FX_InvAsync();
    FX_GetDivResult();
}

#pragma thumb reset
