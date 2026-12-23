#include <nitro/types.h>
#include "libs/DWC/transport/dwc_transport.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/DWC/main/dwc_main.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/DWC/transport/dwc_send_queue.h"
#include "libs/GameSpy/gt2/gt2Main.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct W33Hdr W33Hdr;

typedef void (*W33RecvCb)(u8, void *, s32, u32);

struct W33Hdr {
    u32 size;
    u16 type;
    u8 tag[2];
};

#pragma thumb on

void DWC_IsSendableReliable(s32 p0) {
    ((s32 (*)())DWCi_IsSendableReliable)(p0, 1);
}

BOOL DWCi_IsSendableReliable(u8 aid, s32 type) {
    if (((BOOL (*)(u8))DWCi_IsError)(aid) || (type == 1 && !DWC_IsValidAID(aid))) {
        return FALSE;
    }
    if (!DWCi_IsAidConnected(aid)) {
        return FALSE;
    }
    if (DWCi_GetSendState(aid) == 1) {
        return FALSE;
    }
    if (((s32 (*)(u8))DWCi_GetFreeSendBufSize)(aid) < DWCi_GetRequiredSendBufSize(type)) {
        return FALSE;
    }
    if (DWCi_IsSendQueueWritable()) {
        return TRUE;
    }
    return FALSE;
}

void DWC_SendReliable(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)())DWCi_SendReliable)(1, p0, p1, p2);
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

#pragma thumb on

BOOL DWCi_SendReliable(s32 type, u8 aid, void *buf, s32 size) {
    DWCTransConnection *c;
    s32 n;
    u32 total;
    W33Hdr hdr;

    c = (DWCTransConnection *)DWCi_GetTransConnection(aid);
    if (!DWCi_IsSendableReliable(aid, type)) {
        return FALSE;
    }
    c->sendState = 1;
    c->sendBuf = buf;
    c->sentSize = 0;
    c->sendSize = size;
    DWCi_EncodeTransHeader((u8 *)&hdr, type, size);
    DWCi_SendGt2(aid, &hdr, 8, 1);
    n = (*(DWCTransWork * *)sTransWork_dwc_transport)->maxPartSize;
    if (size <= n) {
        n = size;
    }
    if (n > ((s32 (*)(u8))DWCi_GetFreeSendBufSize)(aid)) {
        return TRUE;
    }
    DWCi_SendGt2(aid, buf, n, 1);
    c->sentSize += n;
    total = c->sendSize;
    if (c->sentSize == total) {
        c->sendState = 0;
        c->sendBuf = NULL;
        c->sentSize = 0;
        c->sendSize = 0;
        if ((*(DWCTransWork * *)sTransWork_dwc_transport)->sendCallback && type == 1) {
            (*(DWCTransWork * *)sTransWork_dwc_transport)->sendCallback(total, aid, (*(DWCTransWork * *)sTransWork_dwc_transport)->sendParam);
        }
    }
    return TRUE;
}

s32 DWC_SendUnreliable(s32 p0, s32 p1, s32 p2) {
    s32 t0 = DWCi_IsError();
    if (t0 != 0) {
        return 0;
    }
    s32 t1 = DWC_IsValidAID(p0);
    if (t1 == 0) {
        return 0;
    }
    if ((s32)p2 > 0x5b6) {
        return 0;
    }
    s32 t2 = ((s32 (*)())DWC_GetMyAID)(0x5b6);
    ((s32 (*)())DWCi_SendUnreliable)(t2, p0, p1, p2, 1);
    s32 t3 = *(u32 *)sTransWork_dwc_transport;
    s32 t4 = *(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x700);
    if (t4 != 0) {
        ((s32 (*)())t4)(p2, p0, *(u32 *)((u8 *)t3 + 0x710), t4);
    }
    return 1;
}

