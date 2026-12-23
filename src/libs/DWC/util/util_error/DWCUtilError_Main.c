/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilError_HandleInput();
s32 DWCUtilError_unk_02083dac();
s32 DWCUtilError_CheckResult();

void DWCUtilError_Main(void) {
    DWCUtilError_HandleInput();
    DWCUtilError_unk_02083dac();
    DWCUtilError_CheckResult();
}

#pragma thumb reset
