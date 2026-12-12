#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
    void *f8;
    void *fc;
    void *f10;
    u64 seed;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
} W68TcpCfg;

typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} W68Rand64;

static inline void W68_InitRand64(W68Rand64 *r, u64 seed) {
    r->x = seed;
    r->mul = 0x5d588b656c078965ULL;
    r->add = 0x269ec3ULL;
}

static inline u32 W68_Rand64(W68Rand64 *r, u32 max) {
    r->x = r->mul * r->x + r->add;
    return (u32)(((r->x >> 32) * max) >> 32);
}

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    u16 f4;
    u16 f6;
    u8 pad8[4];
    u32 fc;
    u8 pad10[4];
    void *f14;
    void *f18;
    u8 pad1c[4];
    u32 f20;
    u32 f24;
    void *f28;
    u8 pad2c[0xc];
    u32 f38;
    u8 pad3c[8];
    void *f44;
    u8 pad48[0x14];
    u32 f5c;
    u32 f60;
    u32 f64;
    u8 pad68[0x10];
    W68Rand64 rng;
} W68TcpState;

extern W68TcpState data_02121dd8;
extern u8 data_02121e40[];
extern u32 data_0211372c;
extern u8 data_02122210[];
extern u8 data_02122150[];
extern u8 data_02122090[];
extern u8 data_02123fa0[];
extern u8 data_021237a0[];
extern u8 data_02122fa0[];
extern u8 data_02121e68[];

void func_02000b64(void *p);
u64 func_020d7dd8(void);
void func_020b9044(void);
void func_020b9048(void);
void func_020d8564(void *p);
void func_020d6b04(void *th, void (*fn)(void *), void *arg, void *stack, u32 size, u32 prio);
void func_020d6da8(void *th);
void func_020d7ef0(void *p);
void func_020bb318(void *);
void func_020bbbcc(void *);
void func_020bbf18(void *);

void func_020b904c(W68TcpCfg *c) {
    void *a;
    void *b;
    func_02000b64((void *)0x02000c3c);
    if (c->seed != 0) {
        W68_InitRand64(&data_02121dd8.rng, c->seed);
    } else {
        W68_InitRand64(&data_02121dd8.rng, func_020d7dd8());
    }
    if ((a = c->f4) != 0 && (b = c->f8) != 0) {
        data_02121dd8.f14 = a;
        data_02121dd8.f44 = b;
    } else {
        data_02121dd8.f14 = func_020b9044;
        data_02121dd8.f44 = func_020b9044;
    }
    data_02121dd8.fc = c->f0;
    if (c->f24 != 0) {
        data_02121dd8.f4 = c->f24;
    } else {
        data_02121dd8.f4 = 0x5b4;
    }
    data_02121dd8.f38 = c->f28;
    data_02121dd8.f24 = c->f2c;
    if (c->fc != 0) {
        data_02121dd8.f28 = c->fc;
    } else {
        data_02121dd8.f28 = func_020b9044;
    }
    if (c->f10 != 0) {
        data_02121dd8.f18 = c->f10;
    } else {
        data_02121dd8.f18 = func_020b9048;
    }
    data_02121dd8.f20 = c->f1c;
    data_02121dd8.f5c = c->f20;
    data_02121dd8.f64 = 0;
    data_02121dd8.f60 = 0;
    data_02121dd8.f6 = W68_Rand64(&data_02121dd8.rng, 0xf88) + 0x400;
    func_020d8564(data_02121e40);
    data_02121dd8.f1 = 0;
    func_020d6b04(data_02122210, func_020bb318, 0, data_02123fa0, 0x800, data_0211372c);
    func_020d6b04(data_02122150, func_020bbbcc, 0, data_021237a0, 0x800, data_0211372c);
    func_020d6da8(data_02122210);
    func_020d6da8(data_02122150);
    func_020d7ef0(data_02121e68);
    func_020d6b04(data_02122090, func_020bbf18, 0, data_02122fa0, 0x800, data_0211372c - 1);
}

#pragma thumb reset
