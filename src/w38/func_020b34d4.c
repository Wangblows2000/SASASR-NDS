#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x498];
    char key[0x208];
    s32 ascending;
} UnkCtx_020b34d4;

typedef struct {
    u32 f0;
    UnkCtx_020b34d4 *ctx;
} UnkGlobal_020b34d4;

extern UnkGlobal_020b34d4 data_02121b74;
extern char data_021136a4[];
char *func_020b28c4(void *c, const char *key, char *def);
s32 func_020e3870(const char *a, const char *b);
s32 func_020b32c0(void *a, void *b);

s32 func_020b34d4(void **pa, void **pb) {
    UnkCtx_020b34d4 *ctx;
    void *a;
    void *b;
    char *sa;
    s32 d;
    a = *pa;
    b = *pb;
    ctx = data_02121b74.ctx;
    sa = func_020b28c4(a, ctx->key, data_021136a4);
    d = func_020e3870(sa, func_020b28c4(b, ctx->key, data_021136a4));
    if (d == 0) {
        return func_020b32c0(a, b);
    }
    if (data_02121b74.ctx->ascending == 0) {
        d = -d;
    }
    return d;
}

#pragma thumb reset
