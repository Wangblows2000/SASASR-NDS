/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilConnection_HandleInput();
s32 DWCUtilConnection_unk_020867a8();
s32 DWCUtilConnection_CheckResult();

void DWCUtilConnection_Main(void) {
    DWCUtilConnection_HandleInput();
    DWCUtilConnection_unk_020867a8();
    DWCUtilConnection_CheckResult();
}

#pragma thumb reset
