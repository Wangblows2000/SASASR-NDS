#include <nitro/types.h>
#include "w93/ctx43c.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x210];
} UnkInfo93_0208fee0;

void gpGetNumBuddies(u32 **a, s32 *n);
void DWCi_HandleGPError_dwc_friend(void);
void gpGetBuddyStatus(u32 **a, s32 idx, UnkInfo93_0208fee0 *info);
u32 DWCi_GetProfileIDFromList(s32 idx);
BOOL DWC_IsBuddyFriendData(UnkItem93_0212043c *item);
void DWC_SetGsProfileId(UnkItem93_0212043c *item, u32 id);
void DWCi_SetBuddyFriendData(UnkItem93_0212043c *item);
BOOL DWCi_Acc_IsMutualBuddy(UnkItem93_0212043c *item);
void DWCi_Acc_SetWasMutualBuddy(UnkItem93_0212043c *item, u32 v);
void gpDeleteBuddy(u32 **a, u32 id);
BOOL DWCi_Acc_IsBuddyRequestSent(UnkItem93_0212043c *item);
BOOL DWCi_RemoveDuplicateFriend(UnkItem93_0212043c *items, u8 idx, u32 id);
void gpGetBuddyIndex(u32 **a, u32 id, s32 *out);
void DWCi_GPSendBuddyRequest(u32 id);
void DWCi_Acc_SetBuddyRequestSent(UnkItem93_0212043c *item, u32 v);
u32 DWCi_GetUserData(void);
s32 DWC_GetGsProfileId(u32 a, UnkItem93_0212043c *item);
void DWC_LoginIdToUserName(u32 a, UnkItem93_0212043c *item, u8 *buf);
void DWCi_GPProfileSearchCallback(void);
void gpProfileSearchA(u32 **a, u32 b, u32 c, u32 d, u32 e, u8 *buf, u32 g, u32 h, void (*cb)(void), u32 idx);

#pragma thumb on
void DWCi_UpdateFriendRequests(UnkItem93_0212043c *items, s32 count)
{
    UnkInfo93_0208fee0 info;
    u8 buf[0x18];
    s32 n;
    s32 k;
    s32 i;
    u32 id;

    if (sWork_dwc_friend.ctx->unk1E == 0) {
        gpGetNumBuddies(sWork_dwc_friend.ctx->unk4, &n);
        DWCi_HandleGPError_dwc_friend();
        for (k = 0; k < n; k++) {
            gpGetBuddyStatus(sWork_dwc_friend.ctx->unk4, k, &info);
            DWCi_HandleGPError_dwc_friend();
            for (i = 0; i < count; i++) {
                if (info.unk0 == DWCi_GetProfileIDFromList(i)) {
                    if (DWC_IsBuddyFriendData(&items[i]) == 0) {
                        DWC_SetGsProfileId(&items[i], info.unk0);
                        DWCi_SetBuddyFriendData(&items[i]);
                        if (DWCi_Acc_IsMutualBuddy(&sWork_dwc_friend.ctx->items[i]) != 0) {
                            DWCi_Acc_SetWasMutualBuddy(&sWork_dwc_friend.ctx->items[i], 1);
                        }
                        sWork_dwc_friend.ctx->unk1D = 1;
                    }
                    break;
                }
            }
            if (i == count) {
                gpDeleteBuddy(sWork_dwc_friend.ctx->unk4, info.unk0);
                DWCi_HandleGPError_dwc_friend();
                n--;
                k--;
            }
        }
        sWork_dwc_friend.ctx->unk1E = 1;
    }
    for (; sWork_dwc_friend.ctx->unk1C < count; sWork_dwc_friend.ctx->unk1C++) {
        if (DWCi_Acc_IsBuddyRequestSent(&items[sWork_dwc_friend.ctx->unk1C]) != 0) {
            continue;
        }
        id = DWCi_GetProfileIDFromList(sWork_dwc_friend.ctx->unk1C);
        if (id != 0) {
            if (DWCi_RemoveDuplicateFriend(items, sWork_dwc_friend.ctx->unk1C, id) == 0) {
                gpGetBuddyIndex(sWork_dwc_friend.ctx->unk4, id, &k);
                DWCi_HandleGPError_dwc_friend();
                if (k == -1) {
                    DWCi_GPSendBuddyRequest(id);
                    DWCi_Acc_SetBuddyRequestSent(&items[sWork_dwc_friend.ctx->unk1C], 1);
                }
            }
        } else if (DWC_GetGsProfileId(DWCi_GetUserData(), &items[sWork_dwc_friend.ctx->unk1C]) == -1) {
            DWC_LoginIdToUserName(DWCi_GetUserData(), &items[sWork_dwc_friend.ctx->unk1C], buf);
            gpProfileSearchA(sWork_dwc_friend.ctx->unk4, 0, 0, 0, 0, buf, 0, 0, DWCi_GPProfileSearchCallback, sWork_dwc_friend.ctx->unk1C);
            sWork_dwc_friend.ctx->unk1E = 2;
            return;
        }
    }
}
#pragma thumb reset
