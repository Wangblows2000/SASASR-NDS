#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 type;
    char str[0x100];
    char str2[0x10c];
} UnkInfo_0208f754;
u8 func_0208f744(u8 *, char *);

void func_0208fe10(s32 i) {
    UnkInfo_0208f754 info;
    UnkCtx_0212043c *ctx = data_0212043c.ctx;
    if (ctx->unk44 && ctx->unk0 != 1) {
        ((void (*)(s32, u32))ctx->unk44)(i, ctx->unk48);
    }
    if (data_0212043c.ctx->unk34) {
        u8 r = func_0208f744(data_0212043c.ctx->items + i * 12, info.str2);
        ((void (*)(s32, u8, char *, u32))data_0212043c.ctx->unk34)(i, r, info.str2, data_0212043c.ctx->unk38);
    }
}

#pragma thumb reset
