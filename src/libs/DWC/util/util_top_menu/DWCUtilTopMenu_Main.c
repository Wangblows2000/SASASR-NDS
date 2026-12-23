/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilTopMenu_HandleInput();
s32 DWCUtilTopMenu_unk_0207faf0();
s32 DWCUtilTopMenu_CheckResult();

void DWCUtilTopMenu_Main(void) {
    DWCUtilTopMenu_HandleInput();
    DWCUtilTopMenu_unk_0207faf0();
    DWCUtilTopMenu_CheckResult();
}

#pragma thumb reset
