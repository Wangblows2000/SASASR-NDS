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

extern UnkGlobal_020b3420 SBOverrideMasterServer;
double SBServerGetFloatValue(void *c, const char *key, double def);
s32 PrevSortKeyCompare(void *a, void *b);

s32 FloatKeyCompare(void **pa, void **pb) {
    void *a;
    void *b;
    UnkCtx_020b3420 *ctx;
    double va;
    double d;
    a = *pa;
    b = *pb;
    ctx = SBOverrideMasterServer.ctx;
    va = SBServerGetFloatValue(a, ctx->key, 0.0);
    d = va - SBServerGetFloatValue(b, ctx->key, 0.0);
    if (!((float)d > 0.0f) && !((float)d < 0.0f)) {
        return PrevSortKeyCompare(a, b);
    }
    if (SBOverrideMasterServer.ctx->ascending == 0) {
        d = 0.0 - d;
    }
    if ((float)d > 0.0f) {
        return 1;
    }
    return -((float)d < 0.0f);
}

#pragma thumb reset
