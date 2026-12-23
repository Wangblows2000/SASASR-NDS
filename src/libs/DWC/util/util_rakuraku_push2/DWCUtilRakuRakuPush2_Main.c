/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_Sleep();
s32 DWCUtilRakuRakuPush2_CheckProgress();
s32 DWCUtilRakuRakuPush2_HandleInput();
s32 DWCUtilRakuRakuPush2_unk_02085b00();
s32 DWCUtilRakuRakuPush2_CheckResult();

void DWCUtilRakuRakuPush2_Main(void) {
    OS_Sleep(0xa);
    DWCUtilRakuRakuPush2_CheckProgress();
    DWCUtilRakuRakuPush2_HandleInput();
    DWCUtilRakuRakuPush2_unk_02085b00();
    DWCUtilRakuRakuPush2_CheckResult();
}

#pragma thumb reset
