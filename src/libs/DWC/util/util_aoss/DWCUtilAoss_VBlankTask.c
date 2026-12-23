/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilInput_Update();
s32 DWCUtilTask_Run();
s32 DWCUtilAoss_HandleInput();
s32 DWCUtilAoss_CheckResult();

void DWCUtilAoss_VBlankTask(void) {
    DWCUtilInput_Update();
    DWCUtilTask_Run(0);
    DWCUtilAoss_HandleInput();
    DWCUtilAoss_CheckResult();
}

#pragma thumb reset
