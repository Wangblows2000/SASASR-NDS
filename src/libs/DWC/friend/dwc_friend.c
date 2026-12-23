#include <nitro/types.h>
#include "libs/DWC/friend/dwc_friend.h"
#include "game/Save/GameData.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/base/dwc_base64.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/DWC/common/dwc_common.h"
#include "libs/DWC/login/dwc_login.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/GameSpy/gp/gp.h"
#include "libs/GameSpy/gstats/gstats.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct UnkInfo_0208f754 UnkInfo_0208f754;
typedef struct UnkStruct_0212043c_DWCi_GPProcess UnkStruct_0212043c_DWCi_GPProcess;
typedef struct UnkStruct_0212043c_DWCi_InitGPProcessCount UnkStruct_0212043c_DWCi_InitGPProcessCount;
typedef struct UnkStruct_0212043c_DWCi_IsUpdatingServers UnkStruct_0212043c_DWCi_IsUpdatingServers;
typedef struct UnkStruct_0212043c_DWCi_RemoveAllDuplicateFriends UnkStruct_0212043c_DWCi_RemoveAllDuplicateFriends;
typedef struct UnkStruct_0212043c_DWCi_StopFriendProcess UnkStruct_0212043c_DWCi_StopFriendProcess;
typedef struct UnkStruct_0212043c_DWCi_UpdateServersAsync UnkStruct_0212043c_DWCi_UpdateServersAsync;
typedef struct UnkSub_0209014c UnkSub_0209014c;

struct UnkInfo_0208f754 {
    u32 unk0;
    u32 type;
    char str[0x100];
    char str2[0x10c];
};

struct UnkStruct_0212043c_DWCi_GPProcess {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    DWCFriendControl *ctx; /* 0x0c */
};

struct UnkStruct_0212043c_DWCi_InitGPProcessCount {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    DWCFriendControl *ctx; /* 0x0c */
};

struct UnkStruct_0212043c_DWCi_IsUpdatingServers { u8 pad0[0xc]; s32 *state; };

struct UnkSub_0209014c {
    u8 pad[0x18];
    DWCFriendData *f18;
    u8 pad1c;
    u8 f1d;
};

struct UnkStruct_0212043c_DWCi_RemoveAllDuplicateFriends {
    u8 pad[0xc];
    UnkSub_0209014c *fc;
};

struct UnkStruct_0212043c_DWCi_StopFriendProcess {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    DWCFriendControl *ctx; /* 0x0c */
};

struct UnkStruct_0212043c_DWCi_UpdateServersAsync {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    DWCFriendControl *ctx; /* 0x0c */
};

#pragma thumb on

void DWC_GetFriendStatus(s32 p0, s32 p1) {
    DWC_GetFriendStatusSC(p0, 0, 0, (char *)p1);
}

u8 DWC_GetFriendStatusSC(u32 a0, u8 *o1, u8 *o2, char *o3) {
    UnkInfo_0208f754 info;
    char tmp[4];
    u8 r;
    if (DWCi_GetFriendBuddyStatus(a0, &info)) {
        if (info.type == 6) {
            if (o1) {
                if (DWC_GetCommonValueString(data_0210eba4, tmp, info.str, '/') > 0) {
                    *o1 = strtoul(tmp, 0, 10);
                } else {
                    *o1 = 0;
                }
            }
            if (o2) {
                if (DWC_GetCommonValueString(data_0210eba8, tmp, info.str, '/') > 0) {
                    *o2 = strtoul(tmp, 0, 10);
                } else {
                    *o2 = 0;
                }
            }
        } else {
            if (o1) {
                *o1 = 0;
            }
            if (o2) {
                *o2 = 0;
            }
        }
        if (o3) {
            strcpy(o3, info.str2);
        }
        r = info.type;
        if (DWCi_IsBuddyStatusLocked((u8 *)&info)) {
            r = 2;
        }
        return r;
    }
    if (o1) {
        *o1 = 0;
    }
    if (o2) {
        *o2 = 0;
    }
    return 0;
}

void DWC_GetFriendStatusData(s32 p0, s32 p1, s32 p2) {
    DWC_GetFriendStatusDataSC(p0, 0, 0, p1, (s32 *)p2);
}

