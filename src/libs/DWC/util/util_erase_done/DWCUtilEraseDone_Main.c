/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilEraseDone_HandleInput();
s32 DWCUtilEraseDone_unk_02080004();
s32 DWCUtilEraseDone_CheckResult();

void DWCUtilEraseDone_Main(void) {
    DWCUtilEraseDone_HandleInput();
    DWCUtilEraseDone_unk_02080004();
    DWCUtilEraseDone_CheckResult();
}

#pragma thumb reset
