#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 blk[3][0x40];
    u8 c0;
    u8 c1;
} Mem_02041920;

typedef struct {
    u32 type : 8;
    u32 aid : 4;
    u32 dst : 4;
    u32 size : 16;
} Hdr_02041920;

typedef struct {
    Hdr_02041920 hdr;
    u32 f4;
    u32 f8;
    u32 fc;
} Msg_02041920;

typedef void (*Fn_02041920)(void *obj, Msg_02041920 *msg);

typedef struct {
    void *obj;
    Fn_02041920 fn;
} Cb_02041920;

typedef struct {
    s32 hist[16];
    s32 avg;
    s32 idx;
    s32 sum;
    s32 cnt;
} Stat_02041920;

typedef struct {
    u8 pad0[4];
    u32 q;                      /* 0x004 */
    Mem_02041920 *tab[4];       /* 0x008 */
    u8 f18[0x40];
    u8 f58[0x18];               /* 0x058 */
    u8 e70[4][0x18];            /* 0x070 */
    u32 members;                /* 0x0d0 */
    u8 active;                  /* 0x0d4 */
    u8 ch;                      /* 0x0d5 */
    u8 padd6[0xdc - 0xd6];
    u8 queue[0x110 - 0xdc];     /* 0x0dc */
    Cb_02041920 cbs[4];         /* 0x110 */
    Cb_02041920 cb130;          /* 0x130 */
    Cb_02041920 cb138;          /* 0x138 */
    u8 pad140[0x148 - 0x140];
    u32 seq[4];                 /* 0x148 */
    Stat_02041920 st1[4];       /* 0x158 */
    Stat_02041920 st2[4];       /* 0x298 */
    u32 arr3d8[4];              /* 0x3d8 */
    u8 pad3e8[0x3f8 - 0x3e8];
    u32 f3f8;                   /* 0x3f8 */
    u8 f3fc[0xc];               /* 0x3fc */
} Grp_02041920;

typedef struct {
    Hdr_02041920 hdr;
    u8 data[0x18];
} Pkt1_02041920;

typedef struct {
    Hdr_02041920 hdr;
    u8 data[0xc];
} Pkt2_02041920;

extern u32 data_027e018c;

