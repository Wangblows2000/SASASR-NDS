#include <nitro/types.h>
#include "libs/GameSpy/gt2/gt2Connection.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gt2/gt2Auth.h"
#include "libs/GameSpy/gt2/gt2Callback.h"
#include "libs/GameSpy/gt2/gt2Message.h"
#include "libs/GameSpy/gt2/gt2Socket.h"
#include "libs/GameSpy/gt2/gt2Utility.h"
#include "libs/GameSpy/types.h"
#include "libs/MSL/common/mem.h"

typedef struct UnkStruct_020ad1ec_loc UnkStruct_020ad1ec_loc;

struct UnkStruct_020ad1ec_loc { u8 b[0x20]; };

#pragma thumb on

s32 gti2NewOutgoingConnection(s32 p0, u8 *p1) {
    s32 t0 = ((s32 (*)())gti2NewSocketConnection)();
    s32 v1 = t0;
    if (t0 == 0) {
        *(u32 *)((u8 *)*(u32 *)p1 + 0xc) = 0;
        *(u32 *)((u8 *)*(u32 *)p1 + 0x10) = 1;
        v1 = 0;
    }
    return v1;
}

s32 gti2NewIncomingConnection(s32 p0, u8 *p1) {
    s32 t0 = ((s32 (*)())gti2NewSocketConnection)();
    s32 v1 = t0;
    if (t0 == 0) {
        *(u32 *)((u8 *)*(u32 *)p1 + 0xc) = 2;
        *(u32 *)((u8 *)*(u32 *)p1 + 0x10) = 0;
        v1 = 0;
    }
    return v1;
}

BOOL gti2StartConnectionAttempt(W37Ctx *c, void *src, s32 len, GT2ConnectionCallbacks *cbs) {
    UnkStruct_020ad1ec_loc loc;
    gti2MessageCheck((u8 *)&src, (u8 *)&len);
    if (len > 0) {
        c->buf = ((void * (*)(s32))gsimalloc)(len);
        if (c->buf == NULL) return TRUE;
        memcpy(c->buf, src, len);
        c->bufLen = len;
    }
    if (cbs != NULL) {
        *(GT2ConnectionCallbacks *)&c->cb28 = *cbs;
    }
    gti2GetChallenge((u8 *)&loc);
    gti2GetResponse((u8 *)c + 0x68, (const u8 *)&loc);
    gti2SendClientChallenge((UnkStruct_020ae690 *)c, &loc);
    c->unkc = 0;
    return FALSE;
}

BOOL gti2AcceptConnection(GTI2Connection *c, GT2ConnectionCallbacks *cbs) {
    if (c->freeAtAcceptReject != 0) {
        c->freeAtAcceptReject = 0;
        return FALSE;
    }
    c->freeAtAcceptReject = 0;
    if (c->state != 4) return FALSE;
    gti2SendAccept((UnkStruct_020ae79c *)c);
    c->state = 5;
    if (cbs != NULL) {
        *(GT2ConnectionCallbacks *)&c->callbacks.connected = *cbs;
    }
    return TRUE;
}

void gti2RejectConnection(W37Ctx *c, void *src, s32 len) {
    c->unk14 = 0;
    if (c->unkc == 4) {
        gti2MessageCheck((u8 *)&src, (u8 *)&len);
        gti2SendReject((UnkStruct_020ae7dc *)c, src, len);
        c->unkc = 6;
    }
}

s32 gti2ConnectionSendData(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = gti2SocketSend((GTI2Socket *)*(u32 *)((u8 *)p0 + 0x8), *(u32 *)p0, *(u16 *)((u8 *)p0 + 0x4), (void *)p1, p2);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = ((s32 (*)())current_time)(t0);
    *(u32 *)((u8 *)p0 + 0x88) = t1;
    return 1;
}

