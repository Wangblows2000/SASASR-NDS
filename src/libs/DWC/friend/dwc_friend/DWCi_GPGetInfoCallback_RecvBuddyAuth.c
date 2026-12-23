#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

typedef struct {
    u8 b[12];
} UnkEnt_02090628;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x86];
    char name[1];   /* 0x8e */
} UnkMsg_02090628;

#define ITEM(i) (&((UnkEnt_02090628 *)sWork_dwc_friend.ctx->items)[i])

s32 DWC_GetFriendDataType(UnkEnt_02090628 *e);
void *DWCi_GetUserData(void);
void DWC_LoginIdToUserName(void *a, UnkEnt_02090628 *e, char *out);
s32 strcmp(const char *a, const char *b);
s32 DWC_GetGsProfileId(void *a, UnkEnt_02090628 *e);
s32 DWC_IsBuddyFriendData(UnkEnt_02090628 *e);
void DWC_SetGsProfileId(UnkEnt_02090628 *e, s32 k);
void DWCi_SetBuddyFriendData(UnkEnt_02090628 *e);
s32 DWCi_RemoveAllDuplicateFriends(UnkEnt_02090628 *tab, s32 n, s32 key);
void DWCi_Acc_SetReverseBuddy(UnkEnt_02090628 *e, u32 v);
BOOL DWCi_Acc_IsMutualBuddy(UnkEnt_02090628 *e);
void DWCi_Acc_SetWasMutualBuddy(UnkEnt_02090628 *e, u32 v);
void DWCi_CallBuddyFriendCallback(s32 i);

void DWCi_GPGetInfoCallback_RecvBuddyAuth(void *unused, UnkMsg_02090628 *m) {
    char buf[0x18];
    s32 changed = 0;
    s32 keep = 0;
    s32 i;
    s32 r;

    if (m->f0 != 0) {
        return;
    }
    for (i = 0; i < sWork_dwc_friend.ctx->count; i++) {
        if (DWC_GetFriendDataType(ITEM(i)) == 1) {
            DWC_LoginIdToUserName(DWCi_GetUserData(), ITEM(i), buf);
            if (strcmp(buf, m->name) == 0) {
                DWC_SetGsProfileId(ITEM(i), m->f4);
                DWCi_SetBuddyFriendData(ITEM(i));
                changed = 1;
            }
        } else if (DWC_GetFriendDataType(ITEM(i)) == 3 || DWC_GetFriendDataType(ITEM(i)) == 2) {
            if (m->f4 == DWC_GetGsProfileId(DWCi_GetUserData(), ITEM(i))) {
                if (DWC_IsBuddyFriendData(ITEM(i)) == 1) {
                    keep = 1;
                } else {
                    DWC_SetGsProfileId(ITEM(i), m->f4);
                    DWCi_SetBuddyFriendData(ITEM(i));
                    changed = 1;
                }
            }
        }
    }
    if (changed) {
        r = DWCi_RemoveAllDuplicateFriends((UnkEnt_02090628 *)sWork_dwc_friend.ctx->items, sWork_dwc_friend.ctx->count, m->f4);
        if (!keep) {
            DWCi_Acc_SetReverseBuddy(ITEM(r), 1);
            if (DWCi_Acc_IsMutualBuddy(ITEM(r))) {
                DWCi_Acc_SetWasMutualBuddy(ITEM(r), 1);
            }
            DWCi_CallBuddyFriendCallback(r);
        }
        sWork_dwc_friend.ctx->unk1D = 1;
    }
}

#pragma thumb reset
