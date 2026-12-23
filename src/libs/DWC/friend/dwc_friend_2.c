#include <nitro/types.h>
#include "libs/DWC/friend/dwc_friend.h"
#include "game/Save/GameData.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/DWC/login/dwc_login.h"
#include "libs/GameSpy/gp/gp.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkTmp93_02090494 UnkTmp93_02090494;

struct UnkTmp93_02090494 {
    char addr[5];
    char name[0x17];
};

#pragma thumb on

s32 DWCi_HandleGPError_dwc_friend(s32 code) {
    s32 err;
    s32 sub;
    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 1:
        err = 9;
        sub = -1;
        break;
    case 2:
        err = 9;
        sub = -2;
        break;
    case 3:
        err = 6;
        sub = -10;
        break;
    case 4:
        err = 6;
        sub = -20;
        break;
    }
    DWCi_StopFriendProcess(err, sub - 71000);
    return code;
}

#pragma thumb reset

/* typed view of the context in include/w31/ctx43c.h (sWork_dwc_friend) */

#pragma thumb on
void DWCi_GPProfileSearchCallback(u32 a0, UnkRes93_020902fc *res, u8 idx)
{
    s32 i;
    s32 out;

    if (res->result == 0 && res->count != 0 && ((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[idx]) != 0) {
        if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->state != 1) {
            return;
        }
        for (i = 0; i < res->count; i++) {
            if (DWCi_RemoveDuplicateFriend((u8 *)(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList, idx, res->ents[i].id) != 0) {
                (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex++;
                (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateStep = 1;
                res->status = 0x601;
                return;
            }
        }
        for (i = 0; i < res->count; i++) {
            gpGetBuddyIndex((u8 **)a0, res->ents[i].id, &out);
            ((BOOL (*)(void))DWCi_HandleGPError_dwc_friend)();
            if (out == -1) {
                DWCi_GPSendBuddyRequest(res->ents[i].id);
                DWCi_Acc_SetBuddyRequestSent(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[idx], 1);
            } else {
                DWC_SetGsProfileId((s32)&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[idx], res->ents[0].id);
                DWCi_SetBuddyFriendData(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[idx]);
                DWCi_Acc_SetReverseBuddy(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[idx], 1);
                if (DWCi_Acc_IsMutualBuddy((s32)&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[idx]) != 0) {
                    DWCi_Acc_SetWasMutualBuddy(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[idx], 1);
                }
                DWCi_CallBuddyFriendCallback(idx);
                (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex++;
                (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateStep = 1;
                res->status = 0x601;
                (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->isListChanged = 1;
                return;
            }
        }
        if (res->status != 0x600) {
            (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex++;
            (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateStep = 1;
        }
    } else if (res->result != 0) {
        if (((BOOL (*)(void))DWCi_HandleGPError_dwc_friend)() != 0) {
            return;
        }
    } else if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->state == 1 || ((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[idx]) == 0) {
        (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex++;
        (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateStep = 1;
    }
}
#pragma thumb reset

/* typed view of the context in include/w31/ctx43c.h (sWork_dwc_friend) */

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
    for (i = 0; i < (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendListLen; i++) {
        if (((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i]) == 1) {
            DWC_LoginIdToUserName((u8 *)((FriendRoster * (*)(void))DWCi_GetUserData)(), (s32)&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i], (s32)tmp.name);
            if (((s32 (*)(const char *, const char *))strcmp)(tmp.name, res->name) == 0) {
                if (DWCi_Acc_IsMutualBuddy((s32)&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i]) != 0) {
                    flag = TRUE;
                }
                gpAuthBuddyRequest((u8 **)a0, res->id);
                DWC_SetGsProfileId((s32)&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i], res->id);
                found = TRUE;
            }
        } else if (((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i]) == 3 || ((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i]) == 2) {
            v = ((FriendRoster * (*)(void))DWCi_GetUserData)()->userData.gameCode;
            OS_SNPrintf(tmp.addr, 5, data_0210ebb0, (u8)(v >> 24), (u8)(v >> 16), (u8)(v >> 8), (u8)v);
            if (res->id == DWC_GetGsProfileId(((FriendRoster * (*)(void))DWCi_GetUserData)(), &(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i]) && ((s32 (*)(const void *, const void *, u32))memcmp)(tmp.addr, res->addr, 4) == 0) {
                if (DWCi_Acc_IsMutualBuddy((s32)&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i]) != 0) {
                    flag = TRUE;
                }
                gpAuthBuddyRequest((u8 **)a0, res->id);
                found = TRUE;
            }
        }
    }
    if (found) {
        DWCi_GPSendBuddyRequest(res->id);
        n = DWCi_RemoveAllDuplicateFriends((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList, (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendListLen, res->id);
        DWCi_Acc_SetReverseBuddy(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[n], 1);
        if (DWCi_Acc_IsMutualBuddy((s32)&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[n]) != 0) {
            DWCi_Acc_SetWasMutualBuddy(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[n], 1);
            if (!flag) {
                DWCi_CallBuddyFriendCallback(n);
                (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->isListChanged = 1;
            }
        }
    } else {
        ((void (*)(u32, u32))gpDenyBuddyRequest)(a0, res->id);
    }
}

#define ITEM(i) (&((DWCFriendData *)sWork_dwc_friend.ctx->items)[i])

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
        if (((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(ITEM(i)) == 1) {
            DWC_LoginIdToUserName((u8 *)DWCi_GetUserData(), (s32)ITEM(i), (s32)buf);
            if (strcmp(buf, m->name) == 0) {
                DWC_SetGsProfileId((s32)ITEM(i), m->f4);
                DWCi_SetBuddyFriendData(ITEM(i));
                changed = 1;
            }
        } else if (((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(ITEM(i)) == 3 || ((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(ITEM(i)) == 2) {
            if (m->f4 == DWC_GetGsProfileId((FriendRoster *)DWCi_GetUserData(), ITEM(i))) {
                if (DWC_IsBuddyFriendData((s32)ITEM(i)) == 1) {
                    keep = 1;
                } else {
                    DWC_SetGsProfileId((s32)ITEM(i), m->f4);
                    DWCi_SetBuddyFriendData(ITEM(i));
                    changed = 1;
                }
            }
        }
    }
    if (changed) {
        r = DWCi_RemoveAllDuplicateFriends((DWCFriendData *)sWork_dwc_friend.ctx->items, sWork_dwc_friend.ctx->count, m->f4);
        if (!keep) {
            DWCi_Acc_SetReverseBuddy(ITEM(r), 1);
            if (DWCi_Acc_IsMutualBuddy((s32)ITEM(r))) {
                DWCi_Acc_SetWasMutualBuddy(ITEM(r), 1);
            }
            DWCi_CallBuddyFriendCallback(r);
        }
        sWork_dwc_friend.ctx->unk1D = 1;
    }
}

s32 DWCi_GetPersState(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) + 0x20);
}

void DWCi_SetStatsClosing(void) {
    *(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0x10) = 1;
}

void DWCi_ClearStatsClosing(void) {
    *(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0x10) = 0;
}

void DWCi_GPGetReverseBuddiesListCallback(void *unused, UnkMsg_02090768 *m) {
    u32 off;
    int i;
    s32 j;
    if (!DWCi_IsUpdatingServers()) return;
    if (sWork_dwc_friend.ctx->unk5C != 0) {
        ((void (*)(u32, void *, u32))DWC_Free)(4, (void *)sWork_dwc_friend.ctx->unk5C, 0);
        sWork_dwc_friend.ctx->unk5C = 0;
    }
    if (m->f0 != 0) {
        DWCi_EndUpdateServers();
        return;
    }
    for (i = 0; i < sWork_dwc_friend.ctx->count; i++) {
        if (((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(ITEM(i)) == 3) {
            for (j = 0; j < m->count; j++) {
                if (m->recs[j].key == DWC_GetGsProfileId((FriendRoster *)DWCi_GetUserData(), ITEM(i))) {
                    if (((s32 (*)(DWCFriendData *))DWCi_Acc_IsReverseBuddy)(ITEM(i)) == 0) {
                        sWork_dwc_friend.ctx->unk1D = 1;
                        off = i * sizeof(DWCFriendData);
                        DWCi_Acc_SetReverseBuddy((DWCFriendData *)(sWork_dwc_friend.ctx->items + off), 1);
                        if (DWCi_Acc_IsMutualBuddy((s32)(sWork_dwc_friend.ctx->items + off))) DWCi_Acc_SetWasMutualBuddy(ITEM(i), 1);
                    }
                    break;
                }
            }
            if (j == m->count && ((s32 (*)(DWCFriendData *))DWCi_Acc_IsReverseBuddy)(ITEM(i)) == 1) {
                sWork_dwc_friend.ctx->unk1D = 1;
                DWCi_Acc_SetReverseBuddy(ITEM(i), 0);
            }
            if (DWCi_Acc_IsMutualBuddy((s32)ITEM(i))) DWCi_Acc_SetWasMutualBuddy(ITEM(i), 1);
        }
    }
    DWCi_EndUpdateServers();
}

#pragma thumb reset

