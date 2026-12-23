#include <nitro/types.h>
#include "libs/GameSpy/gt2/gt2Message.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gt2/gt2Auth.h"
#include "libs/GameSpy/gt2/gt2Buffer.h"
#include "libs/GameSpy/gt2/gt2Callback.h"
#include "libs/GameSpy/gt2/gt2Connection.h"
#include "libs/GameSpy/gt2/gt2Socket.h"
#include "libs/MSL/common/mem.h"

typedef struct UnkAddr_020ae3f0 UnkAddr_020ae3f0;
typedef struct UnkStruct_020ad97c_k UnkStruct_020ad97c_k;
typedef struct UnkStruct_020ad9ec_k UnkStruct_020ad9ec_k;

struct UnkStruct_020ad97c_k { u8 b[0x20]; };

struct UnkStruct_020ad9ec_k { u8 b[0x20]; };

struct UnkAddr_020ae3f0 {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
};

#pragma thumb on

u32 gti2UShortFromBuffer(const u8 *data, s32 i) {
    return (u16)((data[i] << 8) & 0xff00) | data[(u32)(i + 1)];
}

void gti2UShortToBuffer(s32 p0, s32 p1, s32 p2) {
    *(u8 *)((u8 *)p0 + (s32)p1) = ((s32)(s32)p2 >> 8);
    *(u8 *)((u8 *)p0 + (s32)((u8 *)p1 + 0x1)) = p2;
}

s32 gti2SNDiff(s32 p0, s32 p1) {
    return ((s32)(((s32)p0 - (s32)p1) << 0x10) >> 0x10);
}

BOOL gti2ConnectionError(GTI2Connection *o, s32 reason, s32 a2) {
    if (o->state < 5) {
        if (o->initiated != 0) {
            gti2ConnectionClosed((UnkStruct_020ad468 *)o);
            if (!gti2ConnectedCallback((W36HtReq *)o, reason, 0, 0)) return FALSE;
        } else {
            if (o->state == 4) o->freeAtAcceptReject = 1;
            gti2ConnectionClosed((UnkStruct_020ad468 *)o);
        }
    } else if (o->state != 7) {
        gti2ConnectionClosed((UnkStruct_020ad468 *)o);
        if (!gti2ClosedCallback((W36HtReq *)o, a2)) return FALSE;
    }
    return TRUE;
}

void gti2ConnectionCommunicationError(s32 p0) {
    gti2ConnectionError((GTI2Connection *)p0, 7, 2);
}

s32 gti2ConnectionMemoryError(s32 p0) {
    s32 t0 = ((s32 (*)())gti2SendClosed)();
    if (t0 != 0) {
        s32 t1 = gti2ConnectionError((GTI2Connection *)p0, 1, 4);
        return t1;
    }
    return 0;
}

BOOL gti2HandleESN(UnkStruct_020ad82c *o, s32 seq) {
    s32 i;
    s32 n;
    s32 base;
    n = ArrayLength((u8 *)o->list);
    if (n == 0) return TRUE;
    for (i = 0; i < n; i++) {
        if (gti2SNDiff(((GTI2OutgoingBufferMessage * (*)(s32, s32))ArrayNth)(o->list, i)->serialNumber, seq) >= 0) break;
    }
    if (i == 0) return TRUE;
    while (i--) {
        ArrayDeleteAt(o->list, i);
    }
    n = ArrayLength((u8 *)o->list);
    if (n == 0) {
        o->unk58 = 0;
        return TRUE;
    }
    base = ((GTI2OutgoingBufferMessage * (*)(s32, s32))ArrayNth)(o->list, 0)->start;
    for (i = 0; i < n; i++) {
        ((GTI2OutgoingBufferMessage * (*)(s32, s32))ArrayNth)(o->list, i)->start -= base;
    }
    gti2BufferShorten((GTI2Buffer *)o->sub50, 0, base);
    return TRUE;
}

BOOL gti2HandleAppUnreliable(GTI2Connection *o, s32 a1, s32 a2) {
    if (o->state != 5 && o->state != 6) return TRUE;
    if (ArrayLength((u8 *)(s32)o->receiveFilters) != 0) {
        return gti2ReceiveFilterCallback((UnkStruct_020ad040 *)o, 0, a1, a2, 0) ? TRUE : FALSE;
    }
    return gti2ReceivedCallback((W36HtReq *)o, a1, a2, 0) ? TRUE : FALSE;
}

