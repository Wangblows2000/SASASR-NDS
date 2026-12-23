#include <nitro/types.h>
#include <w33/md5.h>

#pragma thumb on

extern u8 PADDING_md5c[];

void MD5Final(u8 *digest, W33Md5 *ctx) {
    u8 bits[8];
    u32 idx;
    u32 pad;
    Encode_md5c(bits, ctx->count, 8);
    idx = (ctx->count[0] >> 3) & 0x3f;
    pad = (idx < 56) ? (56 - idx) : (120 - idx);
    MD5Update(ctx, PADDING_md5c, pad);
    MD5Update(ctx, bits, 8);
    Encode_md5c(digest, ctx->state, 16);
    MD5_memset(ctx, 0, sizeof(*ctx));
}

#pragma thumb reset
