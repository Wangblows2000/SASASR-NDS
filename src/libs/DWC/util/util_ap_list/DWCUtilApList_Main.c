/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilApList_HandleInput();
s32 DWCUtilApList_HandleScrollBar();
s32 DWCUtilApList_CheckResult();

void DWCUtilApList_Main(void) {
    DWCUtilApList_HandleInput();
    DWCUtilApList_HandleScrollBar();
    DWCUtilApList_CheckResult();
}

#pragma thumb reset
