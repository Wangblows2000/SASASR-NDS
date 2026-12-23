/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMoveWarning_HandleInput();
s32 DWCUtilMoveWarning_unk_02080e38();
s32 DWCUtilMoveWarning_CheckResult();

void DWCUtilMoveWarning_Main(void) {
    DWCUtilMoveWarning_HandleInput();
    DWCUtilMoveWarning_unk_02080e38();
    DWCUtilMoveWarning_CheckResult();
}

#pragma thumb reset
