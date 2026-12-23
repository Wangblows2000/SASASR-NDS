/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_LoginIdToUserName();

void DWC_LoginIdToUserName(u8 *p0, s32 p1, s32 p2) {
    DWCi_Acc_LoginIdToUserName(p1, *(u32 *)((u8 *)p0 + 0x24), p2);
}

#pragma thumb reset
