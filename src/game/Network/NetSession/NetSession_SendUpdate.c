// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x02117830-0x02117834
#include <nitro/types.h>

typedef struct {
    u32 type : 8;
    u32 src : 4;
    u32 dst : 4;
    u32 size : 16;
} UnkHdr_02042434;

typedef struct {
    UnkHdr_02042434 hdr;
    u32 a;
    u32 b;
} UnkMsgA_02042434;

typedef struct {
    UnkHdr_02042434 hdr;
    u8 data[0x40];
} UnkMsgB_02042434;

typedef struct {
    u8 blk[3][0x40];
    u8 c0;
    u8 c1;
} UnkSub_02042434;

typedef struct {
    void *heap;
    u32 f4;
    UnkSub_02042434 *tab[4];
    u8 pad18[0xd0 - 0x18];
    u32 fd0;
    u8 fd4;
    u8 fd5;
    u8 pad_d6[0xfc - 0xd6];
    u32 ffc;
    u8 pad100[0x140 - 0x100];
    u32 f140;
    u32 f144;
    u32 f148[4];
    u8 pad158[0x43c - 0x158];
    u32 f43c;
} UnkObj_02042434;

struct UnkConn_02042434 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void send(void *msg, s32 flag);
};

extern "C" {
extern u32 data_027e018c;
void MI_CpuCopy8(const void *src, void *dst, u32 n);
s32 NetLink_GetType(UnkConn_02042434 *c);
void *NetManager_GetWfsShare(u32 m);
BOOL WfsShare_GetBusyBitmap(void *p);
void NetSession_SendUpdate(UnkObj_02042434 *o, UnkConn_02042434 *c);
}

#pragma thumb on

void NetSession_SendUpdate(UnkObj_02042434 *o, UnkConn_02042434 *c)
{
    static u32 wait;
    UnkMsgB_02042434 msg2;
    UnkMsgB_02042434 msg3;
    UnkMsgB_02042434 msg4;
    UnkMsgA_02042434 msg1;
    u32 ch;
    u32 k;
    u32 others;
    u32 bit;
    UnkSub_02042434 *s;
    UnkHdr_02042434 *h;

    ch = o->fd5;
    if (!o->fd4) {
        return;
    }
    if (o->f144 != 0) {
        o->f144--;
    } else {
        others = o->fd0 & ~(1 << ch);
        if (others) {
            o->f144 = 0x1e;
            for (k = 0; k < 4; k++) {
                if (++o->f140 >= 4) {
                    o->f140 = 0;
                }
                if (others & (1 << o->f140)) {
                    msg1.hdr.type = 0x3a;
                    msg1.hdr.size = 0xc;
                    msg1.hdr.src = o->fd5;
                    msg1.hdr.dst = 1 << o->f140;
                    o->f148[o->f140]++;
                    msg1.a = o->f148[o->f140];
                    msg1.b = *(vu32 *)0x02fffc3c;
                    c->send(&msg1, 0);
                    break;
                }
            }
        }
    }

    if (NetLink_GetType(c) == 2) {
        if (o->f43c != 0) {
            o->f43c--;
        } else {
            h = &msg2.hdr;
            h->type = 0x38;
            h->size = 0x44;
            h->src = ch;
            h->dst = 1;
            s = o->tab[ch];
            MI_CpuCopy8(s->blk[s->c0], h + 1, 0x40);
            c->send(h, 0);
        }
    }
    if (NetLink_GetType(c) == 3) {
        u32 j; u32 ot; u32 m;
        ot = o->fd0 & ~(1 << o->fd5);
        if (!ot) {
            return;
        }
        for (j = 0; j < 4; j++) {
            if (++o->ffc >= 4) {
                o->ffc = 0;
            }
            m = 1 << o->ffc;
            if (ot & m) {
                break;
            }
        }
        if (o->f43c != 0) {
            o->f43c--;
        } else {
            h = &msg3.hdr;
            h->type = 0x38;
            h->size = 0x44;
            h->src = ch;
            h->dst = m;
            s = o->tab[ch];
            MI_CpuCopy8(s->blk[s->c0], h + 1, 0x40);
            c->send(h, 0);
        }
    }
    if (NetLink_GetType(c) == 1) {
        if (NetManager_GetWfsShare(data_027e018c) != 0) {
            if (WfsShare_GetBusyBitmap(NetManager_GetWfsShare(data_027e018c))) {
                wait = 8;
            }
            if (wait != 0) {
                wait--;
                return;
            }
        }
        others = o->fd0 & ~(1 << o->fd5);
        if (others) {
            for (k = 0; k < 4; k++) {
                if (k == 0 || ((1 << k) & others)) {
                    bit = ~(1 << k) & others;
                    if (bit) {
                        if (o->f43c != 0) {
                            o->f43c--;
                        } else {
                            h = &msg4.hdr;
                            h->type = 0x38;
                            h->size = 0x44;
                            h->src = k;
                            h->dst = bit;
                            s = o->tab[k];
                            MI_CpuCopy8(s->blk[s->c0], h + 1, 0x40);
                            c->send(h, 0);
                        }
                    }
                }
            }
        }
    }
}

#pragma thumb reset