BOOL gti2HandleAppReliable(GTI2Connection *o, s32 a1, s32 a2) {
    if (o->state != 5 && o->state != 6) {
        if (!((BOOL (*)(GTI2Connection *))gti2ConnectionCommunicationError)(o)) return FALSE;
    } else if (ArrayLength((u8 *)(s32)o->receiveFilters) != 0) {
        BOOL r = TRUE;
        if (!gti2ReceiveFilterCallback((UnkStruct_020ad040 *)o, 0, a1, a2, r)) r = FALSE;
        return r;
    } else {
        if (!gti2ReceivedCallback((W36HtReq *)o, a1, a2, 1)) return FALSE;
    }
    return TRUE;
}

BOOL gti2HandleClientChallenge(GTI2Connection *o, const u8 *data, s32 len) {
    UnkStruct_020ad97c_k peer;
    UnkStruct_020ad97c_k mine;
    if (o->state != 2) return ((BOOL (*)(GTI2Connection *))gti2ConnectionCommunicationError)(o) ? TRUE : FALSE;
    if (len < 0x20) return ((BOOL (*)(GTI2Connection *))gti2ConnectionCommunicationError)(o) ? TRUE : FALSE;
    gti2GetResponse((u8 *)&peer, data);
    gti2GetChallenge((u8 *)&mine);
    gti2GetResponse((u8 *)&(*(UnkStruct_020ad97c_k *)&o->response), (const u8 *)&mine);
    if (!gti2SendServerChallenge((UnkStruct_020ae6dc *)o, &peer, &mine)) return FALSE;
    o->state = 3;
    return TRUE;
}

BOOL gti2HandleServerChallenge(GTI2Connection *o, const u8 *data, s32 len) {
    UnkStruct_020ad9ec_k k;
    if (o->state != 0) return ((BOOL (*)(GTI2Connection *))gti2ConnectionCommunicationError)(o) ? TRUE : FALSE;
    if (len < 0x40) return ((BOOL (*)(GTI2Connection *))gti2ConnectionCommunicationError)(o) ? TRUE : FALSE;
    if (!gti2CheckResponse(data, (const u8 *)&(*(UnkStruct_020ad9ec_k *)&o->response))) return ((BOOL (*)(GTI2Connection *))gti2ConnectionCommunicationError)(o) ? TRUE : FALSE;
    gti2GetResponse((u8 *)&k, data + 0x20);
    if (!gti2SendClientResponse((UnkStruct_020ae744 *)o, &k, o->initialMessage, o->initialMessageLen)) return FALSE;
    if (o->initialMessage != NULL) {
        gsifree((s32)o->initialMessage);
        o->initialMessage = NULL;
    }
    o->state = 1;
    return TRUE;
}

BOOL gti2HandleClientResponse(UnkStruct_020ada84 *o, const u8 *data, s32 len) {
    if (o->state != 3) return ((BOOL (*)(UnkStruct_020ada84 *))gti2ConnectionCommunicationError)(o) ? TRUE : FALSE;
    if (len < 0x20) return ((BOOL (*)(UnkStruct_020ada84 *))gti2ConnectionCommunicationError)(o) ? TRUE : FALSE;
    if (!gti2CheckResponse(data, (const u8 *)&o->key)) return ((BOOL (*)(UnkStruct_020ada84 *))gti2ConnectionCommunicationError)(o) ? TRUE : FALSE;
    if (o->ctx->connectAttemptCallback == 0) {
        if (!((BOOL (*)(UnkStruct_020ada84 *))gti2SendClosed)(o)) return FALSE;
        gti2ConnectionClosed((UnkStruct_020ad468 *)o);
        return TRUE;
    }
    o->state = 4;
    return gti2ConnectAttemptCallback((W36HtConn *)o->ctx, (GTI2Connection *)o, o->unk0, o->unk4, current_time() - o->start, (s32)(data + 0x20), len - 0x20) ? TRUE : FALSE;
}

s32 gti2HandleAccept(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    if (t0 != 1) {
        s32 t1 = ((s32 (*)())gti2ConnectionCommunicationError)(p0, t0);
        if (t1 != 0) {
            return 1;
        }
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0xc) = 5;
    s32 t2 = gti2ConnectedCallback((W36HtReq *)p0, 0, 0, 0);
    s32 v3 = 0;
    if (t2 != 0) {
        v3 = 1;
    }
    return v3;
}

s32 gti2HandleReject(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    if (t0 != 1) {
        s32 t1 = ((s32 (*)())gti2ConnectionCommunicationError)(p0, t0);
        if (t1 != 0) {
            return 1;
        }
        return 0;
    }
    gti2ConnectionClosed((UnkStruct_020ad468 *)p0);
    s32 t2 = ((s32 (*)())gti2SendClosed)(p0);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = gti2ConnectedCallback((W36HtReq *)p0, 2, p1, p2);
    if (t3 != 0) {
        return 1;
    }
    return 0;
}

