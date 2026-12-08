#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u16 a;
    u16 b;
    u32 c;
    u32 d;
    u32 e;
} UnkArg_020b55f0;

void func_020b55f0(u16 a, u16 b, u32 c, u32 d, u32 e) {
    W39Ctx *ctx = data_02121b7c.ctx;
    if (ctx->cb != 0) {
        UnkArg_020b55f0 arg;
        arg.a = a;
        arg.b = b;
        arg.c = c;
        arg.e = e;
        arg.d = d;
        (*(void (*volatile *)(void *))&ctx->cb)(&arg);
    }
}

#pragma thumb reset
