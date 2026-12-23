#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

BOOL DWCi_CheckLogin(void);
u32 DWCi_GetUserData(void);
s32 DWC_GetGsProfileId(u32, void *);
BOOL gpIsBuddy(u32, s32);
void gpDeleteBuddy(u32, s32);
void MI_CpuFill8(void *, u32, u32);

void DWC_DeleteBuddyFriendData(void *a0) {
    s32 id;
    if (sWork_dwc_friend.ctx && DWCi_CheckLogin() && DWCi_GetUserData()) {
        id = DWC_GetGsProfileId(DWCi_GetUserData(), a0);
        if (id != 0 && id != -1 && gpIsBuddy(sWork_dwc_friend.ctx->unk4, id)) {
            gpDeleteBuddy(sWork_dwc_friend.ctx->unk4, id);
        }
    }
    MI_CpuFill8(a0, 0, 12);
}

#pragma thumb reset
