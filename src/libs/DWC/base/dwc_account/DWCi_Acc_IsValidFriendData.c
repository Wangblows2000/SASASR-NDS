/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_IsValidFriendData();

void DWCi_Acc_IsValidFriendData(void) {
    DWC_IsValidFriendData();
}

#pragma thumb reset
