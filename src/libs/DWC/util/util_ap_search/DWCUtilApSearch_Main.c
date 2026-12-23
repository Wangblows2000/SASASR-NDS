/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilApSearch_HandleInput();
s32 DWCUtilApSearch_unk_0208638c();
s32 DWCUtilApSearch_CheckResult();
s32 DWCUtilApSearch_CheckScan();

void DWCUtilApSearch_Main(void) {
    DWCUtilApSearch_HandleInput();
    DWCUtilApSearch_unk_0208638c();
    DWCUtilApSearch_CheckResult();
    DWCUtilApSearch_CheckScan();
}

#pragma thumb reset
