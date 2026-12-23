/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMoveFailed_HandleInput();
s32 DWCUtilMoveFailed_unk_020811e8();
s32 DWCUtilMoveFailed_CheckResult();

void DWCUtilMoveFailed_Main(void) {
    DWCUtilMoveFailed_HandleInput();
    DWCUtilMoveFailed_unk_020811e8();
    DWCUtilMoveFailed_CheckResult();
}

#pragma thumb reset
