#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x40];
    s32 f40;
    s32 f44;
} UnkSub_020ade6c;

typedef struct {
    u8 pad0[8];
    UnkSub_020ade6c *f8;
    u8 pad0c[0x5a];
    u16 f66;
} UnkStruct_020ade6c;

BOOL gti2ConnectionCommunicationError(UnkStruct_020ade6c *o);
u16 gti2UShortFromBuffer(u8 *p, s32 off);
BOOL gti2HandleESN(UnkStruct_020ade6c *o, s32 ack);
void gti2SetPendingAck(UnkStruct_020ade6c *o);
BOOL gti2DeliverReliableMessage(UnkStruct_020ade6c *o, s32 type, u8 *data, s32 len);
BOOL gti2DeliverBufferedMessages(UnkStruct_020ade6c *o);
s32 gti2SNDiff(s32 a, s32 b);
BOOL gti2BufferIncomingMessage(UnkStruct_020ade6c *o, s32 type, s32 seq, u8 *data, s32 len, BOOL *out);
BOOL gti2ConnectionMemoryError(UnkStruct_020ade6c *o);

BOOL gti2HandleReliableMessage(UnkStruct_020ade6c *o, s32 type, u8 *buf, s32 len) {
    s32 hdr;
    s32 seq;
    s32 ack;
    s32 d;
    BOOL flag;

    hdr = o->f8->f44 + 7;
    if (len < hdr) {
        if (gti2ConnectionCommunicationError(o)) {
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
    if (!gti2HandleESN(o, ack)) {
        return FALSE;
    }
    if (seq == o->f66) {
        gti2SetPendingAck(o);
        if (!gti2DeliverReliableMessage(o, type, buf, len)) {
            return FALSE;
        }
        if (gti2DeliverBufferedMessages(o)) {
            return TRUE;
        }
        return FALSE;
    }
    if (gti2SNDiff(seq, o->f66) < 0) {
        gti2SetPendingAck(o);
        return TRUE;
    }
    if (!gti2BufferIncomingMessage(o, type, seq, buf, len, &flag)) {
        return FALSE;
    }
    if (flag && !gti2ConnectionMemoryError(o)) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
