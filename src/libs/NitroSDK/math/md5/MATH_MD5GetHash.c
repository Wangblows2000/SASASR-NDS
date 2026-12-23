#include <nitro/types.h>
#include <w47/hash.h>

#pragma thumb on

extern u8 sPadding_md5[];

void MATH_MD5GetHash(W47_Md5Ctx *ctx, void *digest) {
    u64 bits = ctx->length << 3;
    u32 idx;
    u32 space;
    MATH_MD5Update(ctx, sPadding_md5, 1);
    idx = (u32)(ctx->length & 0x3f);
    space = 64 - idx;
    if (space < 8) {
        MI_CpuFill8(ctx->block + idx, 0, space);
        MATHi_MD5ProcessBlock(ctx);
        idx = 0;
        space = 64;
    }
    if (space > 8) {
        MI_CpuFill8(ctx->block + idx, 0, space - 8);
    }
    *(u64 *)(ctx->block + 56) = bits;
    MATHi_MD5ProcessBlock(ctx);
    MI_CpuCopy8(ctx, digest, 16);
    MI_CpuFill8(ctx, 0, sizeof(W47_Md5Ctx));
}

#pragma thumb reset
