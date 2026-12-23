#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020ae3f0;

typedef struct {
    s32 sock;
} UnkStruct_020ae3f0;

BOOL CanReceiveOnSocket(s32 sock);
s32 recvfrom(s32 sock, void *buf, s32 len, s32 flags, UnkAddr_020ae3f0 *from, s32 *fromlen);
s32 GOAGetLastError(s32 sock);
BOOL gti2HandleConnectionReset(UnkStruct_020ae3f0 *o, u32 addr, u16 port);
BOOL gti2HandleHostUnreachable(UnkStruct_020ae3f0 *o, u32 addr, u16 port, s32 x);
void gti2SocketError(UnkStruct_020ae3f0 *o);
BOOL gti2HandleMessage(UnkStruct_020ae3f0 *o, u8 *buf, s32 len, u32 addr, u16 port);

#define NTOHS(x) ((u16)((u8)((x) >> 8) | (((x) << 8) & 0xff00)))

BOOL gti2ReceiveMessages(UnkStruct_020ae3f0 *o) {
    u8 buf[1500];
    UnkAddr_020ae3f0 from;
    s32 fromlen;
    s32 r;
    s32 e;

    while (CanReceiveOnSocket(o->sock)) {
        fromlen = 8;
        r = recvfrom(o->sock, buf, 1500, 0, &from, &fromlen);
        if (r == -1) {
            e = GOAGetLastError(o->sock);
            if (e == -15) {
                if (!gti2HandleConnectionReset(o, from.addr, NTOHS(from.port))) {
                    return FALSE;
                }
            } else if (e == -23) {
                if (!gti2HandleHostUnreachable(o, from.addr, NTOHS(from.port), 0)) {
                    return FALSE;
                }
            } else if (e != -35) {
                gti2SocketError(o);
                return FALSE;
            }
        } else {
            if (!gti2HandleMessage(o, buf, r, from.addr, NTOHS(from.port))) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
