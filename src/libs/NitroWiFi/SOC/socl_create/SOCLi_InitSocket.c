#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xfc];
    u16 ffc;
    u8 padfe[0x10a - 0xfe];
    u16 f10a;
    u32 f10c;
    u32 f110;
    u8 data[4];
} W68BufA;

typedef struct {
    u8 pad0[0xf8];
    u8 ff8[0xc];
    u32 f104;
    u32 f108;
    void *f10c;
    u8 data[4];
} W68BufB;

typedef struct {
    s8 f0;
    s8 f1;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
    u16 fe;
    u8 f10[4];
    u8 f14[4];
} W68IfCfg;

typedef struct W68If W68If;
struct W68If {
    u8 pad0[0x48];
    u8 f48[0xc];
    u8 f54[8];
    u8 f5c[8];
    u8 f64[0x3c];
    W68BufA *fa0;
    W68BufB *fa4;
    u8 pada8[6];
    s8 fae;
    s8 faf;
    u8 padb0[0xc];
    u8 bufs[4];
};

extern W68If *SOCLiUDPSendSocket;

u8 *SOCLi_InitCommandPipe(void *data, void *buf, const void *cfg);
u8 *SOCLi_InitSocketBuffer(u8 *p, void *dst, u16 n);

u8 *SOCLi_InitSocket(W68If *o, const W68IfCfg *c) {
    W68BufA *a;
    W68BufB *b;
    u8 *p;
    o->faf = c->f0;
    o->fae = c->f1;
    p = o->bufs;
    if (c->f2 != 0) {
        a = (W68BufA *)p;
        o->fa0 = a;
        a->ffc = c->f4;
        p = SOCLi_InitCommandPipe(a->data, a, c->f10);
        p = SOCLi_InitSocketBuffer(p, o->f48, c->f2);
        p = SOCLi_InitSocketBuffer(p, o->f5c, c->f8);
        a->f10a = c->fe;
        a->f110 = 0;
        a->f10c = 0;
    }
    if (c->f6 != 0) {
        b = (W68BufB *)p;
        o->fa4 = b;
        b->f10c = o;
        p = SOCLi_InitCommandPipe(b->data, b, c->f14);
        p = SOCLi_InitSocketBuffer(p, o->f54, c->f6);
        p = SOCLi_InitSocketBuffer(p, o->f64, c->fa);
        p = SOCLi_InitSocketBuffer(p, b->ff8, c->fc);
        b->f104 = b->f108 = 0;
    } else {
        o->fa4 = SOCLiUDPSendSocket->fa4;
    }
    return p;
}

#pragma thumb reset
