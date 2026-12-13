#include <nitro/types.h>
#include <w71/card.h>

#pragma thumb on

extern W71Card data_02128940;
extern W71Rom data_02128f80;
extern u32 data_02113a5c[];
extern u8 data_02128f90[];

void func_020c9564(void);
u32 func_020c96c4(void);
void func_020d86f4(void);
BOOL func_020c981c(W71Card *c, BOOL set, void (*cb)(void *), void *arg);
void *func_020c98b8(u32 dma);
void func_020ca234(void);
void func_020ca0a4(void);
void func_020ca2d8(W71Card *c);
BOOL func_020ca258(u32 dma, u32 src, u32 dst, u32 len);
u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020c98e4(u32 a, u32 b, u32 c);
void func_020c98f8(u32 a, u32 b, u32 c);
void func_020ca1e0(void *p);
void func_020ca49c(void);
BOOL func_020c9790(void (*task)(W71Card *), BOOL async);

void func_020ca314(u32 dma, u32 src, u32 dst, u32 len, void (*cb)(void *), void *arg, BOOL async) {
    W71Card *c = &data_02128940;
    func_020c9564();
    if (!(func_020c96c4() & 4)) {
        func_020d86f4();
    }
    func_020c981c(c, TRUE, cb, arg);
    c->dmaIf = (W71DmaIf *)func_020c98b8(dma);
    c->dma = c->dmaIf ? (s32)(dma & 3) : -1;
    if ((u32)c->dma <= 3) {
        c->dmaIf->stop(c->dma);
    }
    src += data_02128f80.base;
    c->src = src;
    c->dst = dst;
    c->len = len;
    data_02128f80.f14 = (void *)func_020ca234;
    data_02128f80.f18 = 0;
    data_02128f80.f1c = src;
    data_02128f80.f20 = dst;
    data_02128f80.f24 = len;
    data_02128f80.f28 = 0;
    if (data_02128f80.readFunc == (void *)func_020ca0a4 && func_020ca258(c->dma, dst, src, len)) {
        u32 en = func_020d83fc();
        if (data_02128f80.f4) {
            func_020c98e4(c->dst, c->len, c->fc);
        }
        if (data_02113a5c[1]) {
            func_020c98f8(c->dst, c->len, c->f10);
        }
        func_020d8410(en);
        func_020ca1e0(data_02128f90);
        if (!async) {
            func_020ca49c();
        }
    } else {
        if (data_02128f80.f4) {
            func_020c98e4(c->dst, c->len, c->fc);
        }
        func_020c9790(func_020ca2d8, async);
    }
}

#pragma thumb reset
