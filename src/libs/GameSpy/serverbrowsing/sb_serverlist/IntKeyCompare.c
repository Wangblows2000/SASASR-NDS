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

extern UnkGlobal_020b33d4 SBOverrideMasterServer;
s32 SBServerGetIntValue(void *c, const char *key, s32 def);
s32 PrevSortKeyCompare(void *a, void *b);

s32 IntKeyCompare(void **pa, void **pb) {
    UnkCtx_020b33d4 *ctx;
    void *a;
    void *b;
    s32 va;
    s32 d;
    a = *pa;
    b = *pb;
    ctx = SBOverrideMasterServer.ctx;
    va = SBServerGetIntValue(a, ctx->key, 0);
    d = va - SBServerGetIntValue(b, ctx->key, 0);
    if (d == 0) {
        return PrevSortKeyCompare(a, b);
    }
    if (SBOverrideMasterServer.ctx->ascending == 0) {
        d = -d;
    }
    return d;
}

#pragma thumb reset
