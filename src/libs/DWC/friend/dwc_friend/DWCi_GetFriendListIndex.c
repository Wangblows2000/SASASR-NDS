#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

s32 DWCi_GetProfileIDFromList(s32);

s32 DWCi_GetFriendListIndex(s32 id) {
    s32 i;
    if (sWork_dwc_friend.ctx == 0 || id == 0) {
        return -1;
    }
    for (i = 0; i < sWork_dwc_friend.ctx->count; i++) {
        if (id == DWCi_GetProfileIDFromList(i)) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
