#include <nitro/types.h>
#include "base.h"

typedef struct DWCNode DWCNode;
typedef struct UnkGlob_02092eb8 UnkGlob_02092eb8;

struct DWCNode {
    /* 000 */ int profileId;  /* 0 = empty */
    /* 004 */ u32 publicIp;
    /* 008 */ u32 localIp;
    /* 00c */ u16 publicPort;  /* host order */
    /* 00e */ u16 localPort;
    /* 010 */ u32 connectIp;  /* address for GT2, result of the NAT negotiation */
    /* 014 */ u16 connectPort;
    /* 016 */ u8 aid;  /* ff = not given yet */
    /* 017 */ u8 hasPrivateAddr;  /* from SBServerHasPrivateAddress */
    /* 018 */ int repairFailures;  /* mesh repair stops above sMatchTuning.maxRepairFailures */
    /* 01c */ u64 nextRepairTick;  /* only 4-aligned, as in the copies */
    /* 024 */ u8 userData[4];  /* of the connect call, shown to the attempt callback */
};

struct UnkGlob_02092eb8 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u8 padC[4];
    u32 unk10;
    u32 unk14;
};

extern UnkGlob_02092eb8 sMatchState_dwc_match;
extern struct { u32 unk0; s32 unk4; } sMatchTuning_dwc_match;

u8 *DWCi_GetMatchCnt(void);
s32 DWCi_IsError(void);
void qr2_think(u32);
void gt2Think(u32);
u64 OS_GetTick(void);
void DWCi_StopMatchingWithError(s32, s32);
s32 DWCi_RetryReserving(u32);
s32 DWCi_StopMeshMaking(void);
void DWCi_SetMatchStatus(u32);
void DWCi_SendResvCommand(u32, u32);
BOOL DWCi_HandleMatchCommandError(void);
void DWCi_ClearNewNodeInfo(void);
s32 DWCi_UpdateServerBrowserAsync(u32);
BOOL DWCi_HandleSBError(s32);
BOOL DWCi_CancelPreConnectedClientProcess(u32);
void DWCi_ClearSentCommand(void);
void DWCi_SendMatchCommand(s32, u32, u32, u16, void *, u32);
BOOL DWCi_CancelPreConnectedServerProcess(u32);
s32 DWC_GetState(void);
BOOL DWCi_IsSelfHost(void);
DWCNode *DWCi_NodeInfoList_GetByIndex(s32);
BOOL DWCi_GetGT2ConnectionByAid(u8);
s32 DWCi_GetAidFromProfileId(u32, u32);
BOOL DWCi_CanMigrateHost(void);
void DWCi_SendNewHostPolling(void);
void qr2_send_statechanged(u32);
void DWCi_ResetPolling(void);
s32 DWCi_NodeInfoList_GetCount(void);
void DWCi_CloseConnectionHardByAid(u8);
void DWCi_ChangeToServer(u32);
void DWCi_ResetAllLastRecvTicks(void);
void DWCi_FinishSuspendOnNewHost(void);
void DWCi_NNCompletedCallback(s32, u32, u32, void *);
BOOL DWCi_GetTopologyType(void);
DWCNode *DWCi_NodeInfoList_GetSelf(void);
u64 DWCi_GetNextMeshMakingTick(void);
void DWCi_ClearStoppedMeshInfo(void);
void ServerBrowserThink(u32);
void ServerBrowserFree(u32);
BOOL ServerBrowserState(u32);
void DWCi_ProcessQR2(u32);
void NNThink(void);
void NNFreeNegotiateList(void);
BOOL DWCi_RestartAfterWaitClose(void);
void DWCi_ProcessSuspendRequest(void);
void DWCi_SendAidBitmapToClients(u32);
BOOL DWCi_ProcessMatchSynTimeout(void);
BOOL DWCi_ProcessCancelMatchSynTimeout(void);

#define CTX() DWCi_GetMatchCnt()
#define F32(o) (*(u32 *)(CTX() + (o)))
#define S32(o) (*(s32 *)(CTX() + (o)))
#define U8(o) (*(u8 *)(CTX() + (o)))
#define F64(o) (*(u64 *)(CTX() + (o)))
#define MS(t) (((u64)(t) * 64) / 0x82ea)