u8 DWC_GetFriendStatusDataSC(u32 a0, u8 *a1, u8 *a2, u32 a3, s32 *out) {
    char buf[0x100];
    u8 r = DWC_GetFriendStatusSC(a0, a1, a2, buf);
    if (r == 0) {
        *out = -1;
        return r;
    }
    *out = DWC_Base64Decode(buf, strlen(buf), 0, 0);
    if (a3 == 0 || *out == -1) {
        return r;
    }
    DWC_Base64Decode(buf, strlen(buf), (u8 *)a3, *out);
    return r;
}

BOOL DWC_SetOwnStatusData(u32 a0, u32 a1) {
    char buf[0x100];
    s32 n;
    BOOL r;
    if (sWork_dwc_friend.ctx == 0 || !DWCi_CheckLogin()) {
        return FALSE;
    }
    n = DWC_Base64Encode((const u8 *)a0, a1, buf, 0xff);
    if (n == -1) {
        return FALSE;
    }
    r = FALSE;
    buf[n] = 0;
    if (DWCi_SetGPStatus(-1, 0, buf) == 0) {
        r = TRUE;
    }
    return r;
}

s32 DWC_CanChangeFriendList(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc);
    if (t0 != 0) {
        if ((u32)((u32)((*(u8 *)((u8 *)t0 + 0x1e) + 0xff) << 0x18) >> 0x18) <= (u32)1) {
            return 0;
        }
    }
    return 1;
}

void DWC_DeleteBuddyFriendData(void *a0) {
    s32 id;
    if (sWork_dwc_friend.ctx && DWCi_CheckLogin() && DWCi_GetUserData()) {
        id = DWC_GetGsProfileId((FriendRoster *)DWCi_GetUserData(), a0);
        if (id != 0 && id != -1 && gpIsBuddy((u8 **)sWork_dwc_friend.ctx->unk4, id)) {
            gpDeleteBuddy((u8 **)sWork_dwc_friend.ctx->unk4, id);
        }
    }
    MI_CpuFill8(a0, 0, 12);
}

s32 DWC_SetBuddyFriendCallback(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc);
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x44) = p0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) + 0x48) = p1;
    return 1;
}

void DWCi_FriendInit(UnkCtx_0212043c *ctx, u32 a1, u32 a2, u8 *items, s32 count) {
    UnkCtx_0212043c *p;
    s32 i;
    sWork_dwc_friend.ctx = ctx;
    ctx->unk0 = 0;
    sWork_dwc_friend.ctx->unk4 = a1;
    sWork_dwc_friend.ctx->unk8 = 0;
    p = sWork_dwc_friend.ctx;
    p->unkC = 0;
    p->unk10 = 0;
    p->count = count;
    sWork_dwc_friend.ctx->items = items;
    sWork_dwc_friend.ctx->unk1C = 0;
    sWork_dwc_friend.ctx->unk1D = 0;
    sWork_dwc_friend.ctx->unk1E = 0;
    sWork_dwc_friend.ctx->unk1F = 0;
    sWork_dwc_friend.ctx->unk20 = 0;
    sWork_dwc_friend.ctx->unk24 = 0;
    sWork_dwc_friend.ctx->unk28 = a2;
    sWork_dwc_friend.ctx->unk2C = 0;
    sWork_dwc_friend.ctx->unk30 = 0;
    sWork_dwc_friend.ctx->unk34 = 0;
    sWork_dwc_friend.ctx->unk38 = 0;
    sWork_dwc_friend.ctx->unk3C = 0;
    sWork_dwc_friend.ctx->unk40 = 0;
    sWork_dwc_friend.ctx->unk44 = 0;
    sWork_dwc_friend.ctx->unk48 = 0;
    sWork_dwc_friend.ctx->unk4C = 0;
    sWork_dwc_friend.ctx->unk50 = 0;
    sWork_dwc_friend.ctx->unk54 = 0;
    sWork_dwc_friend.ctx->unk58 = 0;
    sWork_dwc_friend.ctx->unk5C = 0;
    for (i = 0; i < count; i++) {
        DWCi_Acc_SetBuddyRequestSent(sWork_dwc_friend.ctx->items + i * 12, 0);
    }
}

#pragma thumb reset

/* typed view of the context in include/w31/ctx43c.h (sWork_dwc_friend) */

