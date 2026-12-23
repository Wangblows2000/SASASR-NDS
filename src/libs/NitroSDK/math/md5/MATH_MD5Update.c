#include <nitro/types.h>
#include <w47/hash.h>

#pragma thumb on

void MATH_MD5Update(W47_Md5Ctx *ctx, const void *data, u32 len) {
    u32 idx;
    u32 space;
    s32 n;
    const u8 *p;
    idx = (u32)ctx->length & 0x3f;
    ctx->length += len;
    space = 64 - idx;
    if (space > len) {
        if (len != 0) {
            MI_CpuCopy8(data, ctx->block + idx, len);
        }
        return;
    }
    MI_CpuCopy8(data, ctx->block + idx, space);
    MATHi_MD5ProcessBlock(ctx);
    p = (const u8 *)data + space;
    len -= space;
    for (n = (s32)(len >> 6); n > 0; n--) {
        MI_CpuCopy8(p, ctx->block, 64);
        p += 64;
        MATHi_MD5ProcessBlock(ctx);
    }
    if (len & 0x3f) {
        MI_CpuCopy8(p, ctx->block, len & 0x3f);
    }
}

#pragma thumb reset
