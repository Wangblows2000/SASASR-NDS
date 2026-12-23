#include <nitro/types.h>
#include "w93/ctx43c.h"

typedef struct {
    s32 result;     /* 0x00 */
    u32 id;         /* 0x04 */
    u8 pad8[0x86];
    char name[9];   /* 0x8e */
    char addr[4];   /* 0x97 */
} UnkRes93_02090494;

typedef struct {
    u8 pad0[0x24];
    u32 addr;       /* 0x24 */
} UnkSelf93_020909ac;

typedef struct {
    char addr[5];
    char name[0x17];
} UnkTmp93_02090494;

extern char data_0210ebb0[];

s32 DWC_GetFriendDataType(UnkItem93_0212043c *item);
UnkSelf93_020909ac *DWCi_GetUserData(void);
void DWC_LoginIdToUserName(UnkSelf93_020909ac *self, UnkItem93_0212043c *item, char *buf);
s32 strcmp(const char *a, const char *b);
BOOL DWCi_Acc_IsMutualBuddy(UnkItem93_0212043c *item);
void gpAuthBuddyRequest(u32 a, u32 id);
void DWC_SetGsProfileId(UnkItem93_0212043c *item, u32 id);
s32 OS_SNPrintf(char *buf, u32 size, const char *fmt, ...);
u32 DWC_GetGsProfileId(UnkSelf93_020909ac *self, UnkItem93_0212043c *item);
s32 memcmp(const void *a, const void *b, u32 n);
void DWCi_GPSendBuddyRequest(u32 id);
s32 DWCi_RemoveAllDuplicateFriends(UnkItem93_0212043c *items, s32 count, u32 id);
void DWCi_Acc_SetReverseBuddy(UnkItem93_0212043c *item, u32 v);
void DWCi_Acc_SetWasMutualBuddy(UnkItem93_0212043c *item, u32 v);
void DWCi_CallBuddyFriendCallback(s32 idx);
void gpDenyBuddyRequest(u32 a, u32 id);

#pragma thumb on
void DWCi_GPGetInfoCallback_RecvBuddyRequest(u32 a0, UnkRes93_02090494 *res)
{
    UnkTmp93_02090494 tmp;
    BOOL found = FALSE;
    BOOL flag = FALSE;
    s32 i;
    s32 n;
    u32 v;

    if (res->result != 0) {
        return;
    }
    for (i = 0; i < sWork_dwc_friend.ctx->count; i++) {
        if (DWC_GetFriendDataType(&sWork_dwc_friend.ctx->items[i]) == 1) {
            DWC_LoginIdToUserName(DWCi_GetUserData(), &sWork_dwc_friend.ctx->items[i], tmp.name);
            if (strcmp(tmp.name, res->name) == 0) {
                if (DWCi_Acc_IsMutualBuddy(&sWork_dwc_friend.ctx->items[i]) != 0) {
                    flag = TRUE;
                }
                gpAuthBuddyRequest(a0, res->id);
                DWC_SetGsProfileId(&sWork_dwc_friend.ctx->items[i], res->id);
                found = TRUE;
            }
        } else if (DWC_GetFriendDataType(&sWork_dwc_friend.ctx->items[i]) == 3 || DWC_GetFriendDataType(&sWork_dwc_friend.ctx->items[i]) == 2) {
            v = DWCi_GetUserData()->addr;
            OS_SNPrintf(tmp.addr, 5, data_0210ebb0, (u8)(v >> 24), (u8)(v >> 16), (u8)(v >> 8), (u8)v);
            if (res->id == DWC_GetGsProfileId(DWCi_GetUserData(), &sWork_dwc_friend.ctx->items[i]) && memcmp(tmp.addr, res->addr, 4) == 0) {
                if (DWCi_Acc_IsMutualBuddy(&sWork_dwc_friend.ctx->items[i]) != 0) {
                    flag = TRUE;
                }
                gpAuthBuddyRequest(a0, res->id);
                found = TRUE;
            }
        }
    }
    if (found) {
        DWCi_GPSendBuddyRequest(res->id);
        n = DWCi_RemoveAllDuplicateFriends(sWork_dwc_friend.ctx->items, sWork_dwc_friend.ctx->count, res->id);
        DWCi_Acc_SetReverseBuddy(&sWork_dwc_friend.ctx->items[n], 1);
        if (DWCi_Acc_IsMutualBuddy(&sWork_dwc_friend.ctx->items[n]) != 0) {
            DWCi_Acc_SetWasMutualBuddy(&sWork_dwc_friend.ctx->items[n], 1);
            if (!flag) {
                DWCi_CallBuddyFriendCallback(n);
                sWork_dwc_friend.ctx->unk1D = 1;
            }
        }
    } else {
        gpDenyBuddyRequest(a0, res->id);
    }
}
#pragma thumb reset
