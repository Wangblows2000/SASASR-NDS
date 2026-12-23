// cc: 2.0/sp2p3
#include <w26/md5.h>

#pragma thumb on

extern u8 PADDING_rakuraku[];

void MD5Final_rakuraku(u8 *digest, Md5Ctx *ctx) {
    u8 bits[8];
    u32 idx;
    u32 padLen;
    Encode_rakuraku(bits, ctx->bits, 8);
    idx = (ctx->bits[0] >> 3) & 0x3f;
    padLen = (idx < 56) ? (56 - idx) : (120 - idx);
    MD5Update_rakuraku(ctx, PADDING_rakuraku, padLen);
    MD5Update_rakuraku(ctx, bits, 8);
    Encode_rakuraku(digest, ctx->state, 16);
    MD5_memset_rakuraku(ctx, 0, sizeof(*ctx));
}

#pragma thumb reset
