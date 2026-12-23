/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilRakuRakuDone_CheckTimer();
s32 DWCUtilRakuRakuDone_unk_02085d8c();

void DWCUtilRakuRakuDone_Main(void) {
    DWCUtilRakuRakuDone_CheckTimer();
    DWCUtilRakuRakuDone_unk_02085d8c();
}

#pragma thumb reset
