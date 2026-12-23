/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMoveDone_HandleInput();
s32 DWCUtilMoveDone_unk_02080af8();
s32 DWCUtilMoveDone_CheckResult();

void DWCUtilMoveDone_Main(void) {
    DWCUtilMoveDone_HandleInput();
    DWCUtilMoveDone_unk_02080af8();
    DWCUtilMoveDone_CheckResult();
}

#pragma thumb reset
