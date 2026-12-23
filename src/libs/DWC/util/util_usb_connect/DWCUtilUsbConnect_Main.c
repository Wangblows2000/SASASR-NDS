/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilUsbConnect_HandleInput();
s32 DWCUtilUsbConnect_unk_02087df4();
s32 DWCUtilUsbConnect_CheckResult();

void DWCUtilUsbConnect_Main(void) {
    DWCUtilUsbConnect_HandleInput();
    DWCUtilUsbConnect_unk_02087df4();
    DWCUtilUsbConnect_CheckResult();
}

#pragma thumb reset
