/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_Acc_CheckFriendKey();

void DWC_CheckFriendKey(u8 *p0, s32 p1, s32 p2) {
    DWC_Acc_CheckFriendKey(p1, p2, *(u32 *)((u8 *)p0 + 0x24), 1);
}

#pragma thumb reset
