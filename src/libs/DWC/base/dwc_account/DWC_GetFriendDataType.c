/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_GetFlag_DataType();

void DWC_GetFriendDataType(void) {
    DWCi_Acc_GetFlag_DataType();
}

#pragma thumb reset
