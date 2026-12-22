#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

typedef struct {
    u32 start;
    u32 len;
    u32 age;
} UnkSeg_020b9d30;

typedef struct {
    u32 owner;
    s32 state;
    u8 type;
    u8 pad9;
    u16 lport;
    u8 padc[0xc];
    u16 rport;
    u16 pad1a;
    u32 ip;
    u32 f20;
    u32 rcvnxt;
    u32 f28;
    u32 time;
    u16 wnd;
    u8 retry;
    u8 sack;
    u32 seq;
    u16 f38;
    u16 mss;
    u8 pad3c[0xc];
    u32 cap;
    u8 pad4c[4];
    u32 got;
    u8 pad54[4];
    u8 *pkt;
    u8 pad5c[0x14];
    UnkSeg_020b9d30 seg[4];
} UnkTcb_020b9d30;

typedef struct {
    u16 sport;
    u16 dport;
    u16 seq[2];
    u16 ack[2];
    u8 off;
    u8 flags;
    u16 wnd;
    u16 sum;
    u16 urg;
    u16 opt[2];
    u16 sack[4][4];
} UnkHdr_020b9d30;

typedef struct { u8 pad[4]; void *f4; } UnkStruct_02129724;
extern UnkStruct_02129724 data_02129724;
extern u8 data_02122210[];
extern u8 data_02121eb6[];

u32 func_020d83fc(void);
void func_020d8410(u32 e);
u64 func_020d7dd8(void);
u32 func_020b9290(const void *p, u32 len, u32 sum);
u16 func_020b9350(u16 sum);
void func_020b9a94(void *pkt, u32 hlen, const void *data, u32 dlen, u32 dst, u8 proto);

static inline u16 SWAP16(u16 x) {
    return (u16)((x >> 8) | (x << 8));
}
/* pseudo-header halfword, stored just before the TCP header */
#define PH(h, off) (*(u16 *)((u8 *)(h) - (off)))
/* halfword k of SACK block i; the byte-offset form is needed to match */
#define SACK(h, i, k) (*(u16 *)((u8 *)(h) + 0x18 + (i) * 8 + (k) * 2))

/* build and send one TCP segment; returns the payload length used */
u32 func_020b9d30(void *data, u32 len, UnkTcb_020b9d30 *t, u8 flags) {
    UnkHdr_020b9d30 *h;
    s32 nblk;
    u32 syn;
    u32 hlen;
    s32 best;
    s32 prev;
    s32 i;
    u32 ie;
    u32 opt;
    u16 m;
    u32 max;

    if (!(flags & 5) && t->type == 0) {
        return len;
    }
    if (data_02129724.f4 == data_02122210) {
        h = (UnkHdr_020b9d30 *)data_02121eb6;
    } else {
        h = (UnkHdr_020b9d30 *)(t->pkt + 0x22);
    }
    syn = flags & 2;
    if (syn) {
        hlen = 0x1c;
    } else if ((flags & 0x10) && t->sack && t->seg[0].start != 0) {
        prev = -1;
        best = prev;
        nblk = 0;
        ie = func_020d83fc();
        for (;;) {
            for (i = 0; i < 4 && t->seg[i].start != 0; i++) {
                if ((best < 0 || t->seg[best].age < t->seg[i].age) && (prev < 0 || t->seg[i].age < t->seg[prev].age)) {
                    best = i;
                }
            }
            if (best < 0) {
                break;
            }
            prev = best;
            SACK(h, nblk, 0) = SWAP16((t->rcvnxt + t->seg[best].start - t->got) >> 16);
            SACK(h, nblk, 1) = SWAP16(t->rcvnxt + t->seg[best].start - t->got);
            SACK(h, nblk, 2) = SWAP16((t->rcvnxt + t->seg[best].start - t->got + t->seg[best].len) >> 16);
            SACK(h, nblk, 3) = SWAP16(t->rcvnxt + t->seg[best].start - t->got + t->seg[best].len);
            best = -1;
            nblk++;
        }
        func_020d8410(ie);
        opt = 0x01010500 | (nblk * 8 + 2);
        h->opt[0] = SWAP16(opt >> 16);
        h->opt[1] = SWAP16(opt);
        hlen = nblk * 8 + 0x18;
        m = t->mss;
        if (m >= data_02121dd8.mtu) {
            m = data_02121dd8.mtu;
        }
        max = m - 4 - nblk * 8;
        if (len > max) {
            len = max;
            len &= ~1;
        }
    } else {
        hlen = 0x14;
    }
    PH(h, 0xc) = SWAP16(data_02121dd8.ip >> 16);
    PH(h, 0xa) = SWAP16(data_02121dd8.ip);
    PH(h, 0x8) = SWAP16(t->ip >> 16);
    PH(h, 0x6) = SWAP16(t->ip);
    PH(h, 0x4) = 0x600;
    PH(h, 0x2) = SWAP16(hlen + len);
    h->sport = SWAP16(t->lport);
    h->dport = SWAP16(t->rport);
    h->seq[0] = SWAP16(t->seq >> 16);
    h->seq[1] = SWAP16(t->seq);
    t->f28 = t->rcvnxt;
    h->ack[0] = SWAP16(t->rcvnxt >> 16);
    t->f28 = t->rcvnxt;
    h->ack[1] = SWAP16(t->rcvnxt);
    h->off = hlen << 2;
    h->flags = flags;
    t->wnd = t->cap - t->got;
    h->wnd = SWAP16(*(volatile u16 *)&t->wnd);
    h->sum = 0;
    h->urg = 0;
    if (syn) {
        h->opt[0] = SWAP16((u32)(data_02121dd8.mtu + 0x02040000) >> 16);
        h->opt[1] = SWAP16(data_02121dd8.mtu + 0x02040000);
        h->sack[0][0] = 0x101;
        h->sack[0][1] = 0x204;
    }
    if (flags & 0x10) {
        t->retry = 0;
        t->time = func_020d7dd8();
    }
    {
        u16 sum = func_020b9350(func_020b9290(data, len, func_020b9290((u8 *)h - 0xc, hlen + 0xc, 0)));
        h->sum = SWAP16(sum);
    }
    t->seq += len;
    if (flags & 3) {
        t->seq++;
    }
    func_020b9a94(h, hlen, data, len, t->ip, 6);
    return len;
}

#pragma thumb reset
