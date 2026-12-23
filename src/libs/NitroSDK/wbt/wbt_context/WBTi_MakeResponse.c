#include <nitro/types.h>
#include "w189/wchan.h"

typedef struct {
    u8 pad0[0x14];
    u32 id;
    u32 off;
    u8 *data;
    s16 len;
} UnkNote_020dbda8;

s32 WBTi_GetRegisteredCount(WCtx_w189 *c);
u8 *WBTi_GetBlockBuffer(WCtx_w189 *c, u32 id, s32 off);
void WBTi_NotifyPeerEvent(WCtx_w189 *c, s32 type, s32 ch, u8 *data);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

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
s32 WBTi_MakeResponse(WCtx_w189 *c, s32 aid, u8 *buf, s32 unused, s32 type, BOOL force)
{
    s32 ret = 0;
    WChan_w189 *ch = &c->ch[aid];
    BOOL done = FALSE;

    if (type == 2) {
        Hdr(buf, 3, 1 << aid, ch->seq);
        Put16(buf + 4, (u16)WBTi_GetRegisteredCount(c));
        Put16(buf + 6, c->stride);
        { u8 *q = buf + 8; Put16(q, c->blk); }
        ret = 10;
        done = TRUE;
    } else if (type == 8) {
        u32 v = ch->f4;
        Hdr(buf, 9, 1 << aid, ch->seq);
        Put32(buf + 4, v);
        ret = 8;
        done = TRUE;
    } else if (type == 0xa) {
        Hdr(buf, 0xb, 1 << aid, ch->seq);
        ret = 4;
        done = TRUE;
    } else if (type == 4) {
        u32 id = ch->f4;
        s32 i;
        WEnt_w189 *e;
        e = c->head;
        while (e != NULL) {
            if (e->id == id) {
                break;
            }
            e = e->next;
        }
        if (e != NULL) {
            s32 off = ch->f8;
            s32 len;
            u8 *data;
            BOOL ok;
            if (id >= 1000) {
                if (id == c->f300) {
                    s32 n = DivUp(e->f4, c->stride, &i);
                    for (; i < 3 && (off == c->f304 || off == c->f308); i++) {
                        if (++off >= n) {
                            off = 0;
                        }
                    }
                }
                c->f300 = id;
                c->f308 = c->f304;
                c->f304 = off;
            }
            len = c->stride;
            data = NULL;
            ok = FALSE;
            if (e->data != NULL) {
                data = WBTi_GetBlockBuffer(c, id, off);
                ok = TRUE;
            } else if (e->f32 == 1) {
                UnkNote_020dbda8 *r = (UnkNote_020dbda8 *)&c->notify;
                r->id = id;
                r->len = len;
                r->data = data;
                r->off = off;
                WBTi_NotifyPeerEvent(c, 0xd, aid, data);
                if (r->data != NULL) {
                    id = r->id;
                    off = r->off;
                    data = r->data;
                    len = r->len;
                    ok = TRUE;
                }
            }
            if (ok) {
                u32 bits = c->f2ec == 0 ? 0xfffe : 1;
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
        u32 id = ch->f4;
        s32 off = ch->f8;
        s32 len = c->stride;
        u8 *data = WBTi_GetBlockBuffer(c, id, off);
        if (force || data != NULL) {
            u32 bits = 0xffff;
            if (c->f2ec != 0) {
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
        c->f30c &= ~(1 << aid);
    }
    return ret;
}
#pragma thumb reset