s32 gti2HandleClose(u8 *p0) {
    s32 t0 = ((s32 (*)())gti2SendClosed)();
    if (t0 == 0) {
        return 0;
    }
    s32 v1 = 0;
    if (*(u32 *)((u8 *)p0 + 0xc) != 6) {
        v1 = 1;
    }
    s32 t2 = gti2ConnectionError((GTI2Connection *)p0, 2, v1);
    if (t2 == 0) {
        return 0;
    }
    return 1;
}

BOOL gti2DeliverReliableMessage(GTI2Connection *o, s32 type, const u8 *data, s32 len) {
    o->expectedSerialNumber++;
    if (type == 0) {
        if (!gti2HandleAppReliable(o, (s32)data, len)) return FALSE;
    } else if (type == 1) {
        if (!gti2HandleClientChallenge(o, data, len)) return FALSE;
    } else if (type == 2) {
        if (!gti2HandleServerChallenge(o, data, len)) return FALSE;
    } else if (type == 3) {
        if (!gti2HandleClientResponse((UnkStruct_020ada84 *)o, data, len)) return FALSE;
    } else if (type == 4) {
        if (!gti2HandleAccept((u8 *)o)) return FALSE;
    } else if (type == 5) {
        if (!gti2HandleReject((u8 *)o, (s32)data, len)) return FALSE;
    } else if (type == 6) {
        if (!gti2HandleClose((u8 *)o)) return FALSE;
    }
    return TRUE;
}

void gti2IncomingBufferMessageCompare(u8 *p0, u8 *p1) {
    gti2SNDiff(*(u16 *)((u8 *)p0 + 0xc), *(u16 *)((u8 *)p1 + 0xc));
}

BOOL gti2BufferIncomingMessage(GTI2Connection *o, u32 data, u16 seq, u32 src, s32 len, BOOL *out) {
    GTI2IncomingBufferMessage e;
    s32 n;
    s32 i;
    GTI2IncomingBufferMessage *p;

    n = ArrayLength(o->incomingBufferMessages);
    for (i = 0; i < n; i++) {
        p = ArrayNth(o->incomingBufferMessages, i);
        if (p->serialNumber == seq) {
            *out = FALSE;
            return TRUE;
        }
        if (gti2SNDiff(p->serialNumber, seq) > 0) {
            break;
        }
    }
    if (gti2GetBufferFreeSpace(((u8 *)&o->incomingBuffer)) < len) {
        *out = TRUE;
        return TRUE;
    }
    e.start = o->incomingBuffer.len;
    e.len = len;
    e.type = data;
    e.serialNumber = seq;
    ((void (*)(void *, void *, void *))ArrayInsertSorted)(o->incomingBufferMessages, &e, gti2IncomingBufferMessageCompare);
    if (n + 1 != ArrayLength(o->incomingBufferMessages)) {
        *out = TRUE;
        return TRUE;
    }
    gti2BufferWriteData(((u8 *)&o->incomingBuffer), src, len);
    if (n == 0) {
        if (!gti2SendNack((UnkStruct_020ae9d8 *)o, o->expectedSerialNumber, seq - 1)) {
            return FALSE;
        }
    } else {
        p = ArrayNth(o->incomingBufferMessages, n);
        if (p->serialNumber == seq) {
            p = ArrayNth(o->incomingBufferMessages, n - 1);
            if ((u16)gti2SNDiff(seq, p->serialNumber) > 1) {
                if (!gti2SendNack((UnkStruct_020ae9d8 *)o, p->serialNumber + 1, seq - 1)) {
                    return FALSE;
                }
            }
        }
    }
    *out = FALSE;
    return TRUE;
}

void gti2RemoveIncomingMessage(UnkStruct_020adda0 *o, GTI2IncomingBufferMessage *e, s32 idx) {
    s32 i;
    s32 pos = e->start;
    s32 len = e->len;
    s32 maxEnd = 0;
    s32 n;
    ArrayDeleteAt(o->list, idx);
    n = ArrayLength((u8 *)o->list);
    for (i = 0; i < n; i++) {
        GTI2IncomingBufferMessage *x = ArrayNth((DArrayImplementation *)o->list, i);
        if (x->start > pos) {
            s32 end;
            x->start -= len;
            end = x->start + x->len;
            if (maxEnd <= end) maxEnd = end;
        }
    }
    gti2BufferShorten((GTI2Buffer *)o->sub44, pos, len);
}

