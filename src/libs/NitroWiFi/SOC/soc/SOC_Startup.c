#include <nitro/types.h>

#pragma thumb on

#define W68_SWAP32(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u8 pad24[8];
    u32 f2c;
    u32 f30;
} W68NetCfg;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 pad10[0x40];
    u32 f50;
    u32 f54;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    void *f68;
    void *f6c;
    u32 f70;
} W68NetState;

typedef struct {
    u32 f0;
    u32 f4;
} W68Pair;

extern W68NetState data_02121c4c;
extern W68Pair data_02121ccc;
extern u8 sSOCLConfig_soc[];

void AllocFunc_SOCL(void);
void FreeFunc_SOCL(void);
void SOCL_Startup(void *p);

void SOC_Startup(const W68NetCfg *c) {
    data_02121c4c.f50 = (c->fc == 1) ? 1 : 0;
    data_02121c4c.f54 = W68_SWAP32(c->f10);
    data_02121c4c.f58 = W68_SWAP32(c->f14);
    data_02121c4c.f5c = W68_SWAP32(c->f18);
    data_02121c4c.f60 = W68_SWAP32(c->f1c);
    data_02121c4c.f64 = W68_SWAP32(c->f20);
    data_02121c4c.f68 = AllocFunc_SOCL;
    data_02121c4c.f6c = FreeFunc_SOCL;
    data_02121c4c.fc = c->f4;
    data_02121c4c.f4 = c->f8;
    data_02121c4c.f70 = 0x40;
    data_02121ccc.f0 = c->f2c;
    data_02121ccc.f4 = c->f30;
    SOCL_Startup(sSOCLConfig_soc);
}

#pragma thumb reset