u32 DWC_SendUnreliableBitmap(u32 mask, const void *buf, s32 size) {
    u8 i;
    u32 conn;
    u32 bit;
    u32 single;
    u32 multi;

    conn = 0;
    for (i = 0; i < 32; i++) {
        if (DWCi_GetGT2ConnectionByAid(i)) {
            conn |= 1 << i;
        }
    }
    single = mask & conn & ~(1 << DWC_GetMyAID());
    multi = mask & ~conn & ~(1 << DWC_GetMyAID());
    for (i = 0; i < 32; i++) {
        bit = (i != 0) ? (1 << i) : 1;
        if (single & bit) {
            if (!DWC_SendUnreliable(i, (s32)buf, size)) {
                mask &= ~bit;
            }
        }
    }
    if (multi) {
        if (!DWCi_SendUnreliableByHost(multi, buf, size)) {
            mask &= ~multi;
        }
    }
    return mask;
}

s32 DWC_SetRecvBuffer(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)())DWCi_GetTransConnection)();
    s32 t1 = DWCi_GetRecvState(p0);
    if (t1 == 2) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x4) = p1;
    *(u32 *)((u8 *)t0 + 0x8) = p2;
    *(u8 *)((u8 *)t0 + 0x1d) = 1;
    *(u32 *)((u8 *)t0 + 0x10) = 0;
    *(u32 *)((u8 *)t0 + 0x18) = 0;
    return 1;
}

BOOL DWC_Ping(u8 aid) {
    void *p;
    if (((BOOL (*)(u8))DWCi_IsError)(aid)) {
        return FALSE;
    }
    p = DWCi_GetGT2ConnectionByAid(aid);
    if (aid == DWC_GetMyAID() || p == NULL || gt2GetConnectionState(p) != 1) {
        return FALSE;
    }
    ((void (*)(void *))gt2Ping)(p);
    return TRUE;
}

s32 DWC_SetUserSendCallback(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)sTransWork_dwc_transport;
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x700) = p0;
    *(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x710) = p1;
    return 1;
}

s32 DWC_SetUserRecvCallback(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)sTransWork_dwc_transport;
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x704) = p0;
    *(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x714) = p1;
    return 1;
}

s32 DWC_SetUserRecvTimeoutCallback(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)sTransWork_dwc_transport;
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x708) = p0;
    *(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x718) = p1;
    return 1;
}

s32 DWC_SetUserPingCallback(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)sTransWork_dwc_transport;
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x70c) = p0;
    *(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x71c) = p1;
    return 1;
}

void DWCi_EncodeTransHeader(u8 *p0, s32 p1, s32 p2) {
    strncpy(((u8 *)p0 + 0x6), data_0210eee4, 2);
    *(u16 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)p0 = p2;
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

#pragma thumb on

u16 DWCi_GetTransHeaderType(const void *buf) {
    DWCTransHeader hdr;
    MI_CpuCopy8(buf, &hdr, 8);
    if (memcmp(hdr.mark, data_0210eee4, 2) == 0) {
        return hdr.type;
    }
    return 0;
}

s32 DWCi_GetRequiredSendBufSize(s32 type) {
    s32 n;
    switch (type) {
    case 2:
        return 0x24;
    case 3:
        return 0xc;
    case 4:
        n = DWCi_NodeInfoList_GetCount() - 1;
        if (n == 0) {
            return 0x10;
        }
        return n * 0x18 + 0x10;
    }
    return 8;
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

#pragma thumb on

BOOL DWC_SetRecvTimeoutTime(u8 aid, u32 v) {
    if ((*(DWCTransWork * *)sTransWork_dwc_transport) == NULL) {
        return FALSE;
    }
    (*(DWCTransWork * *)sTransWork_dwc_transport)->connections[aid].recvTimeoutMs = v;
    *(u64 *)((u32 *)&(*(DWCTransWork * *)sTransWork_dwc_transport)->connections[aid].recvTimeoutTick) = OS_GetTick();
    return TRUE;
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

#pragma thumb on

BOOL DWCi_SetKeepAliveTimeout(u32 v) {
    if ((*(DWCTransWork * *)sTransWork_dwc_transport) == NULL || v == 0) {
        return FALSE;
    }
    (*(DWCTransWork * *)sTransWork_dwc_transport)->keepAliveTimeoutMs = v;
    return TRUE;
}

s32 DWCi_GetKeepAliveTimeout(void) {
    s32 t0 = *(u32 *)sTransWork_dwc_transport;
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x724);
    }
    return 0;
}

void DWCi_InitTransport(s32 p0) {
    *(u32 *)sTransWork_dwc_transport = p0;
    MI_CpuFill8((void *)p0, 0, 0x728);
    *(u16 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x720) = 0x5b9;
    ((s32 (*)())DWCi_SetKeepAliveTimeout)(0x4e20, 0x5b9);
    DWCi_InitSendQueue();
}

void DWCi_RecvPacket(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = *(u32 *)sTransWork_dwc_transport;
    if (t0 != 0) {
        if ((s32)p1 != 0) {
            if ((s32)p2 != 0) {
                ((s32 (*)())DWCi_UpdateLastRecvTick)(p0, t0);
                if ((s32)p3 != 0) {
                    DWCi_RecvReliable((void *)p0, (const void *)p1, p2);
                    return;
                }
                DWCi_RecvUnreliable((void *)p0, (u8 *)p1, p2);
            }
        }
    }
}

void DWCi_RecvPing(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x70c);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())DWCi_GetConnectionAid)(p0, t0);
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x70c))(p1, t1, *(u32 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x71c));
    }
}

