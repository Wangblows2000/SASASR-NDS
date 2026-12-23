#include <nitro/types.h>

typedef struct {
    u8 b[4];
} UnkIp_02095110;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u8 pad10[0x16 - 0x10];
    u8 unk16;
    u8 unk17;
    u8 pad18[0x24 - 0x18];
    UnkIp_02095110 ip;
} UnkPeer_02095110;

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 port;
    u32 addr;
} UnkAddr_02095110;

typedef void (*UnkCb_02095110)(s32, u32);

u8 *DWCi_GetMatchCnt(void);
s32 DWC_GetState(void);
void *__memcpy(void *, const void *, unsigned long);
s32 DWCi_NodeInfoList_GetCount(void);
UnkPeer_02095110 *DWCi_NodeInfoList_GetByIndex(s32);
void DWCi_ResetPolling(void);
void MI_CpuFill8(void *, u32, u32);
u8 DWCi_CheckResvCommand(u32, u32, u16, u32, u32, u32, void *, u32);
void DWCi_ClearNewNodeInfo(void);
void DWCi_AcceptReservation(u32, u32, u16);
BOOL DWCi_HandleMatchCommandError(void);
UnkPeer_02095110 *DWCi_NodeInfoList_GetByProfileId(u32);
s32 DWCi_GetFriendListIndex(u32);
UnkPeer_02095110 *DWCi_NodeInfoList_GetSelf(void);
void DWCi_SetMatchStatus(u32);
void DWCi_GetResvDenyMessage(u32);
s32 DWCi_SendMatchCommand(s32, u32, u32, u16, void *, s32);
s32 DWCi_UpdateServerBrowserAsync(u32);
BOOL DWCi_HandleSBError(s32);
s32 DWCi_StartNatNegotiation(u32, u32, void *);
BOOL DWCi_HandleNNError(s32);
s32 DWCi_StopMeshMaking(void);
void DWCi_StopMatchingWithError(s32, s32);
s32 DWCi_RetryReserving(u32);
BOOL gpIsBuddy(u32, u32);
u64 OS_GetTick(void);
void DWCi_SendResvCommandToFriend(s32, s32, s32);
s32 DWCi_IsNewNodeInfoValid(void);
BOOL DWCi_GetConnectionEntryByProfileId(u32, u32);
void gt2CloseAllConnectionsHard(u32);
BOOL DWCi_CancelPreConnectedServerProcess(u32);
BOOL DWCi_IsFullmeshTopology(void);
s32 gt2GetSocketSOCKET(u32);
void DWCi_NNCompletedCallback(s32, s32, void *, void *);
s32 DWCi_GetNodeCount(void);
void DWCi_PostProcessConnection(u32);
UnkPeer_02095110 *DWCi_NodeInfoList_GetHost(void);
BOOL DWCi_GetGT2ConnectionByAid(u8);
BOOL DWCi_CancelPreConnectedClientProcess(u32);
void DWCi_CloseAllConnections(void);
void DWCi_RestartFromCancel(u32);
BOOL DWCi_ProcessCancelMatchSynCommand(u32, u32, u32);
void DWCi_CloseConnectionHardByAid(u8);
BOOL DWCi_IsSelfHost(void);
s32 DWCi_GetAidFromProfileId(u32, u32);
void DWCi_ResetAllLastRecvTicks(void);
void DWC_CloseAllConnectionsHard(void);
s32 DWCi_GetHostState(void);
void DWCi_UpdateSuspendBitmap(u32, u32, u32);
void DWCi_ProcessAidBitmapCommand(const u32 *);

#define CTX() DWCi_GetMatchCnt()
#define F32(o) (*(u32 *)(CTX() + (o)))
#define S32(o) (*(s32 *)(CTX() + (o)))
#define U8(o) (*(u8 *)(CTX() + (o)))
#define F64(o) (*(u64 *)(CTX() + (o)))
#define PEER(o) (*(UnkPeer_02095110 *)(CTX() + (o)))

