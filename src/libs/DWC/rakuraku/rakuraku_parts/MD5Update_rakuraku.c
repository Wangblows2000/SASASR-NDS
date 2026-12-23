// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

/* MD5 context used by MD5Init_rakuraku/MD5Update_rakuraku/MD5Final_rakuraku (size 0x58) */

#pragma thumb on

void MD5Update_rakuraku(MD5_CTX *ctx, const u8 *in, u32 len) {
    u32 pos;
    u32 room;
    u32 done;
    pos = (ctx->count[0] >> 3) & 0x3f;
    if ((ctx->count[0] += len << 3) < (len << 3)) {
        ctx->count[1]++;
    }
    ctx->count[1] += len >> 29;
    room = 64 - pos;
    if (len >= room) {
        MD5_memcpy_rakuraku(&ctx->buffer[pos], in, room);
        MD5Transform_rakuraku(ctx, ctx->buffer);
        for (done = room; done + 63 < len; done += 64) {
            MD5Transform_rakuraku(ctx, &in[done]);
        }
        pos = 0;
    } else {
        done = 0;
    }
    MD5_memcpy_rakuraku(&ctx->buffer[pos], &in[done], len - done);
}

#pragma thumb reset
