#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 pad4[0x14];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
    u32 f20;
    int f24;
    u8 *f28;
    int f2c;
    int f30;
    int f34;
} W68SoCfg;

typedef struct {
    W68SoCfg *cfg;
    u32 f4;
} W68SoGlob;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u8 padc[8];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
    u32 f1c;
    void *f20;
    u32 f24;
    u32 f28;
    u8 pad2c[0x10];
    u32 f3c;
} W68SoState;

typedef struct {
    u32 f0;
    u8 pad4[8];
    void *fc;
    u8 pad10[0xc];
    void *f1c;
    u32 f20;
    int f24;
    u32 f28;
    u8 pad2c[4];
} W68SoIf;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
} W68SoTcp;

extern W68SoGlob data_021136cc;
extern W68SoIf data_02121be0;
extern W68SoState data_02121bd0;
extern W68SoTcp data_021136f0;
extern u32 data_02121e28;

void func_020d5174(void *p, int v, int n);
void func_020b6efc(void);
void func_020b6eec(void);
void func_020b6ea8(void);
void func_020b95f8(void);
void func_020b8400(void);
void func_020b8850(void);
void func_020b9268(int n);
void func_020b5c04(void (*cb)(void));
void func_020b91f8(void (*cb)(void));
void func_020b8f7c(void (*cb)(void));
void func_020b904c(W68SoIf *p);

void func_020b6dac(void) {
    W68SoIf *ifp = &data_02121be0;
    W68SoCfg *cfg = data_021136cc.cfg;
    int mtu;
    int win;
    func_020d5174(ifp, 0, 0x30);
    data_02121bd0.alloc = cfg->alloc;
    data_02121bd0.free = cfg->free;
    data_02121bd0.f20 = func_020b6efc;
    data_02121bd0.f24 = 0;
    data_02121bd0.f28 = 0;
    data_02121bd0.f3c = data_02121bd0.f0;
    if (cfg->f24 != 0) {
        ifp->f20 = cfg->f24;
    } else {
        ifp->f20 = data_021136cc.f4;
    }
    if (cfg->f28 != 0) {
        ifp->f1c = cfg->f28;
    } else {
        ifp->f1c = data_021136cc.cfg->alloc(ifp->f20);
    }
    mtu = cfg->f30;
    if (mtu == 0) {
        mtu = 0x240;
    }
    if (mtu > 0x5dc) {
        mtu = 0x5dc;
    } else if (mtu < 0x240) {
        mtu = 0x240;
    }
    win = cfg->f34;
    if (win == 0) {
        win = 0x10c0;
    }
    mtu -= 0x28;
    ifp->f24 = mtu;
    data_021136f0.f2 = win;
    data_021136f0.f4 = mtu * 2;
    data_02121e28 = 0;
    if (cfg->f0 != 0) {
        data_02121bd0.f8 = 1;
        ifp->f0 = 0;
        ifp->fc = func_020b6eec;
        ifp->f28 = data_02121bd0.f4;
    } else {
        data_02121bd0.f8 = 0;
        ifp->f0 = 1;
        ifp->fc = func_020b6ea8;
    }
    func_020b9268(cfg->f2c ? cfg->f2c : 0xb);
    func_020b5c04(func_020b95f8);
    func_020b91f8(func_020b8400);
    func_020b8f7c(func_020b8850);
    func_020b904c(ifp);
}

#pragma thumb reset
