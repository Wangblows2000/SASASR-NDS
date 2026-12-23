/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilInput_UpdateKeys();
s32 DWCUtilInput_UpdateTouch();

void DWCUtilInput_Update(void) {
    DWCUtilInput_UpdateKeys();
    DWCUtilInput_UpdateTouch();
}

#pragma thumb reset