#pragma thumb on

static inline u32 GetWord(const u32 *d, s32 i)
{
    return d[i];
}

BOOL DWCi_ProcessRecvMatchCommand(u8 cmd, u32 src, u32 a2, u16 a3, const u32 *data, s32 len)
{
    u32 msg[65];
    UnkPeer_02095110 peer;
    UnkPeer_02095110 peer2;
    UnkAddr_02095110 sa;
    u32 v48;
    u8 ret;
    u32 saved;
    u32 d0;
    u32 d9;
    u32 e0;
    u32 e9;
    u32 h0;
    u8 h2;
    BOOL flag;
    s32 n;
    u8 idx;
    s32 i;
    u64 now;
    UnkPeer_02095110 *e;
    s32 x;
    u32 y;
    u32 z;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 v;
    u16 w;

    n = 0;
    if (CTX() == NULL || F32(0x61c) == 0) {
        return 1;
    }
    if (DWC_GetState() == 4 && F32(0x61c) == 1 && DWCi_NodeInfoList_GetCount() > 0 && src == DWCi_NodeInfoList_GetByIndex(n)->unk0) {
        DWCi_ResetPolling();
    }
    switch (cmd) {
    case 1:
        d0 = data[0];
        MI_CpuFill8(&peer, 0, sizeof(peer));
        peer.unk0 = src;
        peer.unk16 = 0xff;
        peer.unk4 = data[1];
        peer.unkC = data[2];
        peer.unk8 = data[3];
        peer.unkE = data[4];
        peer.unk17 = data[5];
        y = data[6];
        z = data[7];
        __memcpy(&peer.ip, &data[8], 4);
        d9 = data[9];
        flag = FALSE;
        if (len >= 11 && data[10] == 1) {
            flag = TRUE;
        }
        ret = DWCi_CheckResvCommand(peer.unk0, peer.unk4, peer.unkC, d0, y != 0 ? 1 : 0, z, &peer.ip, flag);
        if (ret == 2) {
            DWCi_ClearNewNodeInfo();
            PEER(0x554) = peer;
            DWCi_AcceptReservation(src, a2, a3);
            if (DWCi_HandleMatchCommandError()) {
                return 0;
            }
            if (F32(0x5a4) != 0) {
                e = DWCi_NodeInfoList_GetByProfileId(F32(0x554));
                U8(0x56a) = e->unk16;
            }
            if (F32(0x5a4) == 0 && U8(0x14) == 2 && F32(0x61c) != 0xe &&
                ((U8(0x15) != 0 && U8(0x15) != 1) || U8(0xd) != 0) && F32(0x778) != 0) {
                ((UnkCb_02095110)F32(0x778))(DWCi_GetFriendListIndex(src), F32(0x77c));
            }
            e = DWCi_NodeInfoList_GetSelf();
            n = 0;
            msg[n++] = U8(0x17);
            msg[n++] = e->unk16;
            msg[n++] = e->unk0;
            msg[n++] = e->unk4;
            msg[n++] = e->unkC;
            msg[n++] = e->unk8;
            msg[n++] = e->unkE;
            msg[n++] = e->unk17;
            msg[n++] = *(u32 *)&e->ip;
            msg[n++] = F32(0x790);
            msg[n++] = U8(0x56a);
            msg[n++] = d9;
            msg[n++] = DWCi_NodeInfoList_GetCount();
            msg[n++] = F32(0x5a4) != 0 ? 1 : 0;
            CTX();
            DWCi_SetMatchStatus(0xe);
        } else if (ret == 3) {
            DWCi_GetResvDenyMessage(U8(0x7b4));
            msg[0] = U8(0x7b4);
            n = 1;
        }
        if (ret != 0xff) {
            DWCi_SendMatchCommand(ret, peer.unk0, peer.unk4, peer.unkC, msg, n);
            if (DWCi_HandleMatchCommandError()) {
                return 0;
            }
        }
        break;
    case 2:
        e0 = data[0];
        if (F32(0x61c) != 3 || src != F32(0x67c) || src != data[2]) {
            break;
        }
        if (F32(0x634) == GetWord(data, 11) && (len < 14 || (data[13] == 1 ? 1 : 0) == F32(0x5a4))) {
            U8(0x628) = 0;
            F32(0x644) = 0;
            F32(0x638) = 0;
            idx = 1;
            MI_CpuFill8(&peer2, 0, sizeof(peer2));
            peer2.unk16 = data[idx++];
            peer2.unk0 = data[idx++];
            peer2.unk4 = data[idx++];
            peer2.unkC = data[idx++];
            peer2.unk8 = data[idx++];
            peer2.unkE = data[idx++];
            peer2.unk17 = data[idx++];
            __memcpy(&peer2.ip, &data[idx++], 4);
            e9 = data[idx++];
            if (F32(0x5a4) == 0) {
                DWCi_NodeInfoList_GetSelf()->unk16 = data[idx];
            }
            PEER(0x554) = peer2;
            if (U8(0x14) == 3) {
                F32(0x790) = e9;
                U8(0x17) = e0;
            }
            if (U8(0x15) == 1 && F32(0x780) != 0 && F32(0x5a4) == 0 && F32(0x798) == 0) {
                DWCi_SetMatchStatus(4);
                if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(src))) {
                    return 0;
                }
                break;
            }
            DWCi_SetMatchStatus(5);
            if (DWCi_HandleNNError(DWCi_StartNatNegotiation(0, 0, CTX() + 0x554))) {
                return 0;
            }
        }
        break;
    case 3:
        if (F32(0x61c) == 3 && src == F32(0x67c)) {
            x = data[0];
            if (DWCi_StopMeshMaking() == 1) {
                DWCi_SetMatchStatus(1);
                break;
            }
            if (F32(0x798) != 0 || U8(0x15) == 3) {
                DWCi_StopMatchingWithError(x != 0x10 ? 0x14 : 0xc, 0);
                return 0;
            }
            return DWCi_RetryReserving(F32(0x67c));
        }
        break;
    case 4:
        if (F32(0x61c) == 3) {
            if (DWCi_StopMeshMaking() == 1) {
                DWCi_SetMatchStatus(1);
                break;
            }
            if (F32(0x798) != 0) {
                if (src == F32(0x67c) && gpIsBuddy(F32(0), src)) {
                    U8(0x7b6) = 1;
                    U8(0x62b) = 0;
                    F32(0x644) = 12000;
                    now = OS_GetTick();
                    F64(0x648) = now;
                }
            } else if (src == F32(0x67c)) {
                now = OS_GetTick();
                F64(0x648) = now;
                U8(0x628) = 0;
                if (U8(0x15) == 0) {
                    DWCi_ClearNewNodeInfo();
                    DWCi_SetMatchStatus(2);
                    S32(0x5e4) = 1;
                    now = OS_GetTick();
                    F64(0x5e8) = now;
                } else if (U8(0x15) == 1) {
                    DWCi_ClearNewNodeInfo();
                    DWCi_SendResvCommandToFriend(1, 0, 0);
                } else if (U8(0x15) == 3) {
                    U8(0x7b6) = 1;
                    U8(0x62b) = 0;
                    F32(0x644) = 12000;
                    now = OS_GetTick();
                    F64(0x648) = now;
                }
            }
        }
        break;
    case 5:
        if (U8(0x18) != 0 && src == F32(0x5dc)) {
            if (DWCi_StopMeshMaking() == 1) {
                DWCi_SetMatchStatus(1);
                break;
            }
            if (U8(0x14) == 2 && DWCi_IsNewNodeInfoValid() == 1 && DWCi_GetConnectionEntryByProfileId(F32(0x554), 0) && src == F32(0x554)) {
                gt2CloseAllConnectionsHard(*(u32 *)F32(4));
            }
            if (DWCi_CancelPreConnectedServerProcess(src) == 0) {
                return 0;
            }
        }
        break;
    case 6:
        y = data[0];
        w = data[1];
        if (DWCi_IsNewNodeInfoValid() == 0) {
            break;
        }
        if (DWCi_IsFullmeshTopology() == 0 && U8(0x14) == 3 && F32(0x5a4) == 0) {
            break;
        }
        if (F32(0x61c) == 1) {
            DWCi_SetMatchStatus(5);
        } else if (!((F32(0x61c) == 5 || F32(0x61c) == 0xe) && src == F32(0x5dc))) {
            break;
        }
        U8(0x6d8) = 0xff;
        sa.addr = y;
        sa.port = (u8)(w >> 8) | ((w << 8) & 0xff00);
        U8(0x610) = 1;
        DWCi_NNCompletedCallback(0, gt2GetSocketSOCKET(*(u32 *)F32(4)), &sa, CTX() + 0x610);
        F64(0x608) = 0;
        break;
    case 7:
        if (DWCi_StopMeshMaking() == 1) {
            DWCi_SetMatchStatus(1);
        }
        if (F32(0x61c) == 1 && src == DWCi_NodeInfoList_GetByIndex(0)->unk0) {
            y = data[0];
            b1 = data[1];
            if (F32(0x57c) == 0) {
                F32(0x788) = 0;
                if (DWCi_IsFullmeshTopology()) {
                    F32(0x554) = y;
                    U8(0x56a) = b1;
                } else {
                    F32(0x57c) = y;
                }
                if (F32(0x778) != 0) {
                    ((UnkCb_02095110)F32(0x778))(DWCi_GetFriendListIndex(y), F32(0x77c));
                }
            }
        }
        break;
    case 9:
        x = DWCi_GetNodeCount();
        e = DWCi_NodeInfoList_GetByIndex(x - 1 - U8(0x620));
        if (F32(0x61c) == 0x10 && e != NULL && e->unk0 == data[0]) {
            U8(0x620)++;
            DWCi_PostProcessConnection(0);
        }
        break;
    case 8:
        if (F32(0x61c) == 1 && src == F32(0x554)) {
            UnkPeer_02095110 *p;
            h0 = data[0];
            p = &PEER(0x554);
            h2 = data[2];
            if (DWCi_GetGT2ConnectionByAid(h2)) {
                v48 = h0;
                DWCi_SendMatchCommand(9, src, p->unk4, p->unkC, &v48, 1);
                if (DWCi_HandleMatchCommandError()) {
                    return 0;
                }
                break;
            }
            PEER(0x57c) = PEER(0x554);
            p->unk0 = h0;
            p->unk16 = h2;
            p->unk4 = data[3];
            p->unkC = data[4];
            p->unk8 = data[5];
            p->unkE = data[6];
            p->unk17 = data[7];
            __memcpy(&p->ip, &data[8], 4);
            DWCi_SetMatchStatus(5);
            F32(0x644) = 0;
            F32(0x638) = 0;
            DWCi_StartNatNegotiation(0, 0, p);
        }
        break;
    case 10:
        if (F32(0x61c) == 1 && src == DWCi_NodeInfoList_GetHost()->unk0) {
            y = data[0];
            b1 = data[1];
            if (y != F32(0x554) || b1 != U8(0x56a)) {
                U8(0x56a) = b1;
                F32(0x554) = y;
            }
        }
        break;
    case 12:
        if (src == F32(0x554)) {
            if (U8(0x15) == 0 || U8(0x15) == 1) {
                if (DWCi_CancelPreConnectedClientProcess(src) == 0) {
                    return 0;
                }
            } else if (U8(0x14) == 3) {
                F32(0x680) = src;
                DWCi_CloseAllConnections();
                DWCi_RestartFromCancel(0);
            }
        }
        break;
    case 13:
    case 14:
    case 15:
        if (DWCi_ProcessCancelMatchSynCommand(src, cmd, data[0]) == 0) {
            return 0;
        }
        break;
    case 16:
        e = DWCi_NodeInfoList_GetHost();
        if (e == NULL) {
            return 1;
        }
        if (src != e->unk0) {
            return 1;
        }
        saved = U8(0x629);
        U8(0x629) = 1;
        for (i = 0; i < len; i++) {
            e = DWCi_NodeInfoList_GetByProfileId(data[i]);
            if (e == NULL && F32(0x57c) == GetWord(data, i)) {
                DWCi_CloseConnectionHardByAid(U8(0x592));
                F32(0x57c) = 0;
            } else if (e != NULL) {
                DWCi_CloseConnectionHardByAid(e->unk16);
            }
        }
        U8(0x629) = saved;
        break;
    case 0x40:
        if (DWCi_IsNewNodeInfoValid() == 0) {
            break;
        }
        if (src == F32(0x554)) {
            DWCi_SendMatchCommand(0x41, src, a2, a3, 0, 0);
            if (DWCi_HandleMatchCommandError()) {
                return 0;
            }
        }
        break;
    case 0x41:
        break;
    case 0x52:
        if (U8(0xd) == 0) {
            break;
        }
        if (DWCi_IsSelfHost()) {
            return 0;
        }
        x = DWCi_GetAidFromProfileId(F32(0x678), 1);
        if (x == 0xff) {
            return 0;
        }
        if (DWCi_GetAidFromProfileId(src, 1) == 0xff) {
            return 0;
        }
        flag = FALSE;
        if (src == DWCi_NodeInfoList_GetByIndex(0)->unk0) {
            flag = (F32(0x788) & (1 << x)) ? TRUE : FALSE;
        }
        DWCi_SendMatchCommand((u8)(flag ? 0x53 : 0x54), src, a2, a3, 0, 0);
        if (DWCi_HandleMatchCommandError()) {
            return 0;
        }
        now = OS_GetTick();
        F64(0x670) = now;
        if (flag && F32(0x61c) == 0xa) {
            DWCi_SetMatchStatus(1);
            DWCi_ResetAllLastRecvTicks();
        }
        break;
    case 0x53:
        if (U8(0xd) == 0 || DWCi_IsSelfHost() == 0) {
            break;
        }
        x = DWCi_GetAidFromProfileId(src, 1);
        if (x == 0xff) {
            return 0;
        }
        F32(0x788) |= 1 << x;
        DWCi_SendMatchCommand(0x53, src, a2, a3, 0, 0);
        if (DWCi_HandleMatchCommandError()) {
            return 0;
        }
        break;
    case 0x54:
        if (U8(0xd) == 0) {
            break;
        }
        x = DWCi_NodeInfoList_GetCount();
        if (++U8(0x79d) > x * 5) {
            DWC_CloseAllConnectionsHard();
            break;
        }
        now = OS_GetTick();
        F64(0x670) = now;
        break;
    case 0x55:
        CTX();
        break;
    case 0x70:
        DWCi_UpdateServerBrowserAsync(0);
        DWCi_ResetPolling();
        DWCi_SetMatchStatus(0xc);
        break;
    case 0x82:
        b1 = data[1];
        b2 = data[2];
        if (DWCi_NodeInfoList_GetByProfileId(data[0]) == NULL) {
            break;
        }
        if (DWCi_GetHostState() == 2) {
            b3 = data[3];
            if (b1 != 1) {
                DWCi_UpdateSuspendBitmap(b3, b2, 1);
            }
        } else if (DWCi_GetHostState() == 1 && b1 != 0) {
            if (len == 2) {
                if (U8(0x30) == 1) {
                    break;
                }
                U8(0x30) = 1;
                F64(0x7cc) = 8000;
                now = OS_GetTick();
                F64(0x20) = now;
            } else {
                U8(0x30) = 1;
                v = data[3];
                F32(0x1c) = v;
            }
        }
        break;
    case 0x83:
        DWCi_ProcessAidBitmapCommand(data);
        break;
    }
    return 1;
}
#pragma thumb reset
