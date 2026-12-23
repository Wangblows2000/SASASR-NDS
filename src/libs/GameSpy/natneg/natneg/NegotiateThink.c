#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} Addr_020b013c;

typedef void (*Cb_020b013c)(s32 a, s32 b, void *res, s32 c);

typedef struct {
    s32 sock;           /* 0x00 */
    s32 gameSock;       /* 0x04 */
    s32 f8;             /* 0x08 */
    u8 padC[4];
    s32 state;          /* 0x10 */
    u8 pad14[0x24 - 0x14];
    s32 retries;        /* 0x24 */
    s32 maxRetries;     /* 0x28 */
    u32 sendTime;       /* 0x2c */
    u32 peerIp;         /* 0x30 */
    u16 peerPort;       /* 0x34 */
    u8 pad36[0x3c - 0x36];
    Cb_020b013c cb;     /* 0x3c */
    s32 cbArg3;         /* 0x40 */
    s32 cbArg0;         /* 0x44 */
    s32 cbArg1;         /* 0x48 */
    u8 result[4];       /* 0x4c */
} Neg_020b013c;

typedef struct {
    u8 pad0[0x1c];
    s32 f1c;            /* 0x1c */
} Glob_020b013c;

#define SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))

extern Glob_020b013c sStatics_natneg;
extern s32 sData_natneg[];
extern char data_021119a8[];
extern u8 sRecvBuffer_natneg[];
extern char data_021119c8[];
extern char data_021119e0[];
extern char data_021119f4[];
extern char data_02111a00[];

s32 NatDetectionThink(s32 h);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void RemoveNegotiator(Neg_020b013c *n);
BOOL CanReceiveOnSocket(s32 sock);
s32 recvfrom(s32 sock, void *buf, s32 len, s32 flags, Addr_020b013c *from, s32 *fromlen);
s32 GOAGetLastError(s32 sock);
void NNProcessData(u8 *buf, s32 len, Addr_020b013c *from);
u32 current_time(void);
void StartReport(Neg_020b013c *n, s32 err, s32 sock, Addr_020b013c *addr);
void SendInitPackets(Neg_020b013c *n);
void SendPingPacket(Neg_020b013c *n);
void SendReportPacket(Neg_020b013c *n);
void NNCancel(s32 a);

void NegotiateThink(Neg_020b013c *n) {
    Addr_020b013c from;
    s32 fromlen;
    Addr_020b013c addr;
    s32 len;

    fromlen = 8;
    if (sStatics_natneg.f1c != 0) {
        sStatics_natneg.f1c = NatDetectionThink(sData_natneg[2]);
        sStatics_natneg.f1c = NatDetectionThink(sData_natneg[1]);
    }
    if (n == NULL)
        return;
    if (n->state == 4) {
        gsDebugFormat(7, 2, 8, data_021119a8);
        RemoveNegotiator(n);
        return;
    }
    if (n->sock != -1 && CanReceiveOnSocket(n->sock)) do {
        len = recvfrom(n->sock, sRecvBuffer_natneg, 0x200, 0, &from, &fromlen);
        if (len == -1) {
            gsDebugFormat(7, 0, 8, data_021119c8, GOAGetLastError(n->sock));
            break;
        }
        NNProcessData(sRecvBuffer_natneg, len, &from);
    } while (n->state != 4 && n->sock != -1 && CanReceiveOnSocket(n->sock));
    if ((n->state == 0 || n->state == 2) && current_time() > n->sendTime) {
        if (n->retries > n->maxRetries) {
            gsDebugFormat(7, 0, 8, data_021119e0);
            if (n->state == 0)
                StartReport(n, 2, -1, 0);
            else
                StartReport(n, 3, -1, 0);
        } else {
            n->retries++;
            if (n->state == 0)
                SendInitPackets(n);
            else
                SendPingPacket(n);
            gsDebugFormat(7, 0, 8, data_021119f4);
        }
    }
    if (n->state == 3 && current_time() > n->sendTime) {
        addr.family = 2;
        addr.port = SWAP16(n->peerPort);
        addr.addr = n->peerIp;
        if (n->gameSock == -1)
            StartReport(n, 0, n->sock, &addr);
        else
            StartReport(n, 0, n->gameSock, &addr);
    }
    if (n->state == 1 && current_time() > n->sendTime)
        StartReport(n, 1, -1, 0);
    if (n->state == 5 && current_time() > n->sendTime) {
        if (n->retries > n->maxRetries) {
            gsDebugFormat(7, 0, 8, data_02111a00);
            n->cb(n->cbArg0, n->cbArg1, n->result, n->cbArg3);
            if (n->gameSock == -1)
                n->sock = -1;
            NNCancel(n->f8);
            return;
        }
        SendReportPacket(n);
        n->retries++;
        n->sendTime = current_time() + 1000;
        gsDebugFormat(7, 0, 8, data_021119f4);
    }
}

#pragma thumb reset