BOOL gti2DeliverBufferedMessages(GTI2Connection *o) {
    s32 i;
    GTI2IncomingBufferMessage *e;
restart:
    for (i = ArrayLength((u8 *)(s32)o->incomingBufferMessages) - 1; i >= 0; i--) {
        e = ArrayNth((DArrayImplementation *)(s32)o->incomingBufferMessages, i);
        if (e->serialNumber == o->expectedSerialNumber) {
            if (!gti2DeliverReliableMessage(o, e->type, o->incomingBuffer.buffer + e->start, e->len)) return FALSE;
            gti2RemoveIncomingMessage((UnkStruct_020adda0 *)o, e, i);
            goto restart;
        }
    }
    return TRUE;
}

void gti2SetPendingAck(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x90) == 0) {
        *(u32 *)((u8 *)p0 + 0x90) = 1;
        s32 t0 = current_time();
        *(u32 *)((u8 *)p0 + 0x94) = t0;
    }
}

BOOL gti2HandleReliableMessage(UnkStruct_020ade6c *o, s32 type, u8 *buf, s32 len) {
    s32 hdr;
    s32 seq;
    s32 ack;
    s32 d;
    BOOL flag;

    hdr = o->f8->f44 + 7;
    if (len < hdr) {
        if (((BOOL (*)(UnkStruct_020ade6c *))gti2ConnectionCommunicationError)(o)) {
            return TRUE;
        }
        return FALSE;
    }
    seq = gti2UShortFromBuffer(buf + o->f8->f44, 3);
    ack = gti2UShortFromBuffer(buf + o->f8->f44, 5);
    if (o->f8->f40 == 2 && type == 0) {
        buf[(u32)(o->f8->f44 + 5)] = buf[0];
        buf[(u32)(o->f8->f44 + 6)] = buf[1];
        d = hdr - o->f8->f44;
        buf += d;
        len -= d;
    } else {
        buf += hdr;
        len -= hdr;
    }
    if (!gti2HandleESN((UnkStruct_020ad82c *)o, ack)) {
        return FALSE;
    }
    if (seq == o->f66) {
        gti2SetPendingAck((s32)o);
        if (!gti2DeliverReliableMessage((GTI2Connection *)o, type, buf, len)) {
            return FALSE;
        }
        if (gti2DeliverBufferedMessages((GTI2Connection *)o)) {
            return TRUE;
        }
        return FALSE;
    }
    if (gti2SNDiff(seq, o->f66) < 0) {
        gti2SetPendingAck((s32)o);
        return TRUE;
    }
    if (!((BOOL (*)(UnkStruct_020ade6c *, s32, s32, u8 *, s32, BOOL *))gti2BufferIncomingMessage)(o, type, seq, buf, len, &flag)) {
        return FALSE;
    }
    if (flag && !gti2ConnectionMemoryError((s32)o)) {
        return FALSE;
    }
    return TRUE;
}

s32 gti2HandleAck(s32 p0, s32 p1, s32 p2) {
    if ((s32)p2 != 2) {
        s32 t0 = ((s32 (*)())gti2ConnectionCommunicationError)();
        if (t0 != 0) {
            return 1;
        }
        return 0;
    }
    s32 t1 = gti2UShortFromBuffer((const u8 *)p1, 0);
    s32 t2 = gti2HandleESN((UnkStruct_020ad82c *)p0, t1);
    s32 v3 = 0;
    if (t2 != 0) {
        v3 = 1;
    }
    return v3;
}

BOOL gti2HandleNack(GTI2Connection *o, const u8 *data, s32 len) {
    volatile s32 lo;
    s32 hi;
    s32 n;
    s32 i;
    GTI2OutgoingBufferMessage *e;
    BOOL ret = FALSE;
    lo = gti2UShortFromBuffer(data, 0);
    if (len == 2) {
        hi = lo;
    } else if (len == 4) {
        hi = gti2UShortFromBuffer(data, 2);
    } else {
        if (((BOOL (*)(GTI2Connection *))gti2ConnectionCommunicationError)(o)) ret = TRUE;
        return ret;
    }
    n = ArrayLength((u8 *)(s32)o->outgoingBufferMessages);
    for (i = 0; i < n; i++) {
        e = ArrayNth((DArrayImplementation *)(s32)o->outgoingBufferMessages, i);
        if (gti2SNDiff(e->serialNumber, lo) >= 0 && gti2SNDiff(e->serialNumber, hi) <= 0) {
            if (!gti2ResendMessage((UnkStruct_020aeb58 *)o, e)) return FALSE;
        }
    }
    return TRUE;
}

void gti2HandlePing(void) {
    ((s32 (*)())gti2SendPong)();
}