#pragma thumb on
void DWCi_FriendProcess(void)
{
    s32 cnt;
    s32 i;
    s32 j;
    DWCFriendControl *c;

    if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx == 0 || DWCi_IsError() != 0) {
        return;
    }
    if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList == 0) {
        if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpConnection != 0 && *(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpConnection != 0) {
            DWCi_GPProcess();
        }
        return;
    }
    if (DWCi_GetPersState() != 0 || IsStatsConnected() != 0) {
        (*(UnkStruct93_0212043c *)&sWork_dwc_friend).unk4 = 1;
        (*(UnkStruct93_0212043c *)&sWork_dwc_friend).unk0 = 0;
        PersistThink();
        (*(UnkStruct93_0212043c *)&sWork_dwc_friend).unk4 = 0;
        if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).unk0 == 1) {
            (*(UnkStruct93_0212043c *)&sWork_dwc_friend).unk0 = 0;
            CloseStatsConnection();
        }
    }
    if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpConnection != 0 && *(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpConnection != 0) {
        if (DWCi_GPProcess() != 0) {
            return;
        }
        if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->state == 0) {
            return;
        }
        if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList != 0 && (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateStep != 3 && (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpProcessCount > 7) {
            if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateStep <= 1) {
                DWCi_UpdateFriendRequests((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList, (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendListLen);
            }
            if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex >= (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendListLen) {
                (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateStep = 3;
                (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateLevel++;
            }
        }
    }
    if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateLevel < 2) {
        return;
    }
    if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpConnection != 0 && *(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpConnection != 0) {
        cnt = 0;
        j = 0;
        for (i = 0; i < (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendListLen; i++) {
            if (((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i]) == 3) {
                cnt++;
            }
        }
        if (cnt == 0) {
            (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateLevel = 0;
            DWCi_EndUpdateServers();
            return;
        }
        (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->profileList = ((void * (*)(u32, u32))DWC_Alloc)(4, cnt * 4);
        if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->profileList == 0) {
            DWCi_StopFriendProcess(9, -0x11171);
            return;
        }
        for (i = 0; i < (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendListLen; i++) {
            if (((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i]) == 3) {
                (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->profileList[j] = DWC_GetGsProfileId((FriendRoster *)DWCi_GetUserData(), &(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i]);
                j++;
            }
        }
        c = *(DWCFriendControl * volatile *)&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx;
        ((void (*)(u32 **, u32 *, s32, u32, void (*)(void), u32))gpGetReverseBuddiesList)((u32 **)c->gpConnection, c->profileList, cnt, 0, ((void (*)(void))DWCi_GPGetReverseBuddiesListCallback), 0);
        if (((BOOL (*)(void))DWCi_HandleGPError_dwc_friend)() != 0) {
            return;
        }
    }
    (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateLevel = 0;
}

BOOL DWCi_IsUpdatingServers(void) {
    BOOL ret = FALSE;
    if ((*(UnkStruct_0212043c_DWCi_IsUpdatingServers *)&sWork_dwc_friend).state != 0 && *(*(UnkStruct_0212043c_DWCi_IsUpdatingServers *)&sWork_dwc_friend).state == 1) {
        ret = TRUE;
    }
    return ret;
}

void DWCi_UpdateServersAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->updateCallback = (DWCUpdateServersCallback)a2;
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->updateParam = (void *)a3;
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->statusCallback = (DWCFriendStatusCallback)s0;
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->statusParam = (void *)s1;
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->deleteCallback = (DWCDeleteFriendListCallback)s2;
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->deleteParam = (void *)s3;
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->isListChanged = 0;
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->updateStep = 0;
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->updateLevel = 0;
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->updateIndex = 0;
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->state = 1;
    if ((*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->friendList == 0) {
        (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->updateLevel++;
    }
    (*(UnkStruct_0212043c_DWCi_UpdateServersAsync *)&sWork_dwc_friend).ctx->updateLevel++;
}

void DWCi_StopFriendProcess(s32 err, s32 code) {
    if ((*(UnkStruct_0212043c_DWCi_StopFriendProcess *)&sWork_dwc_friend).ctx == 0 || err == 0) {
        return;
    }
    DWCi_SetError(err, code);
    if (DWCi_IsUpdatingServers()) {
        if ((*(UnkStruct_0212043c_DWCi_StopFriendProcess *)&sWork_dwc_friend).ctx->profileList) {
            ((void (*)(u32, u32, u32))DWC_Free)(4, (u32)(*(UnkStruct_0212043c_DWCi_StopFriendProcess *)&sWork_dwc_friend).ctx->profileList, 0);
            (*(UnkStruct_0212043c_DWCi_StopFriendProcess *)&sWork_dwc_friend).ctx->profileList = 0;
        }
        ((void (*)(s32, u8, u32))(*(UnkStruct_0212043c_DWCi_StopFriendProcess *)&sWork_dwc_friend).ctx->updateCallback)(err, (*(UnkStruct_0212043c_DWCi_StopFriendProcess *)&sWork_dwc_friend).ctx->isListChanged, (u32)(*(UnkStruct_0212043c_DWCi_StopFriendProcess *)&sWork_dwc_friend).ctx->updateParam);
    }
    DWCi_CloseFriendProcess();
}

void DWCi_GPRecvBuddyRequestCallback(s32 p0, u8 *p1) {
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) + 0x18) != 0) {
        gpGetInfo((u8 **)p0, *(u32 *)p1, 0, 0, (Cb_020a31b0)(u32)DWCi_GPGetInfoCallback_RecvBuddyRequest, 0);
    }
}

s32 DWCi_GPRecvBuddyAuthCallback(s32 p0, u8 *p1) {
    gpGetInfo((u8 **)p0, *(u32 *)p1, 0, 0, (Cb_020a31b0)(u32)DWCi_GPGetInfoCallback_RecvBuddyAuth, 0);
    return 1;
}

void DWCi_GPRecvBuddyStatusCallback(u32 a0, u32 *a1) {
    UnkInfo_0208f754 info;
    s32 idx = DWCi_GetFriendListIndex(a1[0]);
    if (idx == -1) {
        if (gpIsBuddy((u8 **)a0, a1[0])) {
            gpDeleteBuddy((u8 **)a0, a1[0]);
        }
        return;
    }
    if (sWork_dwc_friend.ctx->unk34 == 0) {
        return;
    }
    gpGetBuddyStatus((u8 **)a0, a1[2], (GPBuddyStatus *)&info);
    ((void (*)(s32, u8, char *, u32))sWork_dwc_friend.ctx->unk34)(idx, info.type, info.str2, sWork_dwc_friend.ctx->unk38);
}

s32 DWCi_GetFriendListLen(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x14);
    }
    return 0;
}

s32 DWCi_GetProfileIDFromList(s32 i) {
    u8 *items = sWork_dwc_friend.ctx->items;
    s32 r;
    if (items == 0) {
        return 0;
    }
    r = DWC_GetGsProfileId((FriendRoster *)DWCi_GetUserData(), items + i * 12);
    if (r != 0 && r != -1) {
        return r;
    }
    return 0;
}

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

void DWCi_InitGPProcessCount(void) {
    if ((*(UnkStruct_0212043c_DWCi_InitGPProcessCount *)&sWork_dwc_friend).ctx) {
        (*(UnkStruct_0212043c_DWCi_InitGPProcessCount *)&sWork_dwc_friend).ctx->gpProcessCount = 0;
        *(u64 *)&(*(u32 *)&(*(UnkStruct_0212043c_DWCi_InitGPProcessCount *)&sWork_dwc_friend).ctx->lastGpProcessTick) = OS_GetTick();
    }
}

s32 DWCi_SetGPStatus(u32 a0, u8 *a1, u8 *a2) {
    if (sWork_dwc_friend.ctx == 0 || !DWCi_CheckLogin()) {
        return 0;
    }
    if (a0 == 0xffffffff) {
        a0 = *(u32 *)(*(u8 **)sWork_dwc_friend.ctx->unk4 + 0x23c);
    }
    if (a1 == 0) {
        a1 = *(u8 **)sWork_dwc_friend.ctx->unk4 + 0x3b8;
    }
    if (a2 == 0) {
        a2 = *(u8 **)sWork_dwc_friend.ctx->unk4 + 0x4b8;
    }
    return gpSetStatusA((UnkStruct_020a368c **)sWork_dwc_friend.ctx->unk4, a0, a1, a2);
}

void DWCi_CallBuddyFriendCallback(s32 i) {
    UnkInfo_0208f754 info;
    UnkCtx_0212043c *ctx = sWork_dwc_friend.ctx;
    if (ctx->unk44 && ctx->unk0 != 1) {
        ((void (*)(s32, u32))ctx->unk44)(i, ctx->unk48);
    }
    if (sWork_dwc_friend.ctx->unk34) {
        u8 r = ((u8 (*)(u8 *, char *))DWC_GetFriendStatus)(sWork_dwc_friend.ctx->items + i * 12, info.str2);
        ((void (*)(s32, u8, char *, u32))sWork_dwc_friend.ctx->unk34)(i, r, info.str2, sWork_dwc_friend.ctx->unk38);
    }
}

void DWCi_ShutdownFriend(void) {
    *(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) = 0;
}

s32 DWCi_GPProcess(void) {
    s32 r = 0;
    u64 now = OS_GetTick();
    DWCFriendControl *ctx = (*(UnkStruct_0212043c_DWCi_GPProcess *)&sWork_dwc_friend).ctx;
    if (_ll_udiv((now - *(u64 *)&(*(u32 *)&ctx->lastGpProcessTick)) << 6, 0x82ea) >= 300) {
        ctx->gpProcessCount++;
        r = gpProcess((u8 **)(u32)(*(UnkStruct_0212043c_DWCi_GPProcess *)&sWork_dwc_friend).ctx->gpConnection);
        *(u64 *)&(*(u32 *)&(*(UnkStruct_0212043c_DWCi_GPProcess *)&sWork_dwc_friend).ctx->lastGpProcessTick) = OS_GetTick();
    }
    return r;
}

void DWCi_CloseFriendProcess(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc);
    if (t0 != 0) {
        *(u32 *)t0 = 0;
        *(u8 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) + 0x1e) = 0;
        *(u8 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) + 0x1f) = 0;
    }
}

