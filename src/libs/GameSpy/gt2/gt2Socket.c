#include <nitro/types.h>
#include "libs/GameSpy/gt2/gt2Socket.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gt2/gt2Buffer.h"
#include "libs/GameSpy/gt2/gt2Callback.h"
#include "libs/GameSpy/gt2/gt2Connection.h"
#include "libs/GameSpy/gt2/gt2Main.h"
#include "libs/GameSpy/gt2/gt2Message.h"
#include "libs/GameSpy/gt2/gt2Utility.h"
#include "libs/MSL/common/mem.h"

typedef struct UnkAddr_020aec2c UnkAddr_020aec2c;

struct UnkAddr_020aec2c {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
};

#pragma thumb on

u32 gti2ConnectionHash(UnkStruct_020aebc8 **pp, u32 n) {
    UnkStruct_020aebc8 *e = *pp;
    return (e->a * e->b) % n;
}

s32 gti2ConnectionCompare(UnkStruct_020aebdc **pa, UnkStruct_020aebdc **pb) {
    UnkStruct_020aebdc *a = *pa;
    UnkStruct_020aebdc *b = *pb;
    if (a->a != b->a) {
        return a->a - b->a;
    }
    return (s16)(a->b - b->b);
}

void gti2ConnectionFree(u8 *p0) {
    gti2ConnectionCleanup((u8 *)(*(u32 *)p0));
}

GTI2Connection *gti2SocketFindConnection(UnkStruct_020aec04 *c, s32 id, u16 port) {
    GTI2Connection key;
    GTI2Connection *pk;
    GTI2Connection **r;
    key.ip = id;
    key.port = port;
    pk = &key;
    r = (GTI2Connection **)TableLookup((u8 *)c->table, (s32)&pk);
    if (r != NULL) return *r;
    return NULL;
}

#define NTOHS(x) ((u16)((u8)((x) >> 8) | (((x) << 8) & 0xff00)))

s32 gti2CreateSocket(GTI2Socket **out, const char *host, s32 sz1, s32 sz2, s32 a4, s32 mode) {
    UnkAddr_020aec2c sa;
    u32 addr;
    s32 namelen;
    u16 port;
    GTI2Socket *c;

    SocketStartUp();
    if (sz2 == 0) {
        sz2 = 0x10000;
    }
    if (sz1 == 0) {
        sz1 = 0x10000;
    }
    if (!gt2StringToAddress(host, &addr, &port)) {
        return 4;
    }
    c = ((void * (*)(u32))gsimalloc)(sizeof(GTI2Socket));
    if (c == NULL) {
        return 1;
    }
    ((void (*)(void *, s32, u32))memset)(c, 0, sizeof(GTI2Socket));
    c->socket = -1;
    c->incomingBufferSize = sz2;
    c->outgoingBufferSize = sz1;
    c->socketErrorCallback = (gt2SocketErrorCallback)a4;
    c->connections = ((void * (*)(s32, s32, s32, void *, void *, s32))TableNew2)(4, 0x20, 2, gti2ConnectionHash, gti2ConnectionCompare, 0);
    if (c->connections == NULL) {
        gsifree((s32)c);
        return 1;
    }
    c->closedConnections = ((void * (*)(s32, s32, void *))ArrayNew)(4, 4, gti2ConnectionFree);
    if (c->closedConnections == NULL) {
        TableFree(c->connections);
        gsifree((s32)c);
        return 1;
    }
    c->socket = ((s32 (*)(s32, s32, s32))socket)(2, 2, 0);
    c->protocolType = mode;
    if (mode == 3) {
        c->protocolOffset = 0;
    } else {
        c->protocolOffset = mode;
    }
    if (c->socket == -1) {
        TableFree(c->connections);
        ArrayFree(c->closedConnections);
        gsifree((s32)c);
        return 3;
    }
    {
    { u32 *w = (u32 *)&sa; w[0] = 0; w[1] = 0; }
    sa.family = 2;
    sa.addr = addr;
    sa.port = NTOHS(port);
    if (mode != 3 && bind(c->socket, (const SOCSockAddrIn *)&sa, 8) == -1) {
        ((void (*)(s32))closesocket)(c->socket);
        TableFree(c->connections);
        ArrayFree(c->closedConnections);
        gsifree((s32)c);
        return 3;
    }
    namelen = 8;
    getsockname(c->socket, (u8 *)&sa, (u8 *)&namelen);
    c->ip = sa.addr;
    c->port = NTOHS(sa.port);
    }
    *out = c;
    return 0;
}

void gti2CloseSocket(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x1c) != 0) {
        *(u32 *)((u8 *)p0 + 0x14) = 1;
        return;
    }
    ((s32 (*)())closesocket)(*(u32 *)p0);
    TableFree((HashImplementation *)*(u32 *)((u8 *)p0 + 0xc));
    ArrayFree((DArrayImplementation *)*(u32 *)((u8 *)p0 + 0x10));
    gsifree((s32)p0);
    SocketShutDown();
}

void gti2Listen(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x20) = p1;
}

void gti2AllocateConnection(void) {
    gsimalloc(0xa0);
}

