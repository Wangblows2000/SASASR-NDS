#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020aef94;

typedef struct {
    s32 sock;
    u8 pad04[0x24];
    s32 f28;
    u8 pad2c[0x14];
    s32 f40;
} UnkStruct_020aef94;

void gti2MessageCheck(void **data, s32 *len);
BOOL CanSendOnSocket(s32 sock);
s32 sendto(s32 sock, void *data, s32 len, s32 flags, void *to, s32 tolen);
s32 GOAGetLastError(s32 sock);
BOOL gti2HandleConnectionReset(UnkStruct_020aef94 *o, u32 addr, u16 port);
BOOL gti2HandleHostUnreachable(UnkStruct_020aef94 *o, u32 addr, u16 port, s32 x);
void gti2SocketError(UnkStruct_020aef94 *o);
void *gti2SocketFindConnection(UnkStruct_020aef94 *o, u32 addr, u16 port);
BOOL gti2DumpCallback(UnkStruct_020aef94 *o, void *peer, u32 addr, u16 port, s32 a, void *data, s32 len, s32 b);

static inline void clr8(void *p) {
    ((u32 *)p)[0] = 0;
    ((u32 *)p)[1] = 0;
}

#define NTOHS(x) ((u16)((u8)((x) >> 8) | (((x) << 8) & 0xff00)))

BOOL gti2SocketSend(UnkStruct_020aef94 *o, u32 addr, u16 port, void *data, s32 len) {
    s32 r;

    gti2MessageCheck(&data, &len);
    if (o->f40 != 3 && !CanSendOnSocket(o->sock)) {
        return TRUE;
    }
    {
    UnkAddr_020aef94 sa = {0};
    sa.family = 2;
    sa.addr = addr;
    sa.port = NTOHS(port);
    r = sendto(o->sock, data, len, 0, &sa, 8);
    }
    if (r == -1) {
        r = GOAGetLastError(o->sock);
        if (r == -15) {
            if (!gti2HandleConnectionReset(o, addr, port)) {
                return FALSE;
            }
        } else if (r == -23) {
            if (!gti2HandleHostUnreachable(o, addr, port, 1)) {
                return FALSE;
            }
        } else if (r == -42 || r == -6) {
            return TRUE;
        } else if (r == -42 || r == -6) {
            return TRUE;
        } else if (r != -35) {
            gti2SocketError(o);
            return FALSE;
        }
    } else if (o->f28) {
        if (!gti2DumpCallback(o, gti2SocketFindConnection(o, addr, port), addr, port, 0, data, len, 1)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
