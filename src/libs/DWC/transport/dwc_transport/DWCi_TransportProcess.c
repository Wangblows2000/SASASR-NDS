#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 *buf;            /* 0x00 */
    void *recvBuf;      /* 0x04 */
    s32 recvBufSize;    /* 0x08 */
    s32 done;           /* 0x0c */
    s32 unk10;          /* 0x10 */
    s32 total;          /* 0x14 */
    s32 unk18;          /* 0x18 */
    u8 busy;            /* 0x1c */
    u8 pad1D[7];
    u64 time;           /* 0x24 */
    u32 interval;       /* 0x2c */
    u64 time2;          /* 0x30 */
} UnkConn_0209a590;

typedef struct {
    UnkConn_0209a590 conn[32];                  /* 0x000 */
    void (*sendCb)(s32, u8, u32);               /* 0x700 */
    void (*recvCb)(void);                       /* 0x704 */
    void (*keepCb)(u8, u32);                    /* 0x708 */
    u8 pad70C[4];
    u32 sendArg;                                /* 0x710 */
    u32 recvArg;                                /* 0x714 */
    u32 keepArg;                                /* 0x718 */
    u8 pad71C[4];
    u16 maxSize;                                /* 0x720 */
} UnkTrans_0209a590;

extern UnkTrans_0209a590 *sTransWork_dwc_transport;

s32 DWC_GetAIDList(u8 **);
u64 OS_GetTick(void);
u32 DWCi_GetKeepAliveTimeout(void);
BOOL DWC_IsServerMyself(void);
BOOL DWCi_IsServerDownStatus(void);
BOOL DWCi_IsSelfHost(void);
u8 DWC_GetMyAID(void);
UnkConn_0209a590 *DWCi_GetTransConnection(u8);
void DWCi_CloseConnectionHardByAid(u8);
void DWCi_SendAidBitmapToClients(u32);
u8 DWCi_GetServerAid(void);
void DWCi_FlushSendQueue(void);
BOOL DWC_IsValidAID(u8);
s32 DWCi_GetSendState(u8);
s32 DWCi_GetFreeSendBufSize(u8);
void DWCi_SendGt2(u8, u8 *, s32, u32);

void DWCi_TransportProcess(void) {
    u8 *list;
    s32 n;
    u32 timeout;
    u32 iv;
    void (*cb)(u8, u32);
    s32 i;
    UnkTrans_0209a590 *t;

    if (sTransWork_dwc_transport == NULL) {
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
                    if ((u32)((now - DWCi_GetTransConnection(aid)->time2) * 64 / 0x82ea) > timeout) {
                        DWCi_CloseConnectionHardByAid(aid);
                        DWCi_SendAidBitmapToClients(1);
                    }
                }
            }
        } else {
            aid = DWCi_GetServerAid();
            if (aid != 0xff && aid != DWC_GetMyAID()) {
                if ((u32)((now - DWCi_GetTransConnection(aid)->time2) * 64 / 0x82ea) > timeout) {
                    DWCi_CloseConnectionHardByAid(aid);
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        u64 now;
        UnkConn_0209a590 *c;
        u8 aid;
        s32 sz;
        s32 len;
        aid = list[i];
        DWCi_FlushSendQueue();
        if (DWC_IsValidAID(aid)) {
            now = OS_GetTick();
            c = DWCi_GetTransConnection(aid);
            t = sTransWork_dwc_transport;
            if ((cb = t->keepCb) != NULL && (iv = c->interval) != 0) {
                if ((u32)((now - c->time) * 64 / 0x82ea) > iv) {
                    cb(aid, t->keepArg);
                    c->time = now;
                }
            }
        }
        if (aid != DWC_GetMyAID() && DWCi_GetSendState(aid) == 1) {
            c = DWCi_GetTransConnection(aid);
            len = c->total - c->done;
            sz = sTransWork_dwc_transport->maxSize;
            if (len <= sz) {
                sz = len;
            }
            if (DWCi_GetFreeSendBufSize(aid) >= sz) {
                DWCi_SendGt2(aid, c->buf + c->done, sz, 1);
                c->done += sz;
                if (c->done == c->total) {
                    len = c->total;
                    c->busy = 0;
                    c->buf = NULL;
                    c->done = 0;
                    c->total = 0;
                    {
                        UnkTrans_0209a590 *t2 = sTransWork_dwc_transport;
                        if (t2->sendCb != NULL) {
                            t2->sendCb(len, aid, t2->sendArg);
                        }
                    }
                }
            }
        }
    }
}

#pragma thumb reset
