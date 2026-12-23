/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_Sleep();
s32 DWCUtilRakuRakuPush1_CheckProgress();
s32 DWCUtilRakuRakuPush1_HandleInput();
s32 DWCUtilRakuRakuPush1_unk_02085824();
s32 DWCUtilRakuRakuPush1_CheckResult();

void DWCUtilRakuRakuPush1_Main(void) {
    OS_Sleep(0xa);
    DWCUtilRakuRakuPush1_CheckProgress();
    DWCUtilRakuRakuPush1_HandleInput();
    DWCUtilRakuRakuPush1_unk_02085824();
    DWCUtilRakuRakuPush1_CheckResult();
}

#pragma thumb reset
