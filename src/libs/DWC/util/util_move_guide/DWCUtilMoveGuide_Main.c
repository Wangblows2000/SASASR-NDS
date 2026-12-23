/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMoveGuide_HandleInput();
s32 DWCUtilMoveGuide_unk_02080c6c();
s32 DWCUtilMoveGuide_CheckResult();

void DWCUtilMoveGuide_Main(void) {
    DWCUtilMoveGuide_HandleInput();
    DWCUtilMoveGuide_unk_02080c6c();
    DWCUtilMoveGuide_CheckResult();
}

#pragma thumb reset
