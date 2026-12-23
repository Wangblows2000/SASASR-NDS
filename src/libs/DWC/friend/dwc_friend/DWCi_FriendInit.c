#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

void DWCi_Acc_SetBuddyRequestSent(void *, u32);

void DWCi_FriendInit(UnkCtx_0212043c *ctx, u32 a1, u32 a2, u8 *items, s32 count) {
    UnkCtx_0212043c *p;
    s32 i;
    sWork_dwc_friend.ctx = ctx;
    ctx->unk0 = 0;
    sWork_dwc_friend.ctx->unk4 = a1;
    sWork_dwc_friend.ctx->unk8 = 0;
    p = sWork_dwc_friend.ctx;
    p->unkC = 0;
    p->unk10 = 0;
    p->count = count;
    sWork_dwc_friend.ctx->items = items;
    sWork_dwc_friend.ctx->unk1C = 0;
    sWork_dwc_friend.ctx->unk1D = 0;
    sWork_dwc_friend.ctx->unk1E = 0;
    sWork_dwc_friend.ctx->unk1F = 0;
    sWork_dwc_friend.ctx->unk20 = 0;
    sWork_dwc_friend.ctx->unk24 = 0;
    sWork_dwc_friend.ctx->unk28 = a2;
    sWork_dwc_friend.ctx->unk2C = 0;
    sWork_dwc_friend.ctx->unk30 = 0;
    sWork_dwc_friend.ctx->unk34 = 0;
    sWork_dwc_friend.ctx->unk38 = 0;
    sWork_dwc_friend.ctx->unk3C = 0;
    sWork_dwc_friend.ctx->unk40 = 0;
    sWork_dwc_friend.ctx->unk44 = 0;
    sWork_dwc_friend.ctx->unk48 = 0;
    sWork_dwc_friend.ctx->unk4C = 0;
    sWork_dwc_friend.ctx->unk50 = 0;
    sWork_dwc_friend.ctx->unk54 = 0;
    sWork_dwc_friend.ctx->unk58 = 0;
    sWork_dwc_friend.ctx->unk5C = 0;
    for (i = 0; i < count; i++) {
        DWCi_Acc_SetBuddyRequestSent(sWork_dwc_friend.ctx->items + i * 12, 0);
    }
}

#pragma thumb reset
