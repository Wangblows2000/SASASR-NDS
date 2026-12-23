#include <nitro/types.h>
#include "w93/ctx43c.h"

BOOL DWCi_IsError(void);
BOOL DWCi_GPProcess(void);
BOOL DWCi_GetPersState(void);
BOOL IsStatsConnected(void);
void PersistThink(void);
void CloseStatsConnection(void);
void DWCi_UpdateFriendRequests(UnkItem93_0212043c *items, s32 count);
s32 DWC_GetFriendDataType(UnkItem93_0212043c *item);
void DWCi_EndUpdateServers(void);
void *DWC_Alloc(u32 heap, u32 size);
void DWCi_StopFriendProcess(s32 code, s32 err);
u32 DWCi_GetUserData(void);
u32 DWC_GetGsProfileId(u32 a, UnkItem93_0212043c *item);
void DWCi_GPGetReverseBuddiesListCallback(void);
void gpGetReverseBuddiesList(u32 **a, u32 *ids, s32 n, u32 d, void (*cb)(void), u32 e);
BOOL DWCi_HandleGPError_dwc_friend(void);

#pragma thumb on
void DWCi_FriendProcess(void)
{
    s32 cnt;
    s32 i;
    s32 j;
    UnkCtx93_0212043c *c;

    if (sWork_dwc_friend.ctx == 0 || DWCi_IsError() != 0) {
        return;
    }
    if (sWork_dwc_friend.ctx->items == 0) {
        if (sWork_dwc_friend.ctx->unk4 != 0 && *sWork_dwc_friend.ctx->unk4 != 0) {
            DWCi_GPProcess();
        }
        return;
    }
    if (DWCi_GetPersState() != 0 || IsStatsConnected() != 0) {
        sWork_dwc_friend.unk4 = 1;
        sWork_dwc_friend.unk0 = 0;
        PersistThink();
        sWork_dwc_friend.unk4 = 0;
        if (sWork_dwc_friend.unk0 == 1) {
            sWork_dwc_friend.unk0 = 0;
            CloseStatsConnection();
        }
    }
    if (sWork_dwc_friend.ctx->unk4 != 0 && *sWork_dwc_friend.ctx->unk4 != 0) {
        if (DWCi_GPProcess() != 0) {
            return;
        }
        if (sWork_dwc_friend.ctx->unk0 == 0) {
            return;
        }
        if (sWork_dwc_friend.ctx->items != 0 && sWork_dwc_friend.ctx->unk1E != 3 && sWork_dwc_friend.ctx->unk8 > 7) {
            if (sWork_dwc_friend.ctx->unk1E <= 1) {
                DWCi_UpdateFriendRequests(sWork_dwc_friend.ctx->items, sWork_dwc_friend.ctx->count);
            }
            if (sWork_dwc_friend.ctx->unk1C >= sWork_dwc_friend.ctx->count) {
                sWork_dwc_friend.ctx->unk1E = 3;
                sWork_dwc_friend.ctx->unk1F++;
            }
        }
    }
    if (sWork_dwc_friend.ctx->unk1F < 2) {
        return;
    }
    if (sWork_dwc_friend.ctx->unk4 != 0 && *sWork_dwc_friend.ctx->unk4 != 0) {
        cnt = 0;
        j = 0;
        for (i = 0; i < sWork_dwc_friend.ctx->count; i++) {
            if (DWC_GetFriendDataType(&sWork_dwc_friend.ctx->items[i]) == 3) {
                cnt++;
            }
        }
        if (cnt == 0) {
            sWork_dwc_friend.ctx->unk1F = 0;
            DWCi_EndUpdateServers();
            return;
        }
        sWork_dwc_friend.ctx->unk5C = DWC_Alloc(4, cnt * 4);
        if (sWork_dwc_friend.ctx->unk5C == 0) {
            DWCi_StopFriendProcess(9, -0x11171);
            return;
        }
        for (i = 0; i < sWork_dwc_friend.ctx->count; i++) {
            if (DWC_GetFriendDataType(&sWork_dwc_friend.ctx->items[i]) == 3) {
                sWork_dwc_friend.ctx->unk5C[j] = DWC_GetGsProfileId(DWCi_GetUserData(), &sWork_dwc_friend.ctx->items[i]);
                j++;
            }
        }
        c = *(UnkCtx93_0212043c * volatile *)&sWork_dwc_friend.ctx;
        gpGetReverseBuddiesList(c->unk4, c->unk5C, cnt, 0, DWCi_GPGetReverseBuddiesListCallback, 0);
        if (DWCi_HandleGPError_dwc_friend() != 0) {
            return;
        }
    }
    sWork_dwc_friend.ctx->unk1F = 0;
}
#pragma thumb reset