BOOL gti2CheckTimeout(GTI2Connection *o, u32 now) {
    BOOL expired;
    if (o->state < 5) {
    expired = FALSE;
    if (o->initiated != 0) {
        if (o->timeout != 0 && now - o->startTime > o->timeout) expired = TRUE;
    } else if (o->state < 4 && now - o->startTime > 60000) {
        expired = TRUE;
    }
    if (expired) {
        gti2SendClosed((u8 *)o);
        gti2ConnectionClosed((UnkStruct_020ad468 *)o);
        if (!gti2ConnectedCallback((W36HtReq *)o, 6, 0, 0)) return FALSE;
    }
    }
    return TRUE;
}

BOOL gti2SendRetries(GTI2Connection *o, u32 now) {
    s32 i;
    s32 n = ArrayLength((u8 *)(s32)o->outgoingBufferMessages);
    for (i = 0; i < n; i++) {
        GTI2OutgoingBufferMessage *e = ArrayNth((DArrayImplementation *)(s32)o->outgoingBufferMessages, i);
        if (now - e->lastSend > 1000) {
            if (!gti2ResendMessage((UnkStruct_020aeb58 *)o, e)) return FALSE;
        }
    }
    return TRUE;
}

s32 gti2CheckPendingAck(s32 p0, s32 p1) {
    if (*(u32 *)((u8 *)p0 + 0x90) == 0) {
        return 1;
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0x94);
    s32 t1 = ((s32)p1 - *(u32 *)((u8 *)p0 + 0x94));
    if ((u32)t1 > (u32)0x64) {
        s32 t2 = ((s32 (*)())gti2SendAck)(p0, t1, t0);
        if (t2 == 0) {
            return 0;
        }
    }
    return 1;
}

s32 gti2CheckKeepAlive(s32 p0, s32 p1) {
    s32 t0 = ((s32)p1 - *(u32 *)((u8 *)p0 + 0x88));
    if ((u32)t0 > (u32)0x7530) {
        s32 t1 = ((s32 (*)())gti2SendKeepAlive)(p0, 0x7530, t0);
        if (t1 == 0) {
            return 0;
        }
    }
    return 1;
}

s32 gti2ConnectionThink(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())gti2CheckTimeout)();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = gti2CheckKeepAlive(p0, p1);
    if (t1 == 0) {
        return 0;
    }
    s32 t2 = gti2SendRetries((GTI2Connection *)p0, p1);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = gti2CheckPendingAck(p0, p1);
    if (t3 != 0) {
        return 1;
    }
    return 0;
}

void gti2CloseConnection(GTI2Connection *o, BOOL now) {
    if (now) {
        if (o->state < 7) {
            gti2ConnectionClosed((UnkStruct_020ad468 *)o);
            gti2SendClosed((u8 *)o);
            gti2ClosedCallback((W36HtReq *)o, 0);
            gti2FreeSocketConnection((UnkStruct_020aef28 *)o);
        }
    } else {
        o->state = 6;
        gti2SendClose((UnkStruct_020ae830 *)o);
    }
}

void gti2ConnectionClosed(UnkStruct_020ad468 *o) {
    if (o->state != 7) {
        o->state = 7;
        TableRemove((u8 *)o->ctx->listc, (s32)&o);
        ArrayAppend((u8 *)o->ctx->list10, (s32)&o);
    }
}

void gti2ConnectionCleanup(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x38);
    if (t0 != 0) {
        gsifree(t0);
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x44);
    if (t1 != 0) {
        gsifree(t1);
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x50);
    if (t2 != 0) {
        gsifree(t2);
    }
    s32 t3 = *(u32 *)((u8 *)p0 + 0x5c);
    if (t3 != 0) {
        ArrayFree((DArrayImplementation *)t3);
    }
    s32 t4 = *(u32 *)((u8 *)p0 + 0x60);
    if (t4 != 0) {
        ArrayFree((DArrayImplementation *)t4);
    }
    s32 t5 = *(u32 *)((u8 *)p0 + 0x98);
    if (t5 != 0) {
        ArrayFree((DArrayImplementation *)t5);
    }
    s32 t6 = *(u32 *)((u8 *)p0 + 0x9c);
    if (t6 != 0) {
        ArrayFree((DArrayImplementation *)t6);
    }
    gsifree((s32)p0);
}

#pragma thumb reset

