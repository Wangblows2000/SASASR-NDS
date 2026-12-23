#include <nitro/types.h>
#include "libs/GameSpy/gt2/gt2Main.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gt2/gt2Callback.h"
#include "libs/GameSpy/gt2/gt2Connection.h"
#include "libs/GameSpy/gt2/gt2Message.h"
#include "libs/GameSpy/gt2/gt2Socket.h"
#include "libs/GameSpy/gt2/gt2Utility.h"
#include "libs/GameSpy/types.h"

#pragma thumb on

s32 gt2CreateSocket(void *out, const char *host, s32 sz1, s32 sz2, s32 a4) {
    return gti2CreateSocket(out, host, sz1, sz2, a4, 0);
}

void gt2CloseSocket(s32 p0) {
    ((s32 (*)())gt2CloseAllConnectionsHard)();
    gti2CloseSocket((u8 *)p0);
}

void gt2Think(s32 p0) {
    s32 t0 = ((s32 (*)())gti2ReceiveMessages)();
    if (t0 != 0) {
        s32 t1 = gti2SocketConnectionsThink((UnkStruct_020af11c *)p0);
        if (t1 != 0) {
            gti2FreeClosedConnections((UnkStruct_020af148 *)p0);
        }
    }
}

void gt2Listen(void) {
    ((s32 (*)())gti2Listen)();
}

void gt2Accept(void) {
    ((s32 (*)())gti2AcceptConnection)();
}

void gt2Reject(void) {
    ((s32 (*)())gti2RejectConnection)();
}

int gt2Connect(void *ctx, Conn_020ad554 **out, const char *url, s32 a3, s32 a4, s32 a5, s32 a6, BOOL block) {
    Conn_020ad554 *c;
    u32 ip;
    u16 port;
    u32 h;
    int r;
    BOOL done;
    if (!gt2StringToAddress(url, &ip, &port) || ip == 0 || port == 0)
        return 4;
    h = ((ip >> 24) & 0xff) | ((ip >> 8) & 0xff00) | ((ip << 8) & 0xff0000) | ((ip << 24) & 0xff000000);
    if ((h & 0xe0000000) == 0xe0000000)
        return 4;
    r = ((int (*)(void *, Conn_020ad554 **, u32, u16))gti2NewOutgoingConnection)(ctx, &c, ip, port);
    if (r != 0)
        return r;
    c->f20 = a5;
    r = gti2StartConnectionAttempt((W37Ctx *)c, (void *)a3, a4, (GT2ConnectionCallbacks *)a6);
    if (r != 0) {
        gti2FreeSocketConnection((UnkStruct_020aef28 *)c);
        return r;
    }
    if (!block) {
        if (out != 0)
            *out = c;
        return 0;
    }
    c->busy++;
    do {
        gt2Think((s32)ctx);
        done = TRUE;
        if (c->state < 5)
            done = FALSE;
        if (!done)
            ((void (*)(s32))msleep)(1);
    } while (!done);
    c->busy--;
    if (c->state == 5)
        *out = c;
    return c->result;
}

s32 gt2Send(UnkStruct_020ad644 *o, u8 *data, s32 len, s32 a3) {
    if (o->state != 5) return 8;
    gti2MessageCheck((u8 *)&data, (u8 *)&len);
    if (a3 != 0 && o->ctx->mode == 2) {
        u16 hdr;
        u8 *d = (u8 *)&hdr;
        d[0] = data[0];
        d[1] = data[1];
        if (len != hdr + o->ctx->extra) return 9;
    }
    if (ArrayLength((u8 *)o->list98) != 0) {
        gti2SendFilterCallback((UnkStruct_020acfc0 *)o, 0, (s32)data, len, a3);
        return 0;
    }
    if (((BOOL (*)(UnkStruct_020ad644 *, u8 *, s32, s32))gti2Send)(o, data, len, a3)) return 0;
    return 10;
}

void gt2Ping(void) {
    ((s32 (*)())gti2SendPing)();
}

void gt2CloseConnectionHard(s32 p0) {
    gti2CloseConnection((GTI2Connection *)p0, 1);
}

void gt2CloseAllConnectionsHardMap(u8 *p0) {
    gt2CloseConnectionHard(*(u32 *)p0);
}

void gt2CloseAllConnectionsHard(u8 *p0) {
    if (*(u32 *)sIsClosingAll_gt2Main != 1) {
        *(u32 *)sIsClosingAll_gt2Main = 1;
        TableMapSafe((HashImplementation *)*(u32 *)((u8 *)p0 + 0xc), (u32)gt2CloseAllConnectionsHardMap, 0);
        *(u32 *)sIsClosingAll_gt2Main = 0;
    }
}

s32 gt2GetConnectionState(UnkStruct_020ad734 *p) {
    s32 s = p->state;
    if (s < 5) {
        return 0;
    }
    if (s == 5) {
        return 1;
    }
    if (s == 6) {
        return 2;
    }
    return 3;
}

s32 gt2GetRemoteIP(u8 *p0) {
    return *(u32 *)p0;
}

s32 gt2GetRemotePort(u8 *p0) {
    return *(u16 *)((u8 *)p0 + 0x4);
}

s32 gt2GetLocalIP(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x4);
}

s32 gt2GetLocalPort(u8 *p0) {
    return *(u16 *)((u8 *)p0 + 0x8);
}

s32 gt2GetOutgoingBufferSize(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x54);
}

s32 gt2GetOutgoingBufferFreeSpace(u8 *p0) {
    return (*(u32 *)((u8 *)p0 + 0x54) - *(u32 *)((u8 *)p0 + 0x58));
}

s32 gt2GetSocketSOCKET(u8 *p0) {
    return *(u32 *)p0;
}

void gt2SetUnrecognizedMessageCallback(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x30) = p1;
}

void gt2SetConnectionData(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x40) = p1;
}

s32 gt2GetConnectionData(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x40);
}

#pragma thumb reset

