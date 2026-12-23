/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilSelectMethod_HandleInput();
s32 DWCUtilSelectMethod_unk_02087018();
s32 DWCUtilSelectMethod_CheckResult();

void DWCUtilSelectMethod_Main(void) {
    DWCUtilSelectMethod_HandleInput();
    DWCUtilSelectMethod_unk_02087018();
    DWCUtilSelectMethod_CheckResult();
}

#pragma thumb reset
