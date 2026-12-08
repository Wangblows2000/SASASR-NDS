#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x498];
    char key[0x208];
    s32 ascending;
} UnkCtx_020b3420;

typedef struct {
    u32 f0;
    UnkCtx_020b3420 *ctx;
} UnkGlobal_020b3420;

extern UnkGlobal_020b3420 data_02121b74;
double func_020b296c(void *c, const char *key, double def);
s32 func_020b32c0(void *a, void *b);

s32 func_020b3420(void **pa, void **pb) {
    void *a;
    void *b;
    UnkCtx_020b3420 *ctx;
    double va;
    double d;
    a = *pa;
    b = *pb;
    ctx = data_02121b74.ctx;
    va = func_020b296c(a, ctx->key, 0.0);
    d = va - func_020b296c(b, ctx->key, 0.0);
    if (!((float)d > 0.0f) && !((float)d < 0.0f)) {
        return func_020b32c0(a, b);
    }
    if (data_02121b74.ctx->ascending == 0) {
        d = 0.0 - d;
    }
    if ((float)d > 0.0f) {
        return 1;
    }
    return -((float)d < 0.0f);
}

#pragma thumb reset
