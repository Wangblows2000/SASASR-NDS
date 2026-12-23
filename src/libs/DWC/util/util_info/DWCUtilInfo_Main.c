/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilInfo_HandleInput();
s32 DWCUtilInfo_unk_020802fc();
s32 DWCUtilInfo_CheckResult();

void DWCUtilInfo_Main(void) {
    DWCUtilInfo_HandleInput();
    DWCUtilInfo_unk_020802fc();
    DWCUtilInfo_CheckResult();
}

#pragma thumb reset
