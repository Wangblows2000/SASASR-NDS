#ifndef LIBS_DWC_TRANSPORT_DWC_TRANSPORT_H
#define LIBS_DWC_TRANSPORT_DWC_TRANSPORT_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCTransConnection DWCTransConnection;
typedef struct DWCTransHeader DWCTransHeader;
typedef struct DWCTransWork DWCTransWork;

#define DWC_TRANS_UNRELIABLE_MAX 0x5b6  /* limit of DWC_SendUnreliable */
#define DWC_TRANS_SEND_BUF_MARGIN 0x207 /* kept free in the GT2 buffer */

struct DWCTransConnection {
    /* 000 */ const u8 *sendBuf;
    /* 004 */ u8 *recvBuf;
    /* 008 */ s32 recvBufSize;
    /* 00c */ s32 sentSize;
    /* 010 */ s32 receivedSize;
    /* 014 */ s32 sendSize;  /* 0c, 14: the send side compares both */
    /* 018 */ s32 recvSize;
    /* 01c */ u8 sendState;  /* 1 = reliable send running */
    /* 01d */ u8 recvState;  /* DWCTransRecvState */
    /* 01e */ u8 prevRecvState;  /* restored after a system packet */
    /* 01f */ u8 pad_1f[3];
    /* 022 */ u16 recvType;  /* DWCTransType */
    /* 024 */ u64 recvTimeoutTick;
    /* 02c */ u32 recvTimeoutMs;  /* 0 = off */
    /* 030 */ u64 lastRecvTick;  /* any packet, for the keep alive check */
};

struct DWCTransHeader {
    /* 000 */ s32 size;  /* of the data, without this header */
    /* 004 */ u16 type;  /* DWCTransType */
    /* 006 */ u8 mark[2];  /* "DT" */
};

struct DWCTransWork {
    /* 000 */ DWCTransConnection connections[32];
    /* 700 */ void (*sendCallback)(s32 size, u8 aid, u32 param);
    /* 704 */ void (*recvCallback)(u8 aid, void *data, s32 size, u32 param);
    /* 708 */ void (*recvTimeoutCallback)(u8 aid, u32 param);
    /* 70c */ void (*pingCallback)(s32 latencyMs, u8 aid, u32 param);
    /* 710 */ u32 sendParam;
    /* 714 */ u32 recvParam;
    /* 718 */ u32 recvTimeoutParam;
    /* 71c */ u32 pingParam;
    /* 720 */ u16 maxPartSize;  /* 5b9 = 1465, size of one part of a reliable send */
    /* 722 */ u8 pad_722[0x2];
    /* 724 */ u32 keepAliveTimeoutMs;  /* 20000 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210eee4[];
extern u8 data_0210eee8[];
extern u8 data_0210eeec[];
extern u8 sTransWork_dwc_transport[];

void DWC_IsSendableReliable(s32 p0);
BOOL DWCi_IsSendableReliable(u8 aid, s32 type);
void DWC_SendReliable(s32 p0, s32 p1, s32 p2);
BOOL DWCi_SendReliable(s32 type, u8 aid, void *buf, s32 size);
s32 DWC_SendUnreliable(s32 p0, s32 p1, s32 p2);
u32 DWC_SendUnreliableBitmap(u32 mask, const void *buf, s32 size);
s32 DWC_SetRecvBuffer(s32 p0, s32 p1, s32 p2);
BOOL DWC_Ping(u8 aid);
s32 DWC_SetUserSendCallback(s32 p0, s32 p1);
s32 DWC_SetUserRecvCallback(s32 p0, s32 p1);
s32 DWC_SetUserRecvTimeoutCallback(s32 p0, s32 p1);
s32 DWC_SetUserPingCallback(s32 p0, s32 p1);
void DWCi_EncodeTransHeader(u8 *p0, s32 p1, s32 p2);
u16 DWCi_GetTransHeaderType(const void *buf);
s32 DWCi_GetRequiredSendBufSize(s32 type);
BOOL DWC_SetRecvTimeoutTime(u8 aid, u32 v);
BOOL DWCi_SetKeepAliveTimeout(u32 v);
s32 DWCi_GetKeepAliveTimeout(void);
void DWCi_InitTransport(s32 p0);
void DWCi_RecvPacket(s32 p0, s32 p1, s32 p2, s32 p3);
void DWCi_RecvPing(s32 p0, s32 p1);
void DWCi_TransportProcess(void);
void DWCi_ClearTransConnection(s32 p0);
void DWCi_ShutdownTransport(void);
void DWCi_ResetLastRecvTick(u8 aid);
s32 DWCi_GetTransConnection(s32 p0);
s32 DWCi_GetSendState(s32 p0);
s32 DWCi_GetRecvState(s32 p0);
void DWCi_SendGt2(u8 aid, const void *buf, s32 size, s32 flag);
void DWCi_SendUnreliable(u8 type, u8 aid, const void *buf, s32 size, s32 mode);
BOOL DWCi_SendUnreliableByHost(u32 mask, const void *buf, s32 size);
void DWCi_RecvReliable(void *p, const void *buf, s32 size);
void DWCi_RecvUnreliable(void *p, u8 *buf, s32 size);
void DWCi_RecvReliableHeader(u8 aid, const void *buf, s32 size);
void DWCi_RecvReliableBody(u8 aid, const void *buf, s32 size);
void DWCi_RecvReliableSystemData(u8 aid, const void *buf, s32 size);
s32 DWCi_GetFreeSendBufSize(void);
void DWCi_UpdateLastRecvTick(void *p);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_TRANSPORT_DWC_TRANSPORT_H */
