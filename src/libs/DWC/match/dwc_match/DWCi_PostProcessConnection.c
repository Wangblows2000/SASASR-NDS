#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u8 pad10[0x18];
} UnkDesc_02096960;

typedef void (*UnkFn_02096960)(s32, s32, s32, s32, s32, u32);

u8 *DWCi_GetMatchCnt(void);
BOOL DWCi_IsFullmeshTopology(void);
void DWCi_RequestNextClientLink(void);
void DWCi_StartMatchSync(void);
void DWCi_SetMatchStatus(u32);
s32 DWCi_StopMeshMaking(void);
void DWCi_ClearStoppedMeshInfo(void);
void DWCi_SetHostState(u32);
void DWCi_ResetPolling(void);
BOOL DWCi_IsNodeInfoValid(void *);
void DWCi_NodeInfoList_AddFront(void *);
s32 DWCi_SendMatchCommand(s32, u32, u32, u32, u32 *, s32);
void DWCi_ClearNodeInfo(void *);
BOOL DWCi_HandleMatchCommandError(s32);
void DWCi_AddNewNodesOnComplete(void);
void qr2_send_statechanged(u32);
s32 DWCi_GetFriendListIndex(u32);
void DWCi_FreeNatNegotiation(void);
void DWCi_SetMatchGPStatus(s32);
BOOL DWCi_HandleGPError_dwc_match(void);
void DWCi_ResetAllLastRecvTicks(void);
void ServerBrowserClear(u32);

#define F64(o) (*(u64 *)(DWCi_GetMatchCnt() + (o)))
#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_PostProcessConnection(u32 a0) {
    switch (a0) {
    case 0:
        if (DWCi_IsFullmeshTopology()) {
            DWCi_RequestNextClientLink();
        } else {
            DWCi_StartMatchSync();
        }
        break;
    case 1:
        DWCi_SetMatchStatus(1);
        if (F8(0x14) == 3) {
            F32(0x680) = F32(0x554);
        }
        break;
    case 2: {
        u32 v = 1;
        DWCi_SetMatchStatus(1);
        if (DWCi_StopMeshMaking() == 1) {
            DWCi_ClearStoppedMeshInfo();
            break;
        }
        DWCi_SetHostState(v);
        F8(0x14) = 3;
        if (F8(0x15) == 0 || F8(0x15) == 1) {
            F8(0x18) = 1;
            F32(0x5dc) = F32(0x678);
        }
        DWCi_ResetPolling();
        if (!DWCi_IsFullmeshTopology()) {
            break;
        }
        if (DWCi_IsNodeInfoValid(DWCi_GetMatchCnt() + 0x57c)) {
            u32 x;
            s32 r;
            u8 *w;
            UnkDesc_02096960 *d;
            w = DWCi_GetMatchCnt() + 0x554;
            x = *(u32 *)w;
            DWCi_NodeInfoList_AddFront(w);
            *(UnkDesc_02096960 *)(DWCi_GetMatchCnt() + 0x554) = *(UnkDesc_02096960 *)(DWCi_GetMatchCnt() + 0x57c);
            d = (UnkDesc_02096960 *)(DWCi_GetMatchCnt() + 0x554);
            r = DWCi_SendMatchCommand(9, d->unk0, d->unk4, d->unkC, &x, 1);
            DWCi_ClearNodeInfo(DWCi_GetMatchCnt() + 0x57c);
            if (DWCi_HandleMatchCommandError(r)) {
                return;
            }
        }
        F8(0x62f) = 1;
        break;
    }
    case 3: {
        s32 flag;
        F8(0xd) = 1;
        flag = 1;
        DWCi_AddNewNodesOnComplete();
        F32(0x798) = 0;
        qr2_send_statechanged(F32(0x10));
        if (F32(0x680) != 0) {
            flag = 0;
        }
        ((UnkFn_02096960)F32(0x770))(0, 0, flag, 0, DWCi_GetFriendListIndex(F32(0x680)), F32(0x774));
        DWCi_FreeNatNegotiation();
        if (F8(0x14) == 2) {
            DWCi_SetMatchGPStatus(-1);
            if (DWCi_HandleGPError_dwc_match()) {
                return;
            }
            DWCi_SetMatchStatus(0xd);
        } else {
            DWCi_SetMatchGPStatus(2);
            DWCi_SetMatchStatus(1);
        }
        F32(0x680) = 0;
        F8(0x62a) = 0;
        DWCi_ResetAllLastRecvTicks();
        break;
    }
    }
    if (F32(0x5e0) != 0) {
        ServerBrowserClear(F32(0x5e0));
        F64(0x5f0) = 0;
    }
}

#pragma thumb reset
