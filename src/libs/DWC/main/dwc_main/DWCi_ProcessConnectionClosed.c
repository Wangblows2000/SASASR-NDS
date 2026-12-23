#include <nitro/types.h>
#include "w93/ctx454.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[2];
    u32 unk4;
} UnkEnt93_020ad778;

typedef struct {
    u32 unk0;
    u8 pad4[0x12];
    u8 unk16;
} UnkPeer93_020999a4;

extern u32 sConnections_dwc_main[];

BOOL DWCi_IsMatchShutdown(void);
UnkEnt93_020ad778 *gt2GetConnectionData(u32 a);
BOOL DWCi_NodeInfoList_GetByAid(u8 id);
void DWCi_ClearTransConnection(u8 id);
UnkPeer93_020999a4 *DWCi_NodeInfoList_GetHost(void);
u32 DWCi_DeleteNodeByAid(u8 id);
BOOL DWCi_IsSelfHost(void);
u32 DWCi_GetGT2ConnectionByAid(u8 id);
BOOL DWC_IsServerMyself(void);
s32 DWC_GetNumConnectionHost(void);
s32 DWCi_NodeInfoList_GetCount(void);
UnkPeer93_020999a4 *DWCi_NodeInfoList_GetByIndex(s32 i);
s32 DWCi_GetFriendListIndex(u32 v);
BOOL DWCi_IsFullmeshTopology(void);
void DWCi_SetMatchGPStatus(s32 v);
void DWCi_RestartAfterClientClosed(u32 v);
BOOL DWCi_ProcessClosedInMatching(s32 err, s32 code, u32 v);
void DWCi_SetError(s32 err, s32 code);
void qr2_send_statechanged(void *p);
s32 DWCi_StopMeshMaking(void);
void DWCi_SetMatchStatus(s32 v);
void DWCi_FreeNatNegotiation(void);
void DWCi_ChangeState(s32 v);
void DWCi_ClearHostedGroup(void);
BOOL DWCi_CanMigrateHost(void);