#pragma thumb on
void DWCi_MatchProcess(s32 arg)
{
    u64 now;
    u32 t;
    s32 j;
    DWCNode *e;
    s32 i;
    u32 mask;
    u8 id;
    u32 *p;

    if (CTX() == NULL || DWCi_IsError() != 0) {
        return;
    }
    if (arg == 0) {
        if (F32(0x10) != 0) {
            qr2_think(F32(0x10));
        }
        if (F32(4) != 0) {
            gt2Think(*(u32 *)F32(4));
        }
        return;
    }
    if (F32(0x61c) == 0) {
        return;
    }
    switch (F32(0x61c)) {
    case 3:
        if (F32(0x644) != 0) {
            now = OS_GetTick();
            if (MS(now - F64(0x648)) > F32(0x644)) {
                F32(0x644) = 0;
                if (F32(0x798) != 0) {
                    CTX();
                    U8(0x62b)++;
                    if (U8(0x62b) > U8(0x7b6)) {
                        DWCi_StopMatchingWithError(0x15, -80432);
                        return;
                    }
                    DWCi_RetryReserving(0);
                    return;
                }
                if (DWCi_StopMeshMaking() == 1) {
                    DWCi_SetMatchStatus(1);
                    break;
                }
                if (U8(0x15) == 3) {
                    CTX();
                    U8(0x62b)++;
                    if (U8(0x62b) > U8(0x7b6)) {
                        DWCi_StopMatchingWithError(0x15, -80430);
                        return;
                    }
                    DWCi_SendResvCommand(F32(0x554), 0);
                    if (DWCi_HandleMatchCommandError()) {
                        return;
                    }
                } else if (U8(0x15) == 1) {
                    DWCi_ClearNewNodeInfo();
                    if (DWCi_RetryReserving(0) == 0) {
                        return;
                    }
                } else {
                    DWCi_ClearNewNodeInfo();
                    if (DWCi_RetryReserving(0) == 0) {
                        return;
                    }
                }
            }
        }
        if (F32(0x638) != 0) {
            now = OS_GetTick();
            if (MS(now - F64(0x63c)) >= 3000) {
                DWCi_SendResvCommand(F32(0x554), 0);
                if (DWCi_HandleMatchCommandError()) {
                    return;
                }
            }
        }
        break;
    case 2:
    case 4:
    case 0x16:
        if (S32(0x5e4) > 0) {
            if (F32(0x61c) == 2) {
                if (S32(0x5e4) == 1 || F32(0x7ac) <= 1) {
                    t = 4000;
                } else {
                    t = 12000;
                }
            } else if (F32(0x61c) == 0x16) {
                t = 4000;
            } else if (S32(0x5e4) == 1) {
                t = 4000;
            } else {
                t = 12000;
            }
            now = OS_GetTick();
            if (MS(now - F64(0x5e8)) > t) {
                if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32(0x67c)))) {
                    return;
                }
                S32(0x5e4) = 0;
            }
        }
        break;
    case 6:
        if (F64(0x608) != 0) {
            now = OS_GetTick();
            if (MS(now - F64(0x608)) > 25000) {
                F64(0x608) = 0;
                if (DWCi_StopMeshMaking() == 1) {
                    DWCi_SetMatchStatus(1);
                    break;
                }
                if (DWCi_CancelPreConnectedClientProcess(F32(0x554)) == 0) {
                    DWCi_ClearNewNodeInfo();
                    return;
                }
            }
        } else if (U8(0x6d8) == 6) {
            now = OS_GetTick();
            if (MS(now - F64(0x768)) > 6000) {
                if (DWCi_StopMeshMaking() == 1) {
                    DWCi_ClearSentCommand();
                    DWCi_SetMatchStatus(1);
                    break;
                }
                U8(0x6d9)++;
                if (U8(0x6d9) > 5) {
                    DWCi_ClearSentCommand();
                    if (DWCi_CancelPreConnectedClientProcess(F32(0x554)) == 0) {
                        DWCi_ClearNewNodeInfo();
                        return;
                    }
                } else {
                    DWCi_SendMatchCommand(6, F32(0x760), F32(0x6dc), *(u16 *)(CTX() + 0x6da), CTX() + 0x6e0, F32(0x764));
                    if (DWCi_HandleMatchCommandError()) {
                        return;
                    }
                }
            }
        }
        break;
    case 14:
        if (U8(0x6d8) == 2) {
            if ((U8(0x15) == 0 && MS(OS_GetTick() - F64(0x768)) > 6000) ||
                (U8(0x15) != 0 && MS(OS_GetTick() - F64(0x768)) > 19000)) {
                DWCi_ClearSentCommand();
                if (DWCi_StopMeshMaking() == 1) {
                    DWCi_SetMatchStatus(1);
                    break;
                }
                if (DWCi_CancelPreConnectedServerProcess(F32(0x554)) == 0) {
                    return;
                }
            }
        }
        break;
    case 16:
        if (U8(0x6d8) == 8) {
            now = OS_GetTick();
            if (MS(now - F64(0x768)) > 30000) {
                U8(0x6d9)++;
                if (U8(0x6d9) != 0) {
                    DWCi_ClearSentCommand();
                    if (DWCi_CancelPreConnectedServerProcess(F32(0x554)) == 0) {
                        return;
                    }
                }
            }
        }
        break;
    case 1:
        if (DWC_GetState() == 4 && U8(0x62f) != 0) {
            now = OS_GetTick();
            if (MS(now - F64(0x670)) > 30000) {
                p = (u32 *)(CTX() + 0x554);
                if (U8(0x62e) >= 5) {
                    if (DWCi_CancelPreConnectedClientProcess(p[0]) == 0) {
                        return;
                    }
                } else {
                    DWCi_SendMatchCommand(0x40, p[0], p[1], *(u16 *)(p + 3), 0, 0);
                    if (DWCi_HandleMatchCommandError()) {
                        return;
                    }
                    U8(0x62e)++;
                    now = OS_GetTick();
                    F64(0x670) = now - 12567750;
                }
            }
        }
        break;
    case 9:
        DWCi_StopMeshMaking();
        p = (u32 *)CTX();
        *(u32 *)((u8 *)p + 0x788) = 0;
        *((u8 *)p + 0x79c) = 0;
        *((u8 *)p + 0x79d) = 0;
        if (DWCi_IsSelfHost() == 0 && DWCi_GetGT2ConnectionByAid(DWCi_NodeInfoList_GetByIndex(0)->aid) == 0) {
            DWCi_StopMatchingWithError(0x15, -80431);
            return;
        }
        *(u32 *)((u8 *)p + 0x788) |= 1 << DWCi_GetAidFromProfileId(*(u32 *)((u8 *)p + 0x678), 1);
        if (DWCi_IsSelfHost()) {
            if (DWCi_CanMigrateHost() == 0) {
                DWCi_StopMatchingWithError(0x15, -80431);
                break;
            }
            DWCi_SendNewHostPolling();
            DWCi_SetMatchStatus(10);
            qr2_send_statechanged(F32(0x10));
            DWCi_ResetPolling();
        } else {
            qr2_send_statechanged(F32(0x10));
            DWCi_SetMatchStatus(10);
            DWCi_ResetPolling();
        }
        break;
    case 10:
        if (DWCi_IsSelfHost()) {
            now = OS_GetTick();
            if (MS(now - F64(0x670)) > 5000) {
                DWCi_SendNewHostPolling();
                if (++U8(0x79c) > 5) {
                    mask = ~(F32(0x788) & F32(0x78c));
                    for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
                        id = DWCi_NodeInfoList_GetByIndex(i)->aid;
                        if ((1 << id) & mask) {
                            DWCi_CloseConnectionHardByAid(id);
                        }
                    }
                    F32(0x788) = F32(0x78c);
                }
            }
            if ((F32(0x788) ^ F32(0x78c)) == 0) {
                DWCi_SetMatchStatus(0xb);
            }
        } else {
            now = OS_GetTick();
            if (MS(now - F64(0x670)) > 60000) {
                DWCi_StopMatchingWithError(0x15, -80431);
            }
        }
        break;
    case 11:
        if (DWCi_IsSelfHost()) {
            if (DWCi_CanMigrateHost() == 0) {
                DWCi_StopMatchingWithError(0x15, -80431);
                break;
            }
            DWCi_ChangeToServer(0);
            F64(0x7a0) = 0;
            DWCi_ResetAllLastRecvTicks();
            DWCi_FinishSuspendOnNewHost();
            qr2_send_statechanged(F32(0x10));
        } else {
            now = OS_GetTick();
            if (MS(now - F64(0x670)) > 20000) {
                DWCi_SetMatchStatus(1);
            }
        }
        break;
    case 12:
        if (S32(0x5e4) > 0) {
            now = OS_GetTick();
            if (MS(now - F64(0x5e8)) > 8000) {
                if (++U8(0x794) > 15) {
                    DWCi_StopMatchingWithError(0x15, -80432);
                    break;
                }
                if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(0))) {
                    return;
                }
                S32(0x5e4) = 0;
            }
        }
        break;
    }

    if (F32(0x61c) == 0xe || F32(0x61c) == 5) {
        if (F64(0x600) != 0) {
            now = OS_GetTick();
            if (MS(now - F64(0x600)) > 10000) {
                DWCi_NNCompletedCallback(1, 0, 0, CTX() + 0x610);
            }
        }
    }
    if (DWCi_GetTopologyType() == 0 && F32(0x5a4) == 0 && F32(0x61c) == 1 && F32(0x57c) == 0 && DWCi_NodeInfoList_GetCount() > 2) {
        for (j = 1; j < DWCi_NodeInfoList_GetCount(); j++) {
            e = DWCi_NodeInfoList_GetByIndex(j);
            if (DWCi_NodeInfoList_GetSelf() != e && DWCi_GetGT2ConnectionByAid(e->aid) == 0) {
                if (e->nextRepairTick == 0) {
                    e->nextRepairTick = DWCi_GetNextMeshMakingTick();
                }
                if (e->nextRepairTick < OS_GetTick() && e->repairFailures <= sMatchTuning_dwc_match.unk4) {
                    e->nextRepairTick = DWCi_GetNextMeshMakingTick();
                    *(DWCNode *)(CTX() + 0x554) = *e;
                    F32(0x5a4) = 1;
                    DWCi_SendResvCommand(e->profileId, 0);
                    if (DWCi_HandleMatchCommandError()) {
                        F32(0x5a4) = 0;
                        DWCi_ClearNewNodeInfo();
                    } else {
                        DWCi_ClearStoppedMeshInfo();
                        DWCi_SetMatchStatus(3);
                    }
                    break;
                }
            }
        }
    }
    if (F32(0x5e0) != 0) {
        sMatchState_dwc_match.unk14 = 0;
        sMatchState_dwc_match.unk10 = 0;
        ServerBrowserThink(F32(0x5e0));
        if (sMatchState_dwc_match.unk10 != 0) {
            ServerBrowserFree(F32(0x5e0));
            F32(0x5e0) = 0;
        }
        if (F32(0x5e0) != 0 && ServerBrowserState(F32(0x5e0)) != 0 && F64(0x5f0) != 0) {
            now = OS_GetTick();
            if (F64(0x5f0) < now) {
                DWCi_StopMatchingWithError(6, -85010);
            }
        }
    }
    DWCi_ProcessQR2(F32(0x10));
    sMatchState_dwc_match.unk8 = 0;
    sMatchState_dwc_match.unk0 = 1;
    NNThink();
    sMatchState_dwc_match.unk0 = 0;
    if (sMatchState_dwc_match.unk8 == 1) {
        sMatchState_dwc_match.unk8 = 0;
        NNFreeNegotiateList();
    }
    if (F32(4) != 0) {
        gt2Think(*(u32 *)F32(4));
    }
    if (F32(0x61c) == 0x15) {
        now = OS_GetTick();
        if (MS(now - F64(0x668)) > 3000 && DWCi_RestartAfterWaitClose() != 0) {
            return;
        }
    }
    DWCi_ProcessSuspendRequest();
    DWCi_SendAidBitmapToClients(0);
    if (DWCi_ProcessMatchSynTimeout() && DWCi_ProcessCancelMatchSynTimeout()) {
        return;
    }
}
#pragma thumb reset
