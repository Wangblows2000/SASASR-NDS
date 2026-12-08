#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x498];
    char key[0x208];
    s32 ascending;
} UnkCtx_020b33d4;

typedef struct {
    u32 f0;
    UnkCtx_020b33d4 *ctx;
} UnkGlobal_020b33d4;

extern UnkGlobal_020b33d4 data_02121b74;
s32 func_020b28fc(void *c, const char *key, s32 def);
s32 func_020b32c0(void *a, void *b);

s32 func_020b33d4(void **pa, void **pb) {
    UnkCtx_020b33d4 *ctx;
    void *a;
    void *b;
    s32 va;
    s32 d;
    a = *pa;
    b = *pb;
    ctx = data_02121b74.ctx;
    va = func_020b28fc(a, ctx->key, 0);
    d = va - func_020b28fc(b, ctx->key, 0);
    if (d == 0) {
        return func_020b32c0(a, b);
    }
    if (data_02121b74.ctx->ascending == 0) {
        d = -d;
    }
    return d;
}

#pragma thumb reset
