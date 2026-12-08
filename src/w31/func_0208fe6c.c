#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

u64 func_020d7dd8(void);
u64 func_020e7ef4(u64, u64);
s32 func_020a3014(u32);

s32 func_0208fe6c(void) {
    s32 r = 0;
    u64 now = func_020d7dd8();
    UnkCtx_0212043c *ctx = data_0212043c.ctx;
    if (func_020e7ef4((now - *(u64 *)&ctx->unkC) << 6, 0x82ea) >= 300) {
        ctx->unk8++;
        r = func_020a3014(data_0212043c.ctx->unk4);
        *(u64 *)&data_0212043c.ctx->unkC = func_020d7dd8();
    }
    return r;
}

#pragma thumb reset