void func_020d5174(void *dst, s32 c, u32 n);
void func_020d5040(u32 v, void *dst, u32 n);
void func_020d5058(const void *src, void *dst, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
u8 *func_0204042c(u32 q, s32 type, s32 size);
void func_02040484(u32 q, u8 *m);
void func_02042a08(u32 a, u32 idx);
void func_02042a2c(u32 a, u32 idx, s32 c);
s32 func_02042fb8(u32 a);
s32 func_020751c8(void *p);
void func_02041454(void *q);
Msg_02041920 *func_0204140c(void *q);
void func_02041420(void *q);
void func_02042994(Grp_02041920 *o);
BOOL func_02042a84(u32 a, u32 idx, s32 c);
void func_02042a58(u32 a, u32 idx, s32 c);
void func_020431f4(u32 mgr, void *pkt, s32 a, s32 size);

static inline BOOL IsActive_02041920(Mem_02041920 *p, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return p->c1;
}

static inline BOOL IsMember_02041920(Grp_02041920 *o, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return o->tab[idx]->c1;
}

static inline void Leave_02041920(Grp_02041920 *o, u8 idx)
{
    Mem_02041920 *p = o->tab[idx];
    u8 *m;
    if (IsActive_02041920(p, idx)) {
        p->c1 = 0;
        o->members &= ~(1 << idx);
        if (idx == o->ch) {
            o->active = 0;
            o->ch = 0;
            m = func_0204042c(o->q, 10, 0);
        } else {
            m = func_0204042c(o->q, 11, 1);
            m[0xc] = idx;
        }
        func_02040484(o->q, m);
        func_02042a08(o->f3f8, idx);
    }
}

static inline void Clr_02041920(Mem_02041920 *p)
{
    u32 j;
    for (j = 0; j < 3; j++) {
        if (j != 2) {
            func_020d5174(p->blk[j], 0, 0x40);
        }
    }
    p->c0 = 0;
    p->c1 = 0;
}

static inline void Join_02041920(Grp_02041920 *o, u8 idx)
{
    Mem_02041920 *p = o->tab[idx];
    u8 *m;
    Clr_02041920(p);
    p->c1 = 1;
    o->members |= 1 << idx;
    func_020d5040(0, o->e70[idx], 0x18);
    m = func_0204042c(o->q, 7, 1);
    m[0xc] = idx;
    func_02040484(o->q, m);
    func_02042a2c(o->f3f8, idx, 1);
    if (func_02042fb8(data_027e018c) == 1 || func_02042fb8(data_027e018c) == 2) {
        if (func_020751c8(o->f3fc)) {
            func_02042a2c(o->f3f8, idx, 2);
        }
    }
}

static inline void Stat_02041920_upd(Stat_02041920 *s)
{
    if (s->cnt < 16)
        s->avg = s->sum / ++s->cnt;
    else
        s->avg = s->sum / 16;
}

#define MIN_(a, b) ((a) <= (b) ? (a) : (b))

void func_02041920(Grp_02041920 *o)
{
    Pkt1_02041920 pkt1;
    Pkt2_02041920 pkt2;
    u8 buf[0xc];
    u32 flags;
    Msg_02041920 *msg;

    if (o->active == 0) {
        func_02041454(o->queue);
        return;
    }
    while ((msg = func_0204140c(o->queue)) != NULL) {
        switch (msg->hdr.type) {
        case 0x38: {
            u32 size = msg->hdr.size - 4;
            Mem_02041920 *p = o->tab[msg->hdr.aid];
            Cb_02041920 *cb;
            func_020d5208(&msg->f4, p->blk[1 - p->c0], MIN_(size, 0x40));
            func_020d5208(&msg->f4, p->blk[2], MIN_(size, 0x40));
            p->c0 = 1 - p->c0;
            cb = &o->cbs[msg->hdr.aid];
            if (cb->fn != NULL)
                cb->fn(cb->obj, msg);
            break;
        }
        case 0x39: {
            u32 i;
            for (i = 0; i < 4; i++) {
                if (i == o->ch)
                    continue;
                if (IsMember_02041920(o, i)) {
                    if (!(*(u16 *)&msg->f4 & (1 << i)))
                        Leave_02041920(o, i);
                } else {
                    if (*(u16 *)&msg->f4 & (1 << i))
                        Join_02041920(o, i);
                }
            }
            break;
        }
        case 0x37:
            if (o->cb130.fn != NULL)
                o->cb130.fn(o->cb130.obj, msg);
            break;
        case 0x3b: {
            u32 aid = msg->hdr.aid;
            if (msg->f4 == o->seq[aid]) {
                u32 now = *(vu32 *)0x02fffc3c; s32 rtt = now - msg->f8;
                s32 ofs = msg->fc - ((rtt + 1) >> 1) - msg->f8;
                Stat_02041920 *s1 = &o->st1[aid];
                Stat_02041920 *s2 = &o->st2[aid];
                s1->sum -= s1->hist[s1->idx];
                s2->sum -= s2->hist[s2->idx];
                s1->hist[s1->idx] = ofs;
                s2->hist[s2->idx] = rtt;
                s1->sum += ofs;
                s2->sum += rtt;
                if (++s1->idx == 16)
                    s1->idx = 0;
                if (++s2->idx == 16)
                    s2->idx = 0;
                Stat_02041920_upd(s1);
                Stat_02041920_upd(s2);
            }
            break;
        }
        case 0x3c:
            o->arr3d8[msg->hdr.aid] = msg->f4;
            func_02042994(o);
            if (o->cb138.fn != NULL)
                o->cb138.fn(o->cb138.obj, msg);
            break;
        case 0x3d:
            if (func_02042a84(o->f3f8, msg->hdr.aid, 1)) {
                u16 *s;
                func_02042a58(o->f3f8, msg->hdr.aid, 1);
                func_020d5058(&msg->f4, o->e70[msg->hdr.aid], 0x18);
                s = (u16 *)&msg->f4;
                while (*s != 0)
                    s++;
            }
            break;
        case 0x3e:
            if (func_02042a84(o->f3f8, msg->hdr.aid, 2)) {
                u32 q;
                func_02042a58(o->f3f8, msg->hdr.aid, 2);
                q = o->q;
                func_020d5208(&msg->f4, buf, 0xc);
                if (func_020751c8(buf)) {
                    u8 *m = func_0204042c(q, 8, 0xd);
                    m[0xc] = msg->hdr.aid;
                    func_020d5208(&msg->f4, m + 0xd, 0xc);
                    func_02040484(q, m);
                }
            }
            break;
        case 0x3f:
            flags = msg->f4;
            if (flags & 1) {
                flags &= ~1;
                pkt1.hdr.type = 0x3d;
                pkt1.hdr.size = 0x1c;
                pkt1.hdr.aid = o->ch;
                pkt1.hdr.dst = 1 << msg->hdr.aid;
                func_020d5058(o->f58, pkt1.data, 0x18);
                func_020431f4(data_027e018c, &pkt1, 0, 0x28);
            }
            if (flags & 2) {
                flags &= ~2;
                pkt2.hdr.type = 0x3e;
                pkt2.hdr.size = 0x10;
                pkt2.hdr.aid = o->ch;
                pkt2.hdr.dst = 1 << msg->hdr.aid;
                func_020d5208(o->f3fc, pkt2.data, 0xc);
                func_020431f4(data_027e018c, &pkt2, 0, 0x28);
            }
            if (flags != 0) {
                u8 *m = func_0204042c(o->q, 9, 5);
                m[0xc] = msg->hdr.aid;
                func_020d5208(&flags, m + 0xd, 4);
                func_02040484(o->q, m);
            }
            break;
        }
        func_02041420(o->queue);
    }
}

#pragma thumb reset
