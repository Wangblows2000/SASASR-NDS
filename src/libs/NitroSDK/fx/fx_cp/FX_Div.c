/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FX_DivAsync();
s32 FX_GetDivResult();

void FX_Div(void) {
    FX_DivAsync();
    FX_GetDivResult();
}

#pragma thumb reset
