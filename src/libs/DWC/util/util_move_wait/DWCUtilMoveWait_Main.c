/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMoveWait_HandleInput();
s32 DWCUtilMoveWait_unk_020816b8();
s32 DWCUtilMoveWait_CheckResult();

void DWCUtilMoveWait_Main(void) {
    DWCUtilMoveWait_HandleInput();
    DWCUtilMoveWait_unk_020816b8();
    DWCUtilMoveWait_CheckResult();
}

#pragma thumb reset
