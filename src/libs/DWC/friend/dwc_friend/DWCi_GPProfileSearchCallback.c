#include <nitro/types.h>
#include "w93/ctx43c.h"

typedef struct {
    u32 id;
    u8 pad4[0xa8];
} UnkEnt93_020902fc;

typedef struct {
    s32 result;             /* 0x0 */
    s32 count;              /* 0x4 */
    u32 status;             /* 0x8 */
    UnkEnt93_020902fc *ents; /* 0xc */
} UnkRes93_020902fc;

s32 DWC_GetFriendDataType(UnkItem93_0212043c *item);
BOOL DWCi_RemoveDuplicateFriend(UnkItem93_0212043c *items, s32 idx, u32 id);
void gpGetBuddyIndex(u32 a, u32 id, s32 *out);
BOOL DWCi_HandleGPError_dwc_friend(void);
void DWCi_GPSendBuddyRequest(u32 id);
void DWCi_Acc_SetBuddyRequestSent(UnkItem93_0212043c *item, u32 v);
void DWC_SetGsProfileId(UnkItem93_0212043c *item, u32 id);
void DWCi_SetBuddyFriendData(UnkItem93_0212043c *item);
void DWCi_Acc_SetReverseBuddy(UnkItem93_0212043c *item, u32 v);
BOOL DWCi_Acc_IsMutualBuddy(UnkItem93_0212043c *item);
void DWCi_Acc_SetWasMutualBuddy(UnkItem93_0212043c *item, u32 v);
void DWCi_CallBuddyFriendCallback(s32 idx);


#pragma thumb on
void DWCi_GPProfileSearchCallback(u32 a0, UnkRes93_020902fc *res, u8 idx)
{
    s32 i;
    s32 out;

    if (res->result == 0 && res->count != 0 && DWC_GetFriendDataType(&sWork_dwc_friend.ctx->items[idx]) != 0) {
        if (sWork_dwc_friend.ctx->unk0 != 1) {
            return;
        }
        for (i = 0; i < res->count; i++) {
            if (DWCi_RemoveDuplicateFriend(sWork_dwc_friend.ctx->items, idx, res->ents[i].id) != 0) {
                sWork_dwc_friend.ctx->unk1C++;
                sWork_dwc_friend.ctx->unk1E = 1;
                res->status = 0x601;
                return;
            }
        }
        for (i = 0; i < res->count; i++) {
            gpGetBuddyIndex(a0, res->ents[i].id, &out);
            DWCi_HandleGPError_dwc_friend();
            if (out == -1) {
                DWCi_GPSendBuddyRequest(res->ents[i].id);
                DWCi_Acc_SetBuddyRequestSent(&sWork_dwc_friend.ctx->items[idx], 1);
            } else {
                DWC_SetGsProfileId(&sWork_dwc_friend.ctx->items[idx], res->ents[0].id);
                DWCi_SetBuddyFriendData(&sWork_dwc_friend.ctx->items[idx]);
                DWCi_Acc_SetReverseBuddy(&sWork_dwc_friend.ctx->items[idx], 1);
                if (DWCi_Acc_IsMutualBuddy(&sWork_dwc_friend.ctx->items[idx]) != 0) {
                    DWCi_Acc_SetWasMutualBuddy(&sWork_dwc_friend.ctx->items[idx], 1);
                }
                DWCi_CallBuddyFriendCallback(idx);
                sWork_dwc_friend.ctx->unk1C++;
                sWork_dwc_friend.ctx->unk1E = 1;
                res->status = 0x601;
                sWork_dwc_friend.ctx->unk1D = 1;
                return;
            }
        }
        if (res->status != 0x600) {
            sWork_dwc_friend.ctx->unk1C++;
            sWork_dwc_friend.ctx->unk1E = 1;
        }
    } else if (res->result != 0) {
        if (DWCi_HandleGPError_dwc_friend() != 0) {
            return;
        }
    } else if (sWork_dwc_friend.ctx->unk0 == 1 || DWC_GetFriendDataType(&sWork_dwc_friend.ctx->items[idx]) == 0) {
        sWork_dwc_friend.ctx->unk1C++;
        sWork_dwc_friend.ctx->unk1E = 1;
    }
}
#pragma thumb reset
