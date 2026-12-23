/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilConfig_GetEdited();
s32 DWCUtilHeadline_Show();

void DWCUtilHeadline_ShowConnectionSettings(void) {
    s32 t0 = DWCUtilConfig_GetEdited();
    DWCUtilHeadline_Show((*(u8 *)(t0 + 0xf4) + 0x5));
}

#pragma thumb reset
