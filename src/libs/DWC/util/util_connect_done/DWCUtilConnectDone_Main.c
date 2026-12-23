/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilConnectDone_CheckTimer();
s32 DWCUtilConnectDone_unk_020875f0();

void DWCUtilConnectDone_Main(void) {
    DWCUtilConnectDone_CheckTimer();
    DWCUtilConnectDone_unk_020875f0();
}

#pragma thumb reset
