#include <nitro/types.h>

typedef struct {
    u8 pad0[0x24];
    u32 addr;           /* 0x24 */
} UnkPeer93_02092c70;

u8 *DWCi_GetMatchCnt(void);
UnkPeer93_02092c70 *DWCi_NodeInfoList_GetSelf(void);
void DWCi_InitMatching(u32 a, u32 b, u32 c, u32 d);
void MI_CpuFill8(void *dst, u32 v, u32 n);
void DWCi_ClearNewNodeInfo(void);
void DWCi_NodeInfoList_AddFront(UnkPeer93_02092c70 *p);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void DWCi_SetAttemptCallback(u32 a, u32 b, u32 c);
void DWCi_SetHostState(u32 v);
void DWCi_SetMatchStatus(u32 v);
u32 ServerBrowserNew(u32, u32, u32, u32, u32, u32, u32, void *, u32);
void DWCi_SBCallback(void);
BOOL DWCi_HandleSBError(s32 v);
void DWCi_SetMatchGPStatus(u32 v);
BOOL DWCi_HandleGPError_dwc_match(void);
s32 DWCi_QR2Startup(u32 v);
void qr2_send_statechanged(u32 v);
s32 DWCi_UpdateServerBrowserAsync(u32 v);
void DWCi_SendResvCommand(u32 a, u32 b);
BOOL DWCi_HandleMatchCommandError(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define U8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

#pragma thumb on
void DWCi_ConnectToGameServerAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4)
{
    UnkPeer93_02092c70 saved;
    UnkPeer93_02092c70 peer;
    UnkPeer93_02092c70 tmp;
    u8 b;

    if (F32(0x798) != 0) {
        saved = *(UnkPeer93_02092c70 *)(DWCi_GetMatchCnt() + 0x554);
        peer = *DWCi_NodeInfoList_GetSelf();
        b = U8(0x62b);
    }
    DWCi_InitMatching(3, 0, a2, a3);
    F32(0x7b0) = a0;
    if (F32(0x798) == 0) {
        MI_CpuFill8(&tmp, 0, sizeof(tmp));
        DWCi_ClearNewNodeInfo();
        U8(0x56a) = 0xff;
        F32(0x554) = a1;
    } else {
        *(UnkPeer93_02092c70 *)(DWCi_GetMatchCnt() + 0x554) = saved;
        DWCi_NodeInfoList_AddFront(&peer);
        MI_CpuCopy8(&peer.addr, DWCi_GetMatchCnt() + 0x7bc, 4);
        U8(0x62b) = b;
    }
    F32(0x778) = s0;
    F32(0x77c) = s1;
    DWCi_SetAttemptCallback(s2, s3, s4);
    U8(0x18) = 1;
    F32(0x5dc) = F32(0x678);
    DWCi_SetHostState(1);
    if (F32(0x798) == 0) {
        DWCi_SetMatchStatus(0x16);
    }
    if (F32(0x5e0) == 0) {
        F32(0x5e0) = ServerBrowserNew(F32(0x684), F32(0x684), F32(0x688), 0, 0x14, 1, 0, DWCi_SBCallback, 0);
    }
    if (F32(0x5e0) == 0 && DWCi_HandleSBError(5)) {
        return;
    }
    DWCi_SetMatchGPStatus(5);
    if (DWCi_HandleGPError_dwc_match()) {
        return;
    }
    if (F32(0x10) == 0) {
        if (DWCi_QR2Startup(F32(0x678)) != 0) {
            return;
        }
    } else {
        qr2_send_statechanged(F32(0x10));
    }
    if (F32(0x798) == 0) {
        if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32(0x678)))) {
            return;
        }
    } else {
        qr2_send_statechanged(F32(0x10));
        DWCi_SetMatchStatus(3);
        DWCi_SendResvCommand(a1, 0);
        if (DWCi_HandleMatchCommandError()) {
            return;
        }
    }
}
#pragma thumb reset
