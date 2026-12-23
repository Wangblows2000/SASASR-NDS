/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilUsbGuide_HandleInput();
s32 DWCUtilUsbGuide_unk_02087b50();
s32 DWCUtilUsbGuide_CheckResult();

void DWCUtilUsbGuide_Main(void) {
    DWCUtilUsbGuide_HandleInput();
    DWCUtilUsbGuide_unk_02087b50();
    DWCUtilUsbGuide_CheckResult();
}

#pragma thumb reset
