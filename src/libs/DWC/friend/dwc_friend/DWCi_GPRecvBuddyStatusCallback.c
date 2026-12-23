#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 type;
    char str[0x100];
    char str2[0x10c];
} UnkInfo_0208f754;
s32 DWCi_GetFriendListIndex(u32);
BOOL gpIsBuddy(u32, u32);
void gpDeleteBuddy(u32, u32);
void gpGetBuddyStatus(u32, u32, UnkInfo_0208f754 *);

void DWCi_GPRecvBuddyStatusCallback(u32 a0, u32 *a1) {
    UnkInfo_0208f754 info;
    s32 idx = DWCi_GetFriendListIndex(a1[0]);
    if (idx == -1) {
        if (gpIsBuddy(a0, a1[0])) {
            gpDeleteBuddy(a0, a1[0]);
        }
        return;
    }
    if (sWork_dwc_friend.ctx->unk34 == 0) {
        return;
    }
    gpGetBuddyStatus(a0, a1[2], &info);
    ((void (*)(s32, u8, char *, u32))sWork_dwc_friend.ctx->unk34)(idx, info.type, info.str2, sWork_dwc_friend.ctx->unk38);
}

#pragma thumb reset
