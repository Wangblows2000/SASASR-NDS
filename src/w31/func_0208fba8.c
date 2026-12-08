#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

void func_0208fba8(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    data_0212043c.ctx->unk2C = a2;
    data_0212043c.ctx->unk30 = a3;
    data_0212043c.ctx->unk34 = s0;
    data_0212043c.ctx->unk38 = s1;
    data_0212043c.ctx->unk3C = s2;
    data_0212043c.ctx->unk40 = s3;
    data_0212043c.ctx->unk1D = 0;
    data_0212043c.ctx->unk1E = 0;
    data_0212043c.ctx->unk1F = 0;
    data_0212043c.ctx->unk1C = 0;
    data_0212043c.ctx->unk0 = 1;
    if (data_0212043c.ctx->items == 0) {
        data_0212043c.ctx->unk1F++;
    }
    data_0212043c.ctx->unk1F++;
}

#pragma thumb reset
