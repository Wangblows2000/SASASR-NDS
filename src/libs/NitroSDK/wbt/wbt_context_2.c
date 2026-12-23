#include <nitro/types.h>
#include "libs/NitroSDK/wbt/wbt_context.h"
#include "engine/Audio/iSAL1_Streamer_DS.h"
#include "game/Main/MainLoop.h"
#include "libs/NitroSDK/math/clz.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"

typedef struct Ent_020dc30c Ent_020dc30c;
typedef struct UnkEnt_020dc1c8 UnkEnt_020dc1c8;
typedef struct UnkRecv_020dc4f4 UnkRecv_020dc4f4;

struct UnkRecv_020dc4f4 {
    u8 pad0[0xc];
    s32 fc;
    u8 pad10[4];
    u32 f14;
    u8 pad18[0x24 - 0x18];
};

struct Ent_020dc30c { u8 type; u8 _1[0x23]; };

struct UnkEnt_020dc1c8 {
    u8 _0[0xac];
    u8 state;
    u8 _ad[0x24 - 1];
};

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

#pragma thumb on
void WBTi_StartCommand(WCtx_w189_WBTi_StartCommand *c)
{
    WMsg_w189 *m = c->req != NULL ? &c->req->msg : NULL;
    s32 i;
    WBTRecvToken *p;
    u8 s;
    if (m != NULL) {
        c->seq++;
        s = *(volatile u8 *)&c->seq;
        if (s == 0) {
            c->seq = s + 1;
        }
        m->seq = c->seq;
        switch (m->type) {
        case 4:
        case 6:
            for (i = 0; i < 16; i++) {
                if (m->mask & (1 << i)) {
                    p = &c->ch[i].pool;
                    WBTi_InitRecvToken(c, p, m->total, m->bits[i], m->base[i], c->blk);
                    p->lastPacket = 0;
                }
            }
            break;
        case 2:
        case 10:
            break;
        default:
            m->type = 0;
            break;
        }
    }
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

/* request/notification message (0x9c bytes) */

/* queued request node (0xa4 bytes) */

/* registered entry (linked from WCtx.head) */

#pragma thumb on
void WBTi_NotifyPeerEvent(WBTContext *c, s32 type, s32 ch, u16 val)
{
    BOOL ok = TRUE;
    WBTPeer *h = &c->peer[ch];
    WBTCommand *n;
    if (type != 0xd && h->seq == h->reportedSeq) {
        ok = FALSE;
    } else if (type == 8 && h->blockId < 1000) {
        ok = FALSE;
    }
    if (ok) {
        n = &c->notify;
        h->reportedSeq = h->seq;
        n->peerSeq = h->seq;
        n->event = type;
        c->notify.command = 0xc;
        n->result = val;
        n->peerBitmap = 1 << ch;
        if (c->callback != NULL) {
            c->callback(c->userData, n);
        } else if (n->callback != NULL) {
            n->callback(n);
        }
    }
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

/* request/notification message (0x9c bytes) */

/* queued request node (0xa4 bytes) */

/* registered entry (linked from WCtx.head) */

static inline void Put16(u8 *p, u16 v)
{
    p[0] = v;
    p[1] = v >> 8;
}

static inline void Put32(u8 *p, u32 v)
{
    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
}

static inline void Hdr(u8 *p, u8 t, u16 v, u8 fc)
{
    p[0] = t;
    p[1] = v;
    p[2] = v >> 8;
    p[3] = fc;
}

/* number of blocks, rounded up; also resets the block counter */
static inline s32 DivUp(s32 a, s32 b, s32 *i)
{
    *i = 0;
    return (a + b - 1) / b;
}

#pragma thumb on
s32 WBTi_MakeResponse(WBTContext *c, s32 aid, u8 *buf, s32 unused, s32 type, BOOL force)
{
    s32 ret = 0;
    WBTPeer *ch = &c->peer[aid];
    BOOL done = FALSE;

    if (type == 2) {
        Hdr(buf, 3, 1 << aid, ch->seq);
        Put16(buf + 4, (u16)WBTi_GetRegisteredCount(c));
        Put16(buf + 6, c->ownPacketLength);
        { u8 *q = buf + 8; Put16(q, c->peerPacketLength); }
        ret = 10;
        done = TRUE;
    } else if (type == 8) {
        u32 v = ch->blockId;
        Hdr(buf, 9, 1 << aid, ch->seq);
        Put32(buf + 4, v);
        ret = 8;
        done = TRUE;
    } else if (type == 0xa) {
        Hdr(buf, 0xb, 1 << aid, ch->seq);
        ret = 4;
        done = TRUE;
    } else if (type == 4) {
        u32 id = ch->blockId;
        s32 i;
        WBTBlockInfoList *e;
        e = c->blocks;
        while (e != NULL) {
            if (e->info.id == id) {
                break;
            }
            e = e->next;
        }
        if (e != NULL) {
            s32 off = ch->packetIndex;
            s32 len;
            u8 *data;
            BOOL ok;
            if (id >= 1000) {
                if (id == c->lastBlockId) {
                    s32 n = DivUp(e->info.blockLength, c->ownPacketLength, &i);
                    for (; i < 3 && (off == c->lastPacketIndex || off == c->previousPacketIndex); i++) {
                        if (++off >= n) {
                            off = 0;
                        }
                    }
                }
                c->lastBlockId = id;
                c->previousPacketIndex = c->lastPacketIndex;
                c->lastPacketIndex = off;
            }
            len = c->ownPacketLength;
            data = NULL;
            ok = FALSE;
            if (e->data != NULL) {
                data = WBTi_GetBlockBuffer(c, id, off);
                ok = TRUE;
            } else if (e->isCallbackBlock == 1) {
                WBTPeer *r = (WBTPeer *)&c->notify;
                r->token.recvCount = id;
                (*(s16 *)&r->token.lastPacket) = len;
                r->token.bitmap = (u32 *)data;
                r->token.packetTotal = off;
                ((void (*)(WBTContext *, s32, s32, u8 *))WBTi_NotifyPeerEvent)(c, 0xd, aid, data);
                if (r->token.bitmap != NULL) {
                    id = r->token.recvCount;
                    off = r->token.packetTotal;
                    data = (u8 *)r->token.bitmap;
                    len = (*(s16 *)&r->token.lastPacket);
                    ok = TRUE;
                }
            }
            if (ok) {
                u32 bits = c->myAid == 0 ? 0xfffe : 1;
                Hdr(buf, 5, (u16)(s32)(u16)bits, ch->seq);
                Put32(buf + 4, id);
                { u8 *q = buf + 8; Put32(q, off); }
                if (data == NULL) {
                    MI_CpuFill8(buf + 12, 0, len);
                } else {
                    MI_CpuCopy8(data, buf + 12, len);
                }
                ret = len;
                ret += 12;
                done = TRUE;
            }
        }
    } else if (type == 6) {
        u32 id = ch->blockId;
        s32 off = ch->packetIndex;
        s32 len = c->ownPacketLength;
        u8 *data = WBTi_GetBlockBuffer(c, id, off);
        if (force || data != NULL) {
            u32 bits = 0xffff;
            if (c->myAid != 0) {
                bits = 1;
            }
            Hdr(buf, 7, (u16)(s32)(u16)bits, ch->seq);
            Put32(buf + 4, id);
            { u8 *q = buf + 8; Put32(q, off); }
            if (data == NULL) {
                MI_CpuFill8(buf + 12, 0, len);
            } else {
                MI_CpuCopy8(data, buf + 12, len);
            }
            ret = len;
            ret += 12;
            done = TRUE;
        }
    }
    if (done) {
        c->requestBitmap &= ~(1 << aid);
    }
    return ret;
}
#pragma thumb reset

#define F2F0(o) (*(u16 *)((u8 *)(o) + 0x2f0))
#define F2F2(o) (*(u16 *)((u8 *)(o) + 0x2f2))

#pragma thumb on
s32 WBTi_MakeRequest(UnkStruct_020dc0a0 *o, u8 *buf) {
    UnkMsg_020dc0a0 *m;
    s32 r = 0;
    s32 i;
    m = (o->pkt != NULL) ? &o->pkt->msg : NULL;
    if (m != NULL) {
        switch (m->type) {
        case 0:
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 9:
            break;
        case 2:
            Hdr(buf, 2, m->f8, m->fc);
            Put16(buf + 4, F2F2(o));
            Put16(buf + 6, F2F0(o));
            r = 8;
            break;
        case 4:
        case 6:
            for (i = 0; i < 16; i++) {
                u32 bit = 1 << i;
                if (bit & m->f8) {
                    s32 x = WBTi_FindMissingPacket((BlkPool_w189 *)&o->ent[i]);
                    u8 *q = buf + 8;
                    if (x == -1) {
                        Hdr(buf, 8, bit, m->fc);
                        Put32(buf + 4, m->f14);
                        r = 8;
                    } else {
                        Hdr(buf, m->type, m->f8, m->fc);
                        Put32(buf + 4, m->f14);
                        Put32(q, x);
                        r = 12;
                    }
                    if (r != 0) {
                        break;
                    }
                }
            }
            break;
        case 10:
            Hdr(buf, 10, m->f8, m->fc);
            buf[4] = m->f1d;
            MI_CpuCopy8(&m->f14, buf + 5, 9);
            r = 14;
            break;
        }
    }
    return r;
}
#pragma thumb reset

static inline void Scan(WBTContext *o, s32 mask, u32 a, u32 b, u32 type, u32 flag, BOOL *r) {
    s32 low;
    s32 i;

    if (!((1 << o->lastPeer) & o->requestBitmap)) {
        o->lastPeer = 31 - MATH_CountLeadingZerosFunc(o->requestBitmap);
    }
    low = ~mask & (mask - 1);
    i = o->lastPeer;
    do {
        i++;
        if ((1 << i) > mask) {
            i = 32 - MATH_CountLeadingZerosFunc(low);
        }
        if (o->requestBitmap & (1 << i)) {
            if (((UnkEnt_020dc1c8 *)((u8 *)o + i * 0x24))->state == type) {
                *r = WBTi_MakeResponse(o, i, (u8 *)a, b, type, flag);
            }
            if (*r) {
                o->lastPeer = i;
            }
        }
    } while (i != o->lastPeer);
}

#pragma thumb on
BOOL WBTi_MakeBlockResponse(WBTContext *o, u32 a, u32 b) {
    s32 mask = o->requestBitmap;
    BOOL r = FALSE;

    if (mask != 0) {
        Scan(o, mask, a, b, 4, 0, &r);
    }
    if (!r && mask != 0) {
        Scan(o, mask, a, b, 6, 1, &r);
    }
    return r;
}

s32 WBT_CallPacketSendHook(WBTContext *o, u8 *out, s32 size, BOOL flag) {
    s32 r = 0;

    if (o->lastPeer == -1) {
        o->lastPeer = flag ? 1 : 0;
    }
    if (out == NULL || size <= 0) {
        return 0;
    }
    if (o->requestBitmap != 0) {
        Ent_020dc30c *base;
        s32 low;
        s32 mask = o->requestBitmap;
        s32 j;
        s32 i;

        if (!(mask & (1 << o->lastPeer))) {
            o->lastPeer = 31 - MATH_CountLeadingZerosFunc(mask);
        }
        i = o->lastPeer;
        low = ~mask;
        low &= mask - 1;
        base = (Ent_020dc30c *)((u8 *)o + 0xac);
        do {
            i++;
            if ((1 << i) > mask) {
                i = 32 - MATH_CountLeadingZerosFunc(low);
            }
            if (mask & (1 << i)) {
                Ent_020dc30c *e = &base[i];
                for (j = 0; r == 0 && kResponseOrder_wbt[j] != 0; j++) {
                    if (e->type == kResponseOrder_wbt[j]) {
                        r = WBTi_MakeResponse(o, i, out, size, kResponseOrder_wbt[j], 0);
                    }
                }
                if (r != 0) {
                    o->lastPeer = i;
                }
            }
        } while (i != o->lastPeer);
    }
    if (r == 0) {
        if (flag) {
            if ((r = ((s32 (*)(WBTContext *, u8 *, s32))WBTi_MakeRequest)(o, out, size)) == 0) {
                r = WBTi_MakeBlockResponse(o, (u32)out, size);
            }
        } else {
            if ((r = WBTi_MakeBlockResponse(o, (u32)out, size)) == 0) {
                r = ((s32 (*)(WBTContext *, u8 *, s32))WBTi_MakeRequest)(o, out, size);
            }
        }
        if (r == 0) {
            u32 v = flag ? 0xfffe : 1;
            out[0] = 1;
            Put16(out + 1, (u16)(s32)(u16)v);
            out[3] = 0;
            r = 4;
        }
    }
    return r;
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

/* request/notification message (0x9c bytes) */

/* queued request node (0xa4 bytes) */

static inline void PushFree_w189(WCtx_w189_WBTi_CompleteCommand *c, WBTCommandList *p, s32 n)
{
    WBTCommandList *r = p;
    while (--n >= 0) {
        r->next = c->free;
        c->free = r;
        r++;
    }
}

#pragma thumb on
void WBTi_CompleteCommand(WCtx_w189_WBTi_CompleteCommand *c, s32 cmd, s32 ch)
{
    WBTCommandList *req = c->req;
    WBTCommand *m = req != NULL ? &req->command : NULL;
    WChan_w189_WBTi_CompleteCommand *h = &c->ch[ch];
    u32 bit;
    if (m != NULL && m->seq == h->seq) {
        bit = 1 << ch;
        m->peerSeq = h->seq;
        m->peerBitmap = bit;
        if (m->targetBitmap & bit) {
            m->targetBitmap &= (u16)~bit;
            m->event = cmd;
            m->result = 0;
            if (req->callback != NULL) {
                req->callback(c->arg, m);
            } else if (m->callback != NULL) {
                m->callback(m);
            }
        }
        if (m->targetBitmap == 0) {
            req = c->req;
            c->req = req->next;
            PushFree_w189(c, req, 1);
            WBTi_StartCommand((WCtx_w189_WBTi_StartCommand *)c);
        }
    }
}

static inline u16 Get16_020dc4f4(const void *ptr) {
    const u8 *p = (const u8 *)ptr;
    return (u16)(p[0] | (p[1] << 8));
}

static inline u32 Get32_020dc4f4(const void *ptr) {
    const u8 *p = (const u8 *)ptr;
    return (u32)(p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24));
}

void WBT_CallPacketRecvHook(UnkCtx_020dc4f4 *ctx, u32 aid, const u8 *buf, u32 len) {
    u16 bitmap;
    s32 self;
    UnkRecv_020dc4f4 *e;
    u32 bit;
    WBTPeer *info;
    u8 cmd;

    info = &ctx->info[aid];
    bit = 1 << aid;

    ctx->mask &= ~bit;
    if (buf == NULL || len < 4) {
        return;
    }
    cmd = buf[0];
    bitmap = (u16)(buf[1] | (buf[2] << 8));
    info->seq = buf[3];
    info->command = cmd;
    self = ctx->f2ec;
    if (self != -1 && ((1 << self) & bitmap) && cmd < 0x11) {
        if (len >= data_02102c94[cmd].len) {
            if (kCommandInfo_wbt[cmd].isRequest) {
                if (cmd == 1) {
                } else if (cmd == 2) {
                    UnkSub_020dc4f4 *s = &ctx->u24.s;
                    s->f2 = Get16_020dc4f4(buf + 4);
                    s->f4 = Get16_020dc4f4(buf + 6);
                    ctx->u24.s.f0 = 0;
                    if (self != 0) {
                        ctx->f2f2 = s->f4;
                        ctx->f2f0 = s->f2;
                    }
                    ctx->mask |= bit;
                } else if (cmd == 10) {
                    UnkSub_020dc4f4 *s = &ctx->u24.s;
                    s->f9 = buf[4];
                    if (buf[4] > 9) {
                        s->f9 = 0;
                    }
                    MI_CpuCopy8(buf + 5, s, s->f9);
                    ctx->mask |= bit;
                } else if (cmd == 4 || cmd == 6) {
                    info->blockId = Get32_020dc4f4(buf + 4);
                    info->packetIndex = Get32_020dc4f4(buf + 8);
                    ctx->mask |= bit;
                } else if (cmd == 8) {
                    info->blockId = ctx->u24.id = Get32_020dc4f4(buf + 4);
                    ctx->mask |= bit;
                }
            } else if (kCommandInfo_wbt[cmd].isResponse) {
                WBTRecvToken *p = ctx->req ? (WBTRecvToken *)(ctx->req + 4) : NULL;
                if (p != NULL) {
                    if (cmd == 3) {
                        if (p->blockLength == 2) {
                            *(u16 *)((u8 *)p + 0x14) = Get16_020dc4f4(buf + 4);
                            *(s16 *)((u8 *)p + 0x16) = Get16_020dc4f4(buf + 6);
                            *(s16 *)((u8 *)p + 0x18) = Get16_020dc4f4(buf + 8);
                            if (ctx->f2ec != 0) {
                                ctx->f2f2 = *(s16 *)((u8 *)p + 0x18);
                                ctx->f2f0 = *(s16 *)((u8 *)p + 0x16);
                            }
                            WBTi_CompleteCommand((WCtx_w189_WBTi_CompleteCommand *)ctx, cmd, aid);
                        }
                    } else if (cmd == 11) {
                        if (p->blockLength == 10) {
                            WBTi_CompleteCommand((WCtx_w189_WBTi_CompleteCommand *)ctx, cmd, aid);
                        }
                    } else if (cmd == 5 || cmd == 7) {
                        if (p->blockLength == 4 || p->blockLength == 6) {
                            s32 ofs = Get32_020dc4f4(buf + 8);
                            u32 id = Get32_020dc4f4(buf + 4);
                            if (id == p->lastPacket && (bit & (*(u16 *)&p->recvCount))) {
                                e = (UnkRecv_020dc4f4 *)((u8 *)ctx + 0xb8 + aid * 0x24);
                                if (ofs >= e->fc) {
                                    WBTi_NotifyPeerEvent((WBTContext *)ctx, 0xf, aid, 6);
                                } else if (WBTi_StoreRecvPacket((WBTRecvToken *)e, ofs, ctx->f2f0, buf + 12)) {
                                    e->f14 = ofs;
                                }
                            }
                        }
                    } else if (cmd == 9) {
                        if (p->blockLength == 4 || p->blockLength == 6) {
                            if (p->lastPacket == Get32_020dc4f4(buf + 4)) {
                                WBTi_CompleteCommand((WCtx_w189_WBTi_CompleteCommand *)ctx, p->blockLength == 4 ? 5 : 7, aid);
                            }
                        }
                    }
                }
            } else {
                WBTi_NotifyPeerEvent((WBTContext *)ctx, 0xf, aid, 3);
            }
        }
    }
    if ((ctx->mask & bit) && cmd != 4 && cmd != 6) {
        WBTi_NotifyPeerEvent((WBTContext *)ctx, cmd, aid, 0);
    }
}

#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

/* request/notification message (0x9c bytes) */

/* queued request node (0xa4 bytes) */

/* registered entry (linked from WCtx.head) */

#pragma thumb on
void WBT_InitContext(WBTContext *c, void *arg, void (*cb)(void *arg, WBTCommand *m))
{
    c->userData = arg;
    c->callback = cb;
    c->lastBlockId = -1;
    c->lastPacketIndex = -1;
    c->previousPacketIndex = -1;
    c->command = NULL;
    c->commandPool = NULL;
    c->seq = 0;
    c->lastPeer = -1;
    c->requestBitmap = 0;
    MI_CpuFill8(&c->notify, 0, sizeof(c->notify));
    MI_CpuFill8(c->peer, 0, sizeof(c->peer));
    WBT_ResetContext(c, cb);
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

/* request/notification message (0x9c bytes) */

/* queued request node (0xa4 bytes) */

/* registered entry (linked from WCtx.head) */

#pragma thumb on
void WBT_ResetContext(WBTContext *c, void (*cb)(void *arg, WBTCommand *m))
{
    WBTCommandList *r;
    s32 i;
    c->myAid = -1;
    c->peerPacketLength = 0;
    c->ownPacketLength = 0;
    c->blocks = NULL;
    c->callback = cb;
    while ((r = c->command) != NULL) {
        c->command = r->next;
        r->command.command = 0;
    }
    c->notify.command = 0;
    c->notify.targetBitmap = 0;
    c->notify.peerBitmap = 0;
    for (i = 0; i < 16; i++) {
        c->peer[i].reportedSeq = 0;
    }
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

#pragma thumb on
void WBT_PostCommand(WCtx_w189_WBT_PostCommand *c, WReq_w189 *r, u16 mask, void (*cb)(void *arg, WMsg_w189 *m))
{
    u32 e = OS_DisableInterrupts();
    WReq_w189 *t;
    if (r != NULL) {
        t = (WReq_w189 *)c;
        while (t->next != NULL) {
            t = t->next;
        }
        t->next = r;
        r->next = NULL;
        r->msg.mask = mask;
        r->cb = cb;
        if (c->req == r) {
            WBTi_StartCommand((WCtx_w189_WBTi_StartCommand *)c);
        }
    }
    OS_RestoreInterrupts(e);
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

/* request/notification message (0x9c bytes) */

/* queued request node (0xa4 bytes) */

static inline void PushFree_w189_WBT_CancelCommand(WCtx_w189_WBT_CancelCommand *c, WBTCommandList *p, s32 n)
{
    WBTCommandList *r = p;
    while (--n >= 0) {
        r->next = c->free;
        c->free = r;
        r++;
    }
}

#pragma thumb on
s32 WBT_CancelCommand(WCtx_w189_WBT_CancelCommand *c, s32 mask)
{
    u32 ie;
    s32 i;
    WBTCommandList *req;
    WBTCommand *m;
    u16 *pm;
    s32 bit;
    ie = OS_DisableInterrupts();
    req = c->req;
    m = req != NULL ? &req->command : NULL;
    if (m != NULL) {
        mask &= m->targetBitmap;
        i = 0;
        pm = &m->targetBitmap;
        for (;; i++) {
            bit = 1 << i;
            if (bit > mask) {
                break;
            }
            if (!(bit & mask)) {
                mask &= ~bit;
            } else if (req->callback != NULL) {
                m->event = 0x10;
                *pm &= (u16)~bit;
                m->peerBitmap = bit;
                req->callback(c->arg, m);
            } else if (m->callback != NULL) {
                m->event = 0x10;
                *pm &= (u16)~bit;
                m->peerBitmap = bit;
                m->callback(m);
            }
        }
        if (m->targetBitmap == 0) {
            req = c->req;
            c->req = req->next;
            PushFree_w189_WBT_CancelCommand(c, req, 1);
            WBTi_StartCommand((WCtx_w189_WBTi_StartCommand *)c);
        }
    }
    OS_RestoreInterrupts(ie);
    return mask;
}

s32 WBT_CalcBitmapLength(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())_s32_div_f)((((s32)p1 + *(s16 *)((u8 *)p0 + 0x2f0)) - 0x1), *(s16 *)((u8 *)p0 + 0x2f0), *(s16 *)((u8 *)p0 + 0x2f0));
    return (((t0 + 0x1f) & ~0x1f) << 2);
}

#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

/* request/notification message (0x9c bytes) */

/* queued request node (0xa4 bytes) */

/* registered entry (linked from WCtx.head) */

#pragma thumb on
s32 WBT_SetPacketLength(WBTContext *c, s32 a, s32 b)
{
    WBTCommand *m = c->command != NULL ? &c->command->command : NULL;
    if (m == NULL || (m->command != 4 && m->command != 6)) {
        c->ownPacketLength = a - 14;
        c->peerPacketLength = b - 14;
    }
    return 0;
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

/* registered entry (linked from WCtx.head) */

#pragma thumb on
BOOL WBT_RegisterBlock(WCtx_w189_WBT_RegisterBlock *c, WBTBlockInfoList *e, u32 id, const void *info, u8 *data, u32 f4)
{
    u32 ie = OS_DisableInterrupts();
    WBTBlockInfoList **pp = &c->head;
    WBTBlockInfoList *p;
    for (p = *pp; p != NULL; p = p->next) {
        if (p->info.id == id) {
            return FALSE;
        }
        pp = &p->next;
    }
    *pp = e;
    e->next = NULL;
    e->info.id = id;
    e->info.blockLength = f4;
    if (info == NULL) {
        MI_CpuFill8(e->info.userInfo, 0, sizeof(e->info.userInfo));
    } else {
        MI_CpuCopy8(info, e->info.userInfo, sizeof(e->info.userInfo));
    }
    e->data = data;
    e->permissionBitmap = 0;
    e->isCallbackBlock = data == NULL ? 1 : 0;
    OS_RestoreInterrupts(ie);
    return TRUE;
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

/* registered entry (linked from WCtx.head) */

#pragma thumb on
WBTBlockInfoList *WBT_UnregisterBlock(WCtx_w189_WBT_UnregisterBlock *c, u32 id)
{
    WBTBlockInfoList *found = NULL;
    u32 ie = OS_DisableInterrupts();
    WBTBlockInfoList **pp = &c->head;
    WBTBlockInfoList *p;
    for (p = *pp; p != NULL; p = p->next) {
        if (p->info.id == id) {
            found = p;
            *pp = p->next;
            break;
        }
        pp = &p->next;
    }
    OS_RestoreInterrupts(ie);
    return found;
}
#pragma thumb reset

/* bounded output buffer used by the formatter */

/* bitmap-tracked block pool */

/* request/notification message (0x9c bytes) */

/* queued request node (0xa4 bytes) */

/* registered entry (linked from WCtx.head) */

#pragma thumb on
s32 WBTi_GetRegisteredCount(WBTContext *c)
{
    s32 n = 0;
    u32 ie = OS_DisableInterrupts();
    WBTBlockInfoList *p;
    for (p = c->blocks; p != NULL; p = p->next) {
        n++;
    }
    OS_RestoreInterrupts(ie);
    return n;
}
#pragma thumb reset

