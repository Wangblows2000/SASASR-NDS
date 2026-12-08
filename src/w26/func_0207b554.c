// cc: 2.0/sp2p3
#include <w26/md5.h>

#pragma thumb on

void func_0207b554(Md5Ctx *ctx, const u8 *in, u32 len) {
    u32 pos;
    u32 room;
    u32 done;
    pos = (ctx->bits[0] >> 3) & 0x3f;
    if ((ctx->bits[0] += len << 3) < (len << 3)) {
        ctx->bits[1]++;
    }
    ctx->bits[1] += len >> 29;
    room = 64 - pos;
    if (len >= room) {
        func_0207bec0(&ctx->block[pos], in, room);
        func_0207b620(ctx, ctx->block);
        for (done = room; done + 63 < len; done += 64) {
            func_0207b620(ctx, &in[done]);
        }
        pos = 0;
    } else {
        done = 0;
    }
    func_0207bec0(&ctx->block[pos], &in[done], len - done);
}

#pragma thumb reset
