/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuFill8();
s32 DWCi_Acc_SetFriendKey();
s32 DWCi_Acc_SetFlag_DataType();

void DWC_CreateFriendKeyToken(s32 p0, s32 p1, s32 p2) {
    MI_CpuFill8(p0, 0, 0xc);
    DWCi_Acc_SetFriendKey(p0, p1, p2);
    DWCi_Acc_SetFlag_DataType(p0, 2);
}

#pragma thumb reset