#pragma thumb on
void DWCi_ProcessConnectionClosed(u32 a0, s32 kind, BOOL flag, u8 idx)
{
    u8 id;
    u32 v = 0;
    s32 code;
    BOOL b18 = FALSE;
    BOOL b14;
    s32 err;
    UnkEnt93_020ad778 *e;
    s32 i;
    UnkPeer93_020999a4 *q;

    if (DWCi_IsMatchShutdown() != 0) {
        return;
    }
    switch (kind) {
    case 0:
    case 1:
        err = 0;
        code = 0;
        break;
    case 2:
    case 3:
        err = 6;
        code = -7600;
        break;
    case 4:
        err = 9;
        code = -7601;
        break;
    }
    if (err == 0) {
        if (flag == 0) {
            e = gt2GetConnectionData(a0);
            if (e == 0) {
                return;
            }
            id = e->b1;
        } else {
            id = idx;
        }
        if (DWCi_NodeInfoList_GetByAid(id)) {
            b14 = TRUE;
        } else {
            b14 = FALSE;
        }
        if (flag == 0) {
            DWCi_ClearTransConnection(id);
        }
        if (DWCi_NodeInfoList_GetHost() != 0 && id == DWCi_NodeInfoList_GetHost()->unk16) {
            b18 = TRUE;
        }
        v = DWCi_DeleteNodeByAid(id);
        sWork_dwc_main.p->unk36C &= ~(1 << id);
        if (sWork_dwc_main.p->unk398 != 0 && b18 != 0 && DWCi_IsSelfHost() == 0) {
            sWork_dwc_main.p->unk394 = 1;
        }
        if (v == 0) {
            v = gt2GetConnectionData(DWCi_GetGT2ConnectionByAid(id))->unk4;
        }
        if (flag == 0) {
            sConnections_dwc_main[e->b0] = 0;
        }
    }
    if (sWork_dwc_main.p->unkB14 == 1 && DWC_IsServerMyself() != 0) {
        sWork_dwc_main.p->unkB14 = 1;
    } else if (sWork_dwc_main.p->unk365 == 3 || *(volatile u8 *)&sWork_dwc_main.p->unk365 == 2) {
        sWork_dwc_main.p->unkB14 = 0;
    } else {
        if (DWC_GetNumConnectionHost() == 1) {
            sWork_dwc_main.p->unkB14 = 1;
        } else {
            sWork_dwc_main.p->unkB14 = 0;
        }
    }
    if (DWCi_IsSelfHost() != 0) {
        sWork_dwc_main.p->unkADC = 0;
        for (i = 0; i < DWCi_NodeInfoList_GetCount();) {
            q = DWCi_NodeInfoList_GetByIndex(i);
            if (q->unk0 != sWork_dwc_main.p->unk9C8 && DWCi_GetGT2ConnectionByAid(q->unk16) == 0) {
                if (sWork_dwc_main.p->cb != 0) {
                    sWork_dwc_main.p->cb(err, kind == 0, b18, q->unk16, DWCi_GetFriendListIndex(q->unk0), sWork_dwc_main.p->cbArg);
                }
                DWCi_DeleteNodeByAid(q->unk16);
            } else {
                sWork_dwc_main.p->unkADC |= 1 << DWCi_NodeInfoList_GetByIndex(i)->unk16;
                i++;
            }
        }
    }
    if (kind != 0 && DWC_IsServerMyself() == 1) {
        sWork_dwc_main.p->unkAF0 = 0;
        if (DWCi_IsFullmeshTopology() != 0 && sWork_dwc_main.p->unk96C == 0x10 && sWork_dwc_main.p->unkA28 == 8) {
            sWork_dwc_main.p->unkAB8 = 0;
        }
    }
    if (sWork_dwc_main.p->unk2D == 0 && sWork_dwc_main.p->state == 5 && b14 == 0) {
        if (sWork_dwc_main.p->unk364 == 2 && err == 0) {
            DWCi_SetMatchGPStatus(-1);
            DWCi_RestartAfterClientClosed(v);
        }
        return;
    }
    if (DWCi_ProcessClosedInMatching(err, code, v) != 0) {
        return;
    }
    if (err != 0) {
        DWCi_SetError(err, code - 80000);
        return;
    }
    if (sWork_dwc_main.p->unk364 == 2) {
        if (sWork_dwc_main.p->unk2D == 0) {
            DWCi_SetMatchGPStatus(-1);
        } else if (DWCi_NodeInfoList_GetCount() == 1) {
            DWCi_SetMatchGPStatus(1);
        }
    } else if (DWCi_NodeInfoList_GetCount() == 1) {
        DWCi_SetMatchGPStatus(1);
    }
    if (sWork_dwc_main.p->unk366 == 2) {
        qr2_send_statechanged(sWork_dwc_main.p->unk360);
    }
    if (sWork_dwc_main.p->cb != 0 && b14 != 0) {
        sWork_dwc_main.p->cb(err, kind == 0, b18, id, DWCi_GetFriendListIndex(v), sWork_dwc_main.p->cbArg);
    }
    if (sWork_dwc_main.p->unk2D != 0 || sWork_dwc_main.p->unk364 != 2) {
        if (DWCi_StopMeshMaking() == 1) {
            DWCi_SetMatchStatus(1);
        }
        if (DWCi_NodeInfoList_GetCount() == 1) {
            if (sWork_dwc_main.p->unk2D != 0) {
                DWCi_FreeNatNegotiation();
                DWCi_ChangeState(3);
                DWCi_ClearHostedGroup();
                sWork_dwc_main.p->unk366 = 0;
                return;
            }
            DWCi_SetMatchStatus(0xb);
            return;
        }
        if (sWork_dwc_main.p->unk364 == 3 && b18 != 0 && DWCi_NodeInfoList_GetCount() >= 1) {
            if (DWCi_NodeInfoList_GetCount() == 1 && DWCi_CanMigrateHost() != 0) {
                DWCi_SetMatchStatus(0xb);
                return;
            }
            DWCi_SetMatchStatus(9);
        }
    }
}
#pragma thumb reset
