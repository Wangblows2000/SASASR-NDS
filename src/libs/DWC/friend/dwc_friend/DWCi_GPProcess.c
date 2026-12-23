#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

u64 OS_GetTick(void);
u64 _ll_udiv(u64, u64);
s32 gpProcess(u32);

s32 DWCi_GPProcess(void) {
    s32 r = 0;
    u64 now = OS_GetTick();
    UnkCtx_0212043c *ctx = sWork_dwc_friend.ctx;
    if (_ll_udiv((now - *(u64 *)&ctx->unkC) << 6, 0x82ea) >= 300) {
        ctx->unk8++;
        r = gpProcess(sWork_dwc_friend.ctx->unk4);
        *(u64 *)&sWork_dwc_friend.ctx->unkC = OS_GetTick();
    }
    return r;
}

#pragma thumb reset