#pragma thumb reset

/* typed view of the context in include/w31/ctx43c.h (sWork_dwc_friend) */

#pragma thumb on
void DWCi_UpdateFriendRequests(DWCFriendData *items, s32 count)
{
    GPBuddyStatus info;
    u8 buf[0x18];
    s32 n;
    s32 k;
    s32 i;
    u32 id;

    if ((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateStep == 0) {
        ((void (*)(u32 **, s32 *))gpGetNumBuddies)((u32 **)(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpConnection, &n);
        ((void (*)(void))DWCi_HandleGPError_dwc_friend)();
        for (k = 0; k < n; k++) {
            ((void (*)(u32 **, s32, GPBuddyStatus *))gpGetBuddyStatus)((u32 **)(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpConnection, k, &info);
            ((void (*)(void))DWCi_HandleGPError_dwc_friend)();
            for (i = 0; i < count; i++) {
                if (info.profile == DWCi_GetProfileIDFromList(i)) {
                    if (DWC_IsBuddyFriendData((s32)&items[i]) == 0) {
                        DWC_SetGsProfileId((s32)&items[i], info.profile);
                        ((void (*)(DWCFriendData *))DWCi_SetBuddyFriendData)(&items[i]);
                        if (DWCi_Acc_IsMutualBuddy((s32)&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i]) != 0) {
                            DWCi_Acc_SetWasMutualBuddy(&(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->friendList[i], 1);
                        }
                        (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->isListChanged = 1;
                    }
                    break;
                }
            }
            if (i == count) {
                ((void (*)(u32 **, u32))gpDeleteBuddy)((u32 **)(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpConnection, info.profile);
                ((void (*)(void))DWCi_HandleGPError_dwc_friend)();
                n--;
                k--;
            }
        }
        (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateStep = 1;
    }
    for (; (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex < count; (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex++) {
        if (((BOOL (*)(DWCFriendData *))DWCi_Acc_IsBuddyRequestSent)(&items[(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex]) != 0) {
            continue;
        }
        id = DWCi_GetProfileIDFromList((*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex);
        if (id != 0) {
            if (((BOOL (*)(DWCFriendData *, u8, u32))DWCi_RemoveDuplicateFriend)(items, (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex, id) == 0) {
                ((void (*)(u32 **, u32, s32 *))gpGetBuddyIndex)((u32 **)(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpConnection, id, &k);
                ((void (*)(void))DWCi_HandleGPError_dwc_friend)();
                if (k == -1) {
                    DWCi_GPSendBuddyRequest(id);
                    DWCi_Acc_SetBuddyRequestSent(&items[(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex], 1);
                }
            }
        } else if (DWC_GetGsProfileId((FriendRoster *)DWCi_GetUserData(), &items[(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex]) == -1) {
            DWC_LoginIdToUserName((u8 *)DWCi_GetUserData(), (s32)&items[(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex], (s32)buf);
            ((void (*)(u32 **, u32, u32, u32, u32, u8 *, u32, u32, void (*)(void), u32))gpProfileSearchA)((u32 **)(*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->gpConnection, 0, 0, 0, 0, buf, 0, 0, ((void (*)(void))DWCi_GPProfileSearchCallback), (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateIndex);
            (*(UnkStruct93_0212043c *)&sWork_dwc_friend).ctx->updateStep = 2;
            return;
        }
    }
}

void DWCi_EndUpdateServers(void) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) + 0x2c))(0, *(u8 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) + 0x1d), *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) + 0x30));
    *(u32 *)*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) = 2;
}

void DWCi_DeleteFriendFromList(s32 p0, s32 p1, s32 p2) {
    if (*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) != 0) {
        MI_CpuFill8((void *)((s32)p0 + (0xc * (s32)p1)), 0, 0xc);
        s32 t0 = *(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc);
        s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) + 0x3c);
        if (t1 != 0) {
            ((s32 (*)())t1)(p1, p2, *(u32 *)((u8 *)t0 + 0x40), t1);
        }
    }
}

BOOL DWCi_RemoveDuplicateFriend(u8 *items, s32 n, s32 id) {
    s32 off = n * 12;
    s32 i;
    s32 r;
    if (((s32 (*)(u8 *))DWC_GetFriendDataType)(items + off) == 1) {
        return FALSE;
    }
    for (i = 0; i < n; i++) {
        r = DWCi_GetProfileIDFromList(i);
        if (r != 0 && r == id) {
            if (DWC_IsBuddyFriendData((s32)(items + off)) && !DWC_IsBuddyFriendData((s32)(items + i * 12))) {
                DWCi_DeleteFriendFromList((s32)items, i, n);
            } else {
                DWCi_DeleteFriendFromList((s32)items, n, i);
            }
            sWork_dwc_friend.ctx->unk1D = 1;
            return TRUE;
        }
    }
    return FALSE;
}

s32 DWCi_RemoveAllDuplicateFriends(DWCFriendData *tab, s32 n, s32 key) {
    s32 found = -1;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < n; i++) {
        k = DWCi_GetProfileIDFromList(i);
        if (k == 0) {
            continue;
        }
        if (k == key) {
            found = i;
        }
        for (j = i + 1; j < n; j++) {
            if (k != DWCi_GetProfileIDFromList(j)) {
                continue;
            }
            if (((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(&tab[i]) == 2 && ((s32 (*)(DWCFriendData *))DWC_GetFriendDataType)(&tab[j]) == 3) {
                DWC_SetGsProfileId((s32)&tab[i], k);
            }
            if (DWC_IsBuddyFriendData((s32)&tab[j])) {
                DWCi_SetBuddyFriendData(&tab[i]);
                if (DWCi_Acc_IsMutualBuddy((s32)&(*(UnkStruct_0212043c_DWCi_RemoveAllDuplicateFriends *)&sWork_dwc_friend).fc->f18[i])) {
                    DWCi_Acc_SetWasMutualBuddy(&(*(UnkStruct_0212043c_DWCi_RemoveAllDuplicateFriends *)&sWork_dwc_friend).fc->f18[i], 1);
                }
            }
            DWCi_DeleteFriendFromList((s32)tab, j, i);
            (*(UnkStruct_0212043c_DWCi_RemoveAllDuplicateFriends *)&sWork_dwc_friend).fc->f1d = 1;
        }
    }
    return found;
}

s32 DWCi_GPSendBuddyRequest(s32 p0) {
    s32 t0 = gpSendBuddyRequestA((u8 **)*(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_dwc_friend) + 0xc) + 0x4), p0, data_0210ebac);
    ((s32 (*)())DWCi_HandleGPError_dwc_friend)();
    return t0;
}

#pragma thumb reset