BOOL gti2HandlePong(GTI2Connection *o, const u8 *data, s32 len) {
    u32 ts;
    u8 *d;
    s32 now;
    if (o->callbacks.ping == 0) return TRUE;
    if (len != 8) return TRUE;
    if (memcmp(data, data_02111718, 4) != 0) return TRUE;
    d = (u8 *)&ts;
    d[0] = data[4];
    d[1] = data[5];
    d[2] = data[6];
    d[3] = data[7];
    now = current_time();
    return ((BOOL (*)(GTI2Connection *, s32, s32))gti2PingCallback)(o, now - ts, now) ? TRUE : FALSE;
}

s32 gti2HandleClosed(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    if (t0 == 7) {
        return 1;
    }
    s32 v1 = 0;
    if (t0 != 6) {
        v1 = 1;
    }
    s32 t2 = gti2ConnectionError((GTI2Connection *)p0, 2, v1);
    if (t2 == 0) {
        return 0;
    }
    return 1;
}

BOOL gti2HandleUnreliableMessage(UnkStruct_020ae0c8 *o, s32 type, const u8 *data, s32 len) {
    s32 hdr = o->ctx->hdrLen + 3;
    s32 rem = len - hdr;
    if (type == 0x64) {
        if (!gti2HandleAck((s32)o, (s32)(data + hdr), rem)) return FALSE;
    } else if (type == 0x65) {
        if (!gti2HandleNack((GTI2Connection *)o, data + hdr, rem)) return FALSE;
    } else if (type == 0x66) {
        if (!((BOOL (*)(UnkStruct_020ae0c8 *, const u8 *, s32))gti2HandlePing)(o, data, len)) return FALSE;
    } else if (type == 0x67) {
        if (!gti2HandlePong((GTI2Connection *)o, data + hdr, rem)) return FALSE;
    } else if (type == 0x68) {
        if (!gti2HandleClosed((u8 *)o)) return FALSE;
    }
    return TRUE;
}

BOOL gti2HandleMessage(GTI2Socket *s, u8 *msg, s32 len, u32 ip, u16 port) {
    GTI2Connection *conn;
    BOOL handled;
    s32 hlen;
    u8 *hdr;
    BOOL magic;
    s32 r;

    hlen = len - s->protocolOffset;
    hdr = msg + s->protocolOffset;
    conn = gti2SocketFindConnection((UnkStruct_020aec04 *)s, ip, port);
    if (s->receiveDumpCallback != NULL) {
        if (!gti2DumpCallback(s, conn, ip, port, 0, (s32)msg, len, 0))
            return FALSE;
    }
    if (hlen > 2 && memcmp(hdr, data_02111720, 2) == 0)
        magic = TRUE;
    else
        magic = FALSE;
    if (conn == NULL) {
        if (!gti2UnrecognizedMessageCallback(s, ip, port, (s32)msg, len, (float *)&handled))
            return FALSE;
        if (handled)
            return TRUE;
        if (!(magic && hdr[2] == 1)) {
            if (!(magic && hdr[2] == 0x68)) {
                if (!gti2SendClosedOnSocket(s, ip, port))
                    return FALSE;
            }
            return TRUE;
        }
        if (!s->connectAttemptCallback)
            return TRUE;
        r = ((s32 (*)(GTI2Socket *, GTI2Connection **, u32, u16))gti2NewIncomingConnection)(s, &conn, ip, port);
        if (r != 0) {
            if (r != 5) {
                if (!gti2SendClosedOnSocket(s, ip, port))
                    return FALSE;
            }
            return TRUE;
        }
    }
    if (conn->state == 7) {
        if (!(magic && hdr[2] == 0x68)) {
            if (!((BOOL (*)(GTI2Connection *))gti2SendClosed)(conn))
                return FALSE;
        }
        return TRUE;
    }
    if (magic && hlen >= 4 && memcmp(hdr + 2, data_02111720, 2) == 0) {
        hdr += 2;
        len -= 2;
        msg[3] = msg[1];
        msg[2] = msg[0];
        msg += 2;
        magic = FALSE;
    }
    if (!magic) {
        if (conn->state < 5) {
            if (!gti2UnrecognizedMessageCallback(s, ip, port, (s32)msg, len, (float *)&handled))
                return FALSE;
        } else {
            if (!gti2HandleAppUnreliable(conn, (s32)msg, len))
                return FALSE;
        }
        return TRUE;
    }
    if ((s32)hdr[2] < 8) {
        if (gti2HandleReliableMessage((UnkStruct_020ade6c *)conn, hdr[2], msg, len))
            return TRUE;
        return FALSE;
    }
    if (gti2HandleUnreliableMessage((UnkStruct_020ae0c8 *)conn, hdr[2], msg, len))
        return TRUE;
    return FALSE;
}

