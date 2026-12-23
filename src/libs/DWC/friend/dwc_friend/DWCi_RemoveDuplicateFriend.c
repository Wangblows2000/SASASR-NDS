#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

s32 DWC_GetFriendDataType(u8 *);
s32 DWCi_GetProfileIDFromList(s32);
BOOL DWC_IsBuddyFriendData(u8 *);
void DWCi_DeleteFriendFromList(u8 *, s32, s32);

BOOL DWCi_RemoveDuplicateFriend(u8 *items, s32 n, s32 id) {
    s32 off = n * 12;
    s32 i;
    s32 r;
    if (DWC_GetFriendDataType(items + off) == 1) {
        return FALSE;
    }
    for (i = 0; i < n; i++) {
        r = DWCi_GetProfileIDFromList(i);
        if (r != 0 && r == id) {
            if (DWC_IsBuddyFriendData(items + off) && !DWC_IsBuddyFriendData(items + i * 12)) {
                DWCi_DeleteFriendFromList(items, i, n);
            } else {
                DWCi_DeleteFriendFromList(items, n, i);
            }
            sWork_dwc_friend.ctx->unk1D = 1;
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
