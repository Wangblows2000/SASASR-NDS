#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

void func_02074ef4(void *, u32);

void func_0208f96c(UnkCtx_0212043c *ctx, u32 a1, u32 a2, u8 *items, s32 count) {
    UnkCtx_0212043c *p;
    s32 i;
    data_0212043c.ctx = ctx;
    ctx->unk0 = 0;
    data_0212043c.ctx->unk4 = a1;
    data_0212043c.ctx->unk8 = 0;
    p = data_0212043c.ctx;
    p->unkC = 0;
    p->unk10 = 0;
    p->count = count;
    data_0212043c.ctx->items = items;
    data_0212043c.ctx->unk1C = 0;
    data_0212043c.ctx->unk1D = 0;
    data_0212043c.ctx->unk1E = 0;
    data_0212043c.ctx->unk1F = 0;
    data_0212043c.ctx->unk20 = 0;
    data_0212043c.ctx->unk24 = 0;
    data_0212043c.ctx->unk28 = a2;
    data_0212043c.ctx->unk2C = 0;
    data_0212043c.ctx->unk30 = 0;
    data_0212043c.ctx->unk34 = 0;
    data_0212043c.ctx->unk38 = 0;
    data_0212043c.ctx->unk3C = 0;
    data_0212043c.ctx->unk40 = 0;
    data_0212043c.ctx->unk44 = 0;
    data_0212043c.ctx->unk48 = 0;
    data_0212043c.ctx->unk4C = 0;
    data_0212043c.ctx->unk50 = 0;
    data_0212043c.ctx->unk54 = 0;
    data_0212043c.ctx->unk58 = 0;
    data_0212043c.ctx->unk5C = 0;
    for (i = 0; i < count; i++) {
        func_02074ef4(data_0212043c.ctx->items + i * 12, 0);
    }
}

#pragma thumb reset
