#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

void DWCi_UpdateServersAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    sWork_dwc_friend.ctx->unk2C = a2;
    sWork_dwc_friend.ctx->unk30 = a3;
    sWork_dwc_friend.ctx->unk34 = s0;
    sWork_dwc_friend.ctx->unk38 = s1;
    sWork_dwc_friend.ctx->unk3C = s2;
    sWork_dwc_friend.ctx->unk40 = s3;
    sWork_dwc_friend.ctx->unk1D = 0;
    sWork_dwc_friend.ctx->unk1E = 0;
    sWork_dwc_friend.ctx->unk1F = 0;
    sWork_dwc_friend.ctx->unk1C = 0;
    sWork_dwc_friend.ctx->unk0 = 1;
    if (sWork_dwc_friend.ctx->items == 0) {
        sWork_dwc_friend.ctx->unk1F++;
    }
    sWork_dwc_friend.ctx->unk1F++;
}

#pragma thumb reset
