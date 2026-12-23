/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilErase_HandleInput();
s32 DWCUtilErase_unk_0207fd98();
s32 DWCUtilErase_CheckResult();

void DWCUtilErase_Main(void) {
    DWCUtilErase_HandleInput();
    DWCUtilErase_unk_0207fd98();
    DWCUtilErase_CheckResult();
}

#pragma thumb reset
