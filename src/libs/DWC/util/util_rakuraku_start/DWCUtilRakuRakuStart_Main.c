/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_Sleep();
s32 DWCUtilRakuRakuStart_CheckProgress();
s32 DWCUtilRakuRakuStart_HandleInput();
s32 DWCUtilRakuRakuStart_unk_02085fc0();
s32 DWCUtilRakuRakuStart_CheckResult();

void DWCUtilRakuRakuStart_Main(void) {
    OS_Sleep(0xa);
    DWCUtilRakuRakuStart_CheckProgress();
    DWCUtilRakuRakuStart_HandleInput();
    DWCUtilRakuRakuStart_unk_02085fc0();
    DWCUtilRakuRakuStart_CheckResult();
}

#pragma thumb reset