BOOL gti2HandleConnectionReset(GTI2Socket *c, s32 a1, s32 a2) {
    GTI2Connection *conn = ((GTI2Connection * (*)(GTI2Socket *, s32, s32))gti2SocketFindConnection)(c, a1, a2);
    if (c->receiveDumpCallback != NULL) {
        if (!gti2DumpCallback(c, conn, a1, a2, 1, 0, 0, 0)) return FALSE;
    }
    if (conn == NULL) return TRUE;
    if (conn->state == 0) {
        if (conn->timeout == 0 || ((u32 (*)(void))current_time)() - conn->startTime < conn->timeout) return TRUE;
        if (!gti2ConnectionError(conn, 6, 1)) return FALSE;
    } else {
        if (!gti2ConnectionError(conn, 2, 1)) return FALSE;
    }
    return TRUE;
}

BOOL gti2HandleHostUnreachable(GTI2Socket *c, u32 ip, u16 port, s32 flag) {
    GTI2Connection *conn = gti2SocketFindConnection((UnkStruct_020aec04 *)c, ip, port);
    if (c->receiveDumpCallback != NULL) {
        if (!gti2DumpCallback(c, conn, ip, port, 1, (s32)NULL, 0, flag)) return FALSE;
    }
    if (conn == NULL) return TRUE;
    return gti2ConnectionError(conn, 6, 1) ? TRUE : FALSE;
}

#define NTOHS(x) ((u16)((u8)((x) >> 8) | (((x) << 8) & 0xff00)))