void DWCi_TransportProcess(void) {
    u8 *list;
    s32 n;
    u32 timeout;
    u32 iv;
    void (*cb)(u8, u32);
    s32 i;
    DWCTransWork *t;

    if ((*(DWCTransWork * *)sTransWork_dwc_transport) == NULL) {
        return;
    }
    n = DWC_GetAIDList(&list);
    {
        u64 now;
        u8 aid;
        now = OS_GetTick();
        timeout = DWCi_GetKeepAliveTimeout();
        if (DWC_IsServerMyself() || (DWCi_IsServerDownStatus() && DWCi_IsSelfHost())) {
            for (i = 0; i < n; i++) {
                aid = list[i];
                if (aid != DWC_GetMyAID()) {
                    if ((u32)((now - ((DWCTransConnection * (*)(u8))DWCi_GetTransConnection)(aid)->lastRecvTick) * 64 / 0x82ea) > timeout) {
                        DWCi_CloseConnectionHardByAid(aid);
                        DWCi_SendAidBitmapToClients(1);
                    }
                }
            }
        } else {
            aid = ((u8 (*)(void))DWCi_GetServerAid)();
            if (aid != 0xff && aid != DWC_GetMyAID()) {
                if ((u32)((now - ((DWCTransConnection * (*)(u8))DWCi_GetTransConnection)(aid)->lastRecvTick) * 64 / 0x82ea) > timeout) {
                    DWCi_CloseConnectionHardByAid(aid);
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        u64 now;
        DWCTransConnection *c;
        u8 aid;
        s32 sz;
        s32 len;
        aid = list[i];
        DWCi_FlushSendQueue();
        if (DWC_IsValidAID(aid)) {
            now = OS_GetTick();
            c = ((DWCTransConnection * (*)(u8))DWCi_GetTransConnection)(aid);
            t = (*(DWCTransWork * *)sTransWork_dwc_transport);
            if ((cb = t->recvTimeoutCallback) != NULL && (iv = c->recvTimeoutMs) != 0) {
                if ((u32)((now - c->recvTimeoutTick) * 64 / 0x82ea) > iv) {
                    cb(aid, t->recvTimeoutParam);
                    c->recvTimeoutTick = now;
                }
            }
        }
        if (aid != DWC_GetMyAID() && DWCi_GetSendState(aid) == 1) {
            c = ((DWCTransConnection * (*)(u8))DWCi_GetTransConnection)(aid);
            len = c->sendSize - c->sentSize;
            sz = (*(DWCTransWork * *)sTransWork_dwc_transport)->maxPartSize;
            if (len <= sz) {
                sz = len;
            }
            if (((s32 (*)(u8))DWCi_GetFreeSendBufSize)(aid) >= sz) {
                DWCi_SendGt2(aid, c->sendBuf + c->sentSize, sz, 1);
                c->sentSize += sz;
                if (c->sentSize == c->sendSize) {
                    len = c->sendSize;
                    c->sendState = 0;
                    c->sendBuf = NULL;
                    c->sentSize = 0;
                    c->sendSize = 0;
                    {
                        DWCTransWork *t2 = (*(DWCTransWork * *)sTransWork_dwc_transport);
                        if (t2->sendCallback != NULL) {
                            t2->sendCallback(len, aid, t2->sendParam);
                        }
                    }
                }
            }
        }
    }
}

void DWCi_ClearTransConnection(s32 p0) {
    s32 t0 = *(u32 *)sTransWork_dwc_transport;
    if (t0 != 0) {
        *(u32 *)((u8 *)(t0 + ((s32)p0 * 0x38)) + 0xc) = 0;
        *(u32 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x10) = 0;
        *(u32 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x14) = 0;
        *(u32 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x18) = 0;
        *(u8 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x1c) = 0;
        *(u32 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x4) = 0;
        *(u32 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x8) = 0;
        *(u8 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x1d) = 0;
        *(u16 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x22) = 0;
    }
}

void DWCi_ShutdownTransport(void) {
    *(u32 *)sTransWork_dwc_transport = 0;
    ((s32 (*)())DWCi_FreeSendQueue)(sTransWork_dwc_transport, 0);
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

#pragma thumb on

void DWCi_ResetLastRecvTick(u8 aid) {
    u64 t = OS_GetTick();
    *(u64 *)((u32 *)&((DWCTransConnection * (*)(u8))DWCi_GetTransConnection)(aid)->lastRecvTick) = t;
}

s32 DWCi_GetTransConnection(s32 p0) {
    return (*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38));
}

s32 DWCi_GetSendState(s32 p0) {
    return *(u8 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x1c);
}

s32 DWCi_GetRecvState(s32 p0) {
    return *(u8 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x1d);
}

void DWCi_SendGt2(u8 aid, const void *buf, s32 size, s32 flag) {
    void *p = DWCi_GetGT2ConnectionByAid(aid);
    if (flag) {
        if (!((BOOL (*)(void))DWCi_FlushSendQueue)() || gt2Send(p, buf, size, flag)) {
            if (!DWCi_PushSendQueue((u32)p, buf, size)) {
                DWCi_SetError(6, -0x17d5e);
            }
        }
    } else {
        gt2Send(p, buf, size, flag);
    }
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

void DWCi_SendUnreliable(u8 type, u8 aid, const void *buf, s32 size, s32 mode) {
    s32 relay = 0;
    void *p = DWCi_GetGT2ConnectionByAid(aid);
    u8 *pkt;
    if (p == NULL) {
        if (DWC_IsServerMyself()) {
            return;
        }
        p = DWCi_GetGT2ConnectionByAid(((DWCMatchSynNode * (*)(s32))DWCi_NodeInfoList_GetByIndex)(0)->attemptUserData[2]);
        if (p == NULL) {
            return;
        }
        relay = 1;
    }
    if (mode == 1 && relay == 1) {
        pkt = ((void * (*)(s32, u32))DWC_Alloc)(4, size + 8);
        if (pkt == NULL) {
            return;
        }
        strncpy(pkt, data_0210eee8, 3);
        pkt[3] = type;
        *(u32 *)(pkt + 4) = 1 << aid;
        MI_CpuCopy8(buf, pkt + 8, size);
        gt2Send(p, pkt, size + 8, 0);
        if (pkt != NULL) {
            ((void (*)(s32, void *, u32))DWC_Free)(4, pkt, 0);
        }
        return;
    }
    gt2Send(p, buf, size, 0);
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

BOOL DWCi_SendUnreliableByHost(u32 mask, const void *buf, s32 size) {
    void *p = NULL;
    DWCMatchSynNode *ent;
    u8 *pkt;
    u8 i;
    if (DWCi_IsError()) {
        return (BOOL)p;
    }
    if (DWC_IsServerMyself() == 1) {
        return (BOOL)p;
    }
    if (size > (*(DWCTransWork * *)sTransWork_dwc_transport)->maxPartSize - 8) {
        return (BOOL)p;
    }
    ent = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByIndex(0);
    if (ent != NULL) {
        p = DWCi_GetGT2ConnectionByAid(ent->attemptUserData[2]);
    }
    if (ent == NULL || p == NULL) {
        return FALSE;
    }
    pkt = ((void * (*)(s32, u32))DWC_Alloc)(4, size + 8);
    if (pkt == NULL) {
        return FALSE;
    }
    strncpy(pkt, data_0210eee8, 3);
    pkt[3] = DWC_GetMyAID();
    *(u32 *)(pkt + 4) = mask;
    MI_CpuCopy8(buf, pkt + 8, size);
    gt2Send(p, pkt, size + 8, 0);
    if (pkt != NULL) {
        ((void (*)(s32, void *, u32))DWC_Free)(4, pkt, 0);
    }
    if ((*(DWCTransWork * *)sTransWork_dwc_transport)->sendCallback != NULL) {
        for (i = 0; i < 32; i++) {
            if ((1 << i) & mask) {
                (*(DWCTransWork * *)sTransWork_dwc_transport)->sendCallback(size, i, (*(DWCTransWork * *)sTransWork_dwc_transport)->sendParam);
            }
        }
    }
    return TRUE;
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

#pragma thumb on

void DWCi_RecvReliable(void *p, const void *buf, s32 size) {
    u8 aid = ((u8 (*)(void *))DWCi_GetConnectionAid)(p);
    u16 type;
    if (aid == 0xff) {
        DWCi_SetError(6, -0x17d68);
        return;
    }
    switch (DWCi_GetRecvState(aid)) {
    case 0:
        type = DWCi_GetTransHeaderType(buf);
        if (type >= 2 && type < 5) {
            DWCi_RecvReliableHeader(aid, buf, size);
        }
        break;
    case 1:
        DWCi_RecvReliableHeader(aid, buf, size);
        break;
    case 2:
        DWCi_RecvReliableBody(aid, buf, size);
        break;
    case 3:
        DWCi_RecvReliableSystemData(aid, buf, size);
        break;
    case 4:
        (*(DWCTransWork * *)sTransWork_dwc_transport)->connections[aid].recvState = 1;
        (*(DWCTransWork * *)sTransWork_dwc_transport)->connections[aid].receivedSize = 0;
        (*(DWCTransWork * *)sTransWork_dwc_transport)->connections[aid].recvSize = 0;
        break;
    default:
        DWCi_SetError(6, -0x17d4a);
        break;
    }
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

#pragma thumb on

void DWCi_RecvUnreliable(void *p, u8 *buf, s32 size) {
    u32 mask;
    W33RecvCb cb;
    s32 relay;
    s32 mine;
    u8 aid;
    u8 i;
    DWCTransConnection *conn;
    aid = ((u8 (*)(void *))DWCi_GetConnectionAid)(p);
    relay = 0;
    mine = 0;
    if (aid == 0xff) {
        DWCi_SetError(6, -0x17d68);
        return;
    }
    if ((u32)size >= 0x14 && strncmp(buf, data_0210eeec, 4) == 0) {
        DWCi_ProcessGT2MatchCommand(buf, size);
        return;
    }
    if (size >= 8 && memcmp(buf, data_0210eee8, 3) == 0) {
        relay = 1;
    }
    if (relay == 1) {
        aid = buf[3];
        MI_CpuCopy8(buf + 4, &mask, 4);
        if (DWC_IsServerMyself() == 0) {
            u8 me = DWC_GetMyAID();
            mine = 1;
            if (!(mask & (1 << me))) {
                return;
            }
        } else {
            for (i = 0; i < 32; i++) {
                if (mask & (1 << i)) {
                    if (i == DWC_GetMyAID()) {
                        mine = 1;
                    } else {
                        DWCi_SendUnreliable(aid, i, buf, size, 0);
                    }
                }
            }
        }
        if (!mine) {
            return;
        }
    }
    conn = &(*(DWCTransWork * *)sTransWork_dwc_transport)->connections[aid];
    if (relay == 1) {
        buf += 8;
        size -= 8;
    }
    if (conn->recvBuf != NULL && conn->recvBufSize >= size) {
        cb = (*(DWCTransWork * *)sTransWork_dwc_transport)->recvCallback;
        if (cb != NULL) {
            cb(aid, buf, size, (*(DWCTransWork * *)sTransWork_dwc_transport)->recvParam);
        }
        if ((*(DWCTransWork * *)sTransWork_dwc_transport)->recvTimeoutCallback != 0 && conn->recvTimeoutMs != 0) {
            *(u64 *)((u32 *)&conn->recvTimeoutTick) = OS_GetTick();
        }
    }
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

#pragma thumb on

void DWCi_RecvReliableHeader(u8 aid, const void *buf, s32 size) {
    DWCTransConnection *c = &(*(DWCTransWork * *)sTransWork_dwc_transport)->connections[aid];
    u16 type;
    W33Hdr hdr;
    c->prevRecvState = DWCi_GetRecvState(aid);
    type = DWCi_GetTransHeaderType(buf);
    switch (type) {
    case 0:
        break;
    case 1:
        if (size != 8) {
            return;
        }
        MI_CpuCopy8(buf, &hdr, 8);
        *(volatile u32 *)&hdr.size = hdr.size;
        c->recvSize = hdr.size;
        c->receivedSize = 0;
        if (c->recvBuf != NULL && c->recvBufSize >= c->recvSize) {
            c->recvState = 2;
        } else {
            c->recvState = 4;
        }
        break;
    case 2:
    case 3:
    case 4:
        c->recvState = 3;
        break;
    }
    c->recvType = type;
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

#pragma thumb on

void DWCi_RecvReliableBody(u8 aid, const void *buf, s32 size) {
    DWCTransConnection *c = &(*(DWCTransWork * *)sTransWork_dwc_transport)->connections[aid];
    s32 total;
    if (DWCi_GetRecvState(aid) == 2) {
        if (c->receivedSize + size > c->recvBufSize) {
            DWCi_SetError(6, -0x17d54);
            return;
        }
        MI_CpuCopy8(buf, (u8 *)c->recvBuf + c->receivedSize, size);
    }
    c->receivedSize += size;
    total = c->recvSize;
    if (c->receivedSize == total) {
        c->recvState = 1;
        c->receivedSize = 0;
        c->recvSize = 0;
        if ((*(DWCTransWork * *)sTransWork_dwc_transport)->recvCallback) {
            (*(DWCTransWork * *)sTransWork_dwc_transport)->recvCallback(aid, c->recvBuf, total, (*(DWCTransWork * *)sTransWork_dwc_transport)->recvParam);
        }
    }
    if ((*(DWCTransWork * *)sTransWork_dwc_transport)->recvTimeoutCallback && c->recvTimeoutMs) {
        *(u64 *)((u32 *)&c->recvTimeoutTick) = OS_GetTick();
    }
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

#pragma thumb on

void DWCi_RecvReliableSystemData(u8 aid, const void *buf, s32 size) {
    DWCTransConnection *c = (DWCTransConnection *)DWCi_GetTransConnection(aid);
    void *p;
    c->recvState = c->prevRecvState;
    switch (c->recvType) {
    case 2:
    case 3:
    case 4:
        p = ((void * (*)(s32, u32))DWC_Alloc)(4, size);
        if (p == NULL) {
            DWCi_SetError(9, -0x17ae9);
            return;
        }
        MI_CpuCopy8(buf, p, size);
        DWCi_ProcessMatchSyncPacket(aid, c->recvType, (s32)p);
        ((void (*)(s32, void *, u32))DWC_Free)(4, p, 0);
        break;
    }
}

s32 DWCi_GetFreeSendBufSize(void) {
    ((s32 (*)())DWCi_GetGT2ConnectionByAid)();
    s32 t0 = ((s32 (*)())gt2GetOutgoingBufferFreeSpace)();
    s32 v1 = (t0 - 0x207);
    if ((t0 - 0x207) <= 0) {
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset

/* per-aid record, 0x38 bytes */

#pragma thumb on

void DWCi_UpdateLastRecvTick(void *p) {
    u8 aid = ((u8 (*)(void *))DWCi_GetConnectionAid)(p);
    u64 t;
    if (aid < 32 && aid != DWC_GetMyAID()) {
        t = OS_GetTick();
        *(u64 *)((u32 *)&((DWCTransConnection * (*)(u8))DWCi_GetTransConnection)(aid)->lastRecvTick) = t;
    }
}

#pragma thumb reset

