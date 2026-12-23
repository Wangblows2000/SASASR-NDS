#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

u32 DWCi_GetUserData(void);
s32 DWC_GetGsProfileId(u32, void *);

s32 DWCi_GetProfileIDFromList(s32 i) {
    u8 *items = sWork_dwc_friend.ctx->items;
    s32 r;
    if (items == 0) {
        return 0;
    }
    r = DWC_GetGsProfileId(DWCi_GetUserData(), items + i * 12);
    if (r != 0 && r != -1) {
        return r;
    }
    return 0;
}

#pragma thumb reset
