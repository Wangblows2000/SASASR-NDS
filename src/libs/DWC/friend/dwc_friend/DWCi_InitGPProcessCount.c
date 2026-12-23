#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

u64 OS_GetTick(void);

void DWCi_InitGPProcessCount(void) {
    if (sWork_dwc_friend.ctx) {
        sWork_dwc_friend.ctx->unk8 = 0;
        *(u64 *)&sWork_dwc_friend.ctx->unkC = OS_GetTick();
    }
}

#pragma thumb reset
