// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

/* MD5 context used by MD5Init_rakuraku/MD5Update_rakuraku/MD5Final_rakuraku (size 0x58) */

#pragma thumb on

void MD5Final_rakuraku(u8 *digest, MD5_CTX *ctx) {
    u8 bits[8];
    u32 idx;
    u32 padLen;
    Encode_rakuraku(bits, ctx->count, 8);
    idx = (ctx->count[0] >> 3) & 0x3f;
    padLen = (idx < 56) ? (56 - idx) : (120 - idx);
    MD5Update_rakuraku(ctx, PADDING_rakuraku, padLen);
    MD5Update_rakuraku(ctx, bits, 8);
    Encode_rakuraku(digest, ctx->state, 16);
    MD5_memset_rakuraku((s8 *)ctx, 0, sizeof(*ctx));
}

#pragma thumb reset