s32 gti2NewSocketConnection(GTI2Socket *m, void **out, u32 addr, u16 port) {
    GTI2Connection *p = NULL;

    if (gti2SocketFindConnection((UnkStruct_020aec04 *)m, addr, port)) {
        return 5;
    }
    p = ((GTI2Connection * (*)(void))gti2AllocateConnection)();
    if (p == NULL) {
        goto fail;
    }
    ((void (*)(void *, s32, u32))memset)(p, 0, sizeof(GTI2Connection));
    p->ip = addr;
    p->port = port;
    p->socket = m;
    p->startTime = current_time();
    p->lastSend = p->startTime;
    p->serialNumber = 0;
    p->expectedSerialNumber = 0;
    if (!gti2AllocateBuffer((u8 *)&p->incomingBuffer.buffer, m->incomingBufferSize)) {
        goto fail;
    }
    if (!gti2AllocateBuffer((u8 *)&p->outgoingBuffer.buffer, m->outgoingBufferSize)) {
        goto fail;
    }
    p->incomingBufferMessages = ArrayNew(0x10, 0x40, NULL);
    if (p->incomingBufferMessages == NULL) {
        goto fail;
    }
    p->outgoingBufferMessages = ArrayNew(0x10, 0x40, NULL);
    if (p->outgoingBufferMessages == NULL) {
        goto fail;
    }
    p->sendFilters = ArrayNew(4, 2, NULL);
    if (p->sendFilters == NULL) {
        goto fail;
    }
    p->receiveFilters = ArrayNew(4, 2, NULL);
    if (p->receiveFilters == NULL) {
        goto fail;
    }
    TableEnter(m->connections, &p);
    *out = gti2SocketFindConnection((UnkStruct_020aec04 *)m, addr, port);
    if (*out != NULL) {
        return 0;
    }
fail:
    if (p != NULL) {
        gsifree((s32)p->incomingBuffer.buffer);
        gsifree((s32)p->outgoingBuffer.buffer);
        if (p->incomingBufferMessages != NULL) {
            ArrayFree(p->incomingBufferMessages);
        }
        if (p->outgoingBufferMessages != NULL) {
            ArrayFree(p->outgoingBufferMessages);
        }
        if (p->sendFilters != NULL) {
            ArrayFree(p->sendFilters);
        }
        if (p->receiveFilters != NULL) {
            ArrayFree(p->receiveFilters);
        }
        gsifree((s32)p);
    }
    return 1;
}

void gti2FreeSocketConnection(UnkStruct_020aef28 *o) {
    s32 i;
    s32 n;
    if (o->unk14 != 0) return;
    if (o->depth != 0) return;
    if (o->state == 7) {
        n = ArrayLength((u8 *)o->ctx->list);
        for (i = 0; i < n; i++) {
            if (o == *((UnkStruct_020aef28 ** (*)(s32, s32))ArrayNth)(o->ctx->list, i)) {
                ArrayDeleteAt(o->ctx->list, i);
                return;
            }
        }
    } else {
        TableRemove((u8 *)o->ctx->table, (s32)&o);
    }
}

BOOL gti2SocketSend(GTI2Socket *o, u32 addr, u16 port, void *data, s32 len) {
    s32 r;

    gti2MessageCheck((u8 *)&data, (u8 *)&len);
    if (o->protocolType != 3 && !CanSendOnSocket(o->socket)) {
        return TRUE;
    }
    {
    SOCSockAddrIn sa = {0};
    sa.family = 2;
    sa.addr = addr;
    sa.port = NTOHS(port);
    r = sendto(o->socket, data, len, 0, &sa, 8);
    }
    if (r == -1) {
        r = ((s32 (*)(s32))GOAGetLastError)(o->socket);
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
            gti2SocketError((u8 *)o);
            return FALSE;
        }
    } else if (o->sendDumpCallback) {
        if (!gti2DumpCallback(o, gti2SocketFindConnection((UnkStruct_020aec04 *)o, addr, port), addr, port, 0, (s32)data, len, 1)) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 gti2SocketConnectionsThinkMap(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    s32 t1 = *(u32 *)p0;
    if (*(u32 *)((u8 *)*(u32 *)p0 + 0xc) != 7) {
        s32 t2 = gti2ConnectionThink(t1, t0);
        if (t2 == 0) {
            return 0;
        }
    }
    if (*(u32 *)((u8 *)t1 + 0xc) == 7) {
        if (*(u32 *)((u8 *)t1 + 0x14) == 0) {
            if (*(u32 *)((u8 *)t1 + 0x24) == 0) {
                gti2FreeSocketConnection((UnkStruct_020aef28 *)t1);
            }
        }
    }
    return 1;
}

BOOL gti2SocketConnectionsThink(UnkStruct_020af11c *c) {
    s32 now = current_time();
    if (((void * (*)(s32, void (*)(void), void *))TableMapSafe2)(c->table, ((void (*)(void))gti2SocketConnectionsThinkMap), &now) == NULL) return TRUE;
    return FALSE;
}

void gti2FreeClosedConnections(UnkStruct_020af148 *c) {
    s32 i;
    for (i = ArrayLength((u8 *)c->list) - 1; i >= 0; i--) {
        gti2FreeSocketConnection((UnkStruct_020aef28 *)*((GTI2Connection ** (*)(s32, s32))ArrayNth)(c->list, i));
    }
}

void gti2SocketError(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x18) == 0) {
        *(u32 *)((u8 *)p0 + 0x18) = 1;
        ((s32 (*)())gt2CloseAllConnectionsHard)(p0, 1);
        s32 t0 = gti2SocketErrorCallback((GTI2Socket *)p0);
        if (t0 != 0) {
            gti2CloseSocket(p0);
        }
    }
}

#pragma thumb reset