BOOL gti2ReceiveMessages(GTI2Socket *o) {
    u8 buf[1500];
    UnkAddr_020ae3f0 from;
    s32 fromlen;
    s32 r;
    s32 e;

    while (CanReceiveOnSocket(o->socket)) {
        fromlen = 8;
        r = recvfrom(o->socket, buf, 1500, 0, (SOCSockAddrIn *)&from, &fromlen);
        if (r == -1) {
            e = ((s32 (*)(s32))GOAGetLastError)(o->socket);
            if (e == -15) {
                if (!gti2HandleConnectionReset(o, from.addr, NTOHS(from.port))) {
                    return FALSE;
                }
            } else if (e == -23) {
                if (!gti2HandleHostUnreachable(o, from.addr, NTOHS(from.port), 0)) {
                    return FALSE;
                }
            } else if (e != -35) {
                gti2SocketError((u8 *)o);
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

BOOL gti2AddOutgoingMessage(UnkStruct_020ae510 *o, u16 seq, s32 len) {
    GTI2OutgoingBufferMessage e = {0};
    s32 n;
    e.start = o->unk58;
    e.len = len;
    e.serialNumber = seq;
    e.lastSend = current_time();
    n = ArrayLength((u8 *)o->list);
    ArrayAppend((u8 *)o->list, (s32)&e);
    return ArrayLength((u8 *)o->list) == n + 1 ? TRUE : FALSE;
}

BOOL gti2BeginReliableMessage(UnkStruct_020ae558 *o, s32 type, s32 total, BOOL *dropped) {
    u16 plen = total - o->ctx->hdrLen;
    if (gti2GetBufferFreeSpace(o->buf) < total) {
        if (!gti2ConnectionMemoryError((s32)o)) return FALSE;
        *dropped = TRUE;
        return TRUE;
    }
    if (!gti2AddOutgoingMessage((UnkStruct_020ae510 *)o, o->seq64, total)) {
        if (!gti2ConnectionMemoryError((s32)o)) return FALSE;
        *dropped = TRUE;
        return TRUE;
    }
    if (o->ctx->mode == 2) {
        gti2BufferWriteData(o->buf, (s32)&plen, o->ctx->hdrLen);
    }
    gti2BufferWriteData(o->buf, (s32)data_02111720, 2);
    ((void (*)(void *, u8))gti2BufferWriteByte)(o->buf, type);
    gti2BufferWriteUShort(o->buf, o->seq64++);
    gti2BufferWriteUShort(o->buf, o->seq66);
    *dropped = FALSE;
    return TRUE;
}

s32 gti2EndReliableMessage(u8 *p0) {
    s32 t0 = ArrayLength((u8 *)*(u32 *)((u8 *)p0 + 0x60));
    s32 t1 = (s32)ArrayNth((DArrayImplementation *)*(u32 *)((u8 *)p0 + 0x60), (t0 - 0x1));
    s32 t2 = ((s32 (*)())gti2ConnectionSendData)(p0, (*(u32 *)((u8 *)p0 + 0x50) + *(u32 *)t1), *(u32 *)((u8 *)t1 + 0x4), t1);
    if (t2 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0x90) = 0;
    return 1;
}

BOOL gti2SendAppReliable(UnkStruct_020ae64c *o, const void *data, s32 len) {
    BOOL dropped;
    BOOL r = FALSE;
    if (!gti2BeginReliableMessage((UnkStruct_020ae558 *)o, 0, len + 7, &dropped)) return r;
    if (dropped) return TRUE;
    gti2BufferWriteData(o->buf, (s32)data, len);
    if (gti2EndReliableMessage((u8 *)o)) r = TRUE;
    return r;
}

BOOL gti2SendClientChallenge(UnkStruct_020ae690 *o, const void *key) {
    BOOL dropped;
    BOOL r = TRUE;
    if (!gti2BeginReliableMessage((UnkStruct_020ae558 *)o, 1, o->ctx->hdrLen + 0x27, &dropped)) return FALSE;
    if (dropped) return r;
    gti2BufferWriteData(o->buf, (s32)key, 0x20);
    if (!gti2EndReliableMessage((u8 *)o)) r = FALSE;
    return r;
}

BOOL gti2SendServerChallenge(UnkStruct_020ae6dc *o, const void *a, const void *b) {
    BOOL dropped;
    if (!gti2BeginReliableMessage((UnkStruct_020ae558 *)o, 2, o->ctx->hdrLen + 0x47, &dropped)) return FALSE;
    if (dropped) return TRUE;
    gti2BufferWriteData(o->buf, (s32)a, 0x20);
    gti2BufferWriteData(o->buf, (s32)b, 0x20);
    if (!gti2EndReliableMessage((u8 *)o)) return FALSE;
    o->unk8c = o->unk88;
    return TRUE;
}

BOOL gti2SendClientResponse(UnkStruct_020ae744 *o, const void *key, const void *data, s32 len) {
    BOOL dropped;
    if (!gti2BeginReliableMessage((UnkStruct_020ae558 *)o, 3, len + 0x27 + o->ctx->hdrLen, &dropped)) return FALSE;
    if (dropped) return TRUE;
    gti2BufferWriteData(o->buf, (s32)key, 0x20);
    gti2BufferWriteData(o->buf, (s32)data, len);
    return gti2EndReliableMessage((u8 *)o) ? TRUE : FALSE;
}

BOOL gti2SendAccept(UnkStruct_020ae79c *o) {
    BOOL dropped;
    if (!gti2BeginReliableMessage((UnkStruct_020ae558 *)o, 4, o->ctx->hdrLen + 7, &dropped)) return FALSE;
    if (dropped) return TRUE;
    return gti2EndReliableMessage((u8 *)o) ? TRUE : FALSE;
}

BOOL gti2SendReject(UnkStruct_020ae7dc *o, const void *data, s32 len) {
    BOOL dropped;
    if (!gti2BeginReliableMessage((UnkStruct_020ae558 *)o, 5, len + 7 + o->ctx->hdrLen, &dropped)) return FALSE;
    if (dropped) return TRUE;
    gti2BufferWriteData(o->buf, (s32)data, len);
    return gti2EndReliableMessage((u8 *)o) ? TRUE : FALSE;
}

BOOL gti2SendClose(UnkStruct_020ae830 *o) {
    BOOL dropped;
    if (!gti2BeginReliableMessage((UnkStruct_020ae558 *)o, 6, o->ctx->hdrLen + 7, &dropped)) return FALSE;
    if (dropped) return TRUE;
    return gti2EndReliableMessage((u8 *)o) ? TRUE : FALSE;
}

BOOL gti2SendKeepAlive(UnkStruct_020ae870 *o) {
    BOOL dropped;
    if (!gti2BeginReliableMessage((UnkStruct_020ae558 *)o, 7, o->ctx->hdrLen + 7, &dropped)) return FALSE;
    if (dropped) return TRUE;
    return gti2EndReliableMessage((u8 *)o) ? TRUE : FALSE;
}

BOOL gti2SendAppUnreliable(UnkStruct_020ae8b0 *o, const u8 *data, s32 len) {
    s32 pos;
    u8 *base;
    s32 need;
    if (len < 2 || memcmp(data + o->ctx->hdrLen, data_02111720, 2) != 0) {
        if (!gti2ConnectionSendData((u8 *)o, (s32)data, len)) return FALSE;
        return TRUE;
    }
    need = len + 2;
    if (gti2GetBufferFreeSpace((u8 *)&o->bufBase) < need) return TRUE;
    base = o->bufBase;
    pos = o->bufPos;
    if (o->ctx->mode == 2) {
        gti2BufferWriteData((u8 *)&o->bufBase, (s32)data, 2);
    }
    gti2BufferWriteData((u8 *)&o->bufBase, (s32)data_02111720, 2);
    gti2BufferWriteData((u8 *)&o->bufBase, (s32)(data + o->ctx->hdrLen), len - o->ctx->hdrLen);
    if (!gti2ConnectionSendData((u8 *)o, (s32)(base + pos), need)) return FALSE;
    gti2BufferShorten((GTI2Buffer *)&o->bufBase, -1, need);
    return TRUE;
}

static inline void Cp_(void *d, const void *s) {
    u8 *dd = (u8 *)d; const u8 *ss = (const u8 *)s;
    dd[0] = ss[0]; dd[1] = ss[1];
}
static inline s32 Put16_(u8 *d, u16 v) { Cp_(d, &v); return 2; }

BOOL gti2SendAck(UnkStruct_020ae968 *o) {
    u8 pkt[9];
    s32 n = 0;
    if (o->ctx->mode == 2) {
        n += Put16_(pkt, 5);
    }
    Cp_(pkt + n, data_02111720);
    pkt[(u32)(n + 2)] = 0x64;
    gti2UShortToBuffer((s32)pkt, n + 3, o->seq66);
    if (!gti2ConnectionSendData((u8 *)o, (s32)pkt, n + 5)) return FALSE;
    o->unk90 = 0;
    return TRUE;
}

static inline s32 PutMagic_(u8 *buf, s32 off) { Cp_(buf + off, data_02111720); return off + 2; }

BOOL gti2SendNack(UnkStruct_020ae9d8 *o, u16 lo, u16 hi) {
    u8 pkt[9];
    s32 n = 0;
    if (o->ctx->mode == 2) {
        n += Put16_(pkt, 7);
    }
    {
        u32 m = PutMagic_(pkt, n);
        pkt[m] = 0x65;
        gti2UShortToBuffer((s32)pkt, n + 3, lo);
    }
    n += 5;
    if (lo != hi) {
        gti2UShortToBuffer((s32)pkt, n, hi);
        n += 2;
    }
    if (!gti2ConnectionSendData((u8 *)o, (s32)pkt, n)) return FALSE;
    return TRUE;
}

static inline void Cp4_(void *d, const void *s) {
    u8 *dd = (u8 *)d; const u8 *ss = (const u8 *)s;
    dd[0] = ss[0]; dd[1] = ss[1]; dd[2] = ss[2]; dd[3] = ss[3];
}
static inline s32 Put32_(u8 *d, u32 v) { Cp4_(d, &v); return 4; }

BOOL gti2SendPing(UnkStruct_020aea58 *o) {
    u8 pkt[16];
    s32 n = 0;
    if (o->ctx->mode == 2) {
        n += Put16_(pkt, 11);
    }
    Cp_(pkt + n, data_02111720);
    pkt[(u32)(n + 2)] = 0x66;
    Cp4_(pkt + (n + 3), data_02111718);
    Put32_(pkt + (n + 7), current_time());
    n += 11;
    if (!gti2ConnectionSendData((u8 *)o, (s32)pkt, n)) return FALSE;
    return TRUE;
}

void gti2SendPong(s32 p0, u8 *p1, s32 p2) {
    *(u8 *)((u8 *)p1 + 0x2) = 0x67;
    gti2ConnectionSendData((u8 *)p0, (s32)p1, p2);
}

void gti2SendClosed(u8 *p0) {
    gti2SendClosedOnSocket((GTI2Socket *)*(u32 *)((u8 *)p0 + 0x8), *(u32 *)p0, *(u16 *)((u8 *)p0 + 0x4));
}

BOOL gti2SendClosedOnSocket(GTI2Socket *o, u32 addr, u16 port) {
    u8 pkt[6];
    s32 n = 0;
    if (o->protocolType == 2) {
        n += Put16_(pkt, 3);
    }
    Cp_(pkt + n, data_02111720);
    pkt[(u32)(n + 2)] = 0x68;
    if (!gti2SocketSend(o, addr, port, pkt, n + 3)) return FALSE;
    return TRUE;
}

static inline u8 GetType_(const u8 *buf, s32 off) { return buf[(u32)(off + 2)]; }

BOOL gti2ResendMessage(UnkStruct_020aeb58 *o, GTI2OutgoingBufferMessage *e) {
    gti2UShortToBuffer((s32)o->bufBase, e->start + o->ctx->hdrLen + 5, o->seq66);
    if (!gti2ConnectionSendData((u8 *)o, (s32)(o->bufBase + e->start), e->len)) return FALSE;
    e->lastSend = o->unk88;
    if (GetType_(o->bufBase, e->start + o->ctx->hdrLen) == 2) {
        o->unk8c = o->unk88;
    }
    return TRUE;
}

void gti2Send(s32 p0, s32 p1, s32 p2, s32 p3) {
    if ((s32)p3 != 0) {
        ((s32 (*)())gti2SendAppReliable)();
        return;
    }
    ((s32 (*)())gti2SendAppUnreliable)();
}

#pragma thumb reset

