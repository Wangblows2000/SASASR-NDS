#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[8];
} SockAddr_020b09f4;

typedef struct {
    s32 sock;
    u8 pad[0xc0];
    u32 fc4;
} UnkStruct_020b09f4;

extern char sRecvBuffer_qr2[];
extern char data_021129bc[];
extern char data_021129e0[];
extern char data_02112a20[];
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void gsDebugBinary(s32 type, s32 cat, s32 level, const void *buf, s32 len);
BOOL CanReceiveOnSocket(s32 sock);
s32 recvfrom(s32 sock, void *buf, s32 len, s32 flags, void *from, s32 *fromlen);
void qr2_parse_queryA(UnkStruct_020b09f4 *c, void *buf, s32 len, void *from);

void qr2_check_queries(UnkStruct_020b09f4 *c) {
    SockAddr_020b09f4 from;
    s32 fromlen;
    s32 n;
    fromlen = 8;
    if (c->fc4 == 0 || !CanReceiveOnSocket(c->sock)) {
        return;
    }
    do {
        n = recvfrom(c->sock, sRecvBuffer_qr2, 0xff, 0, &from, &fromlen);
        if (n != -1) {
            sRecvBuffer_qr2[n] = 0;
            gsDebugFormat(3, 0, 0x10, data_021129bc, n);
            gsDebugBinary(3, 0, 0x20, sRecvBuffer_qr2, n);
            qr2_parse_queryA(c, sRecvBuffer_qr2, n, &from);
        } else if (n == 0) {
            gsDebugFormat(3, 0, 0x10, data_021129e0, n);
        } else {
            gsDebugFormat(3, 0, 0x10, data_02112a20, n);
        }
    } while (CanReceiveOnSocket(c->sock));
}

#pragma thumb reset
