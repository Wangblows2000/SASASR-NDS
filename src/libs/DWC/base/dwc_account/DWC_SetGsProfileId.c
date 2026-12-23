/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuFill8();
s32 DWCi_Acc_SetGsProfileId();
s32 DWCi_Acc_SetFlag_DataType();

void DWC_SetGsProfileId(s32 p0, s32 p1) {
    MI_CpuFill8(p0, 0, 0xc);
    DWCi_Acc_SetGsProfileId(p0, p1);
    DWCi_Acc_SetFlag_DataType(p0, 3);
}

#pragma thumb reset
