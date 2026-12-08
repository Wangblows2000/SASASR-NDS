#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} UnkCfg_020b549c;

void func_020d5174(void *dst, u8 val, u32 n);

void func_020b549c(UnkCfg_020b549c *c, void (*cb)(void *arg)) {
    if (c == 0) {
        data_02121b7c.ctx->f12c0 = 3;
        data_02121b7c.ctx->f12c4 = 0;
        data_02121b7c.ctx->f12c8 = 0;
        data_02121b7c.ctx->f12cc = 0;
    } else {
        data_02121b7c.ctx->f12c0 = c->f0 & 3;
        if (((4 - (c->f4 & 3)) & 3) + 12 > c->f8) {
            data_02121b7c.ctx->f12c4 = 0;
            data_02121b7c.ctx->f12c8 = 0;
        } else {
            data_02121b7c.ctx->f12c4 = (c->f4 + 3) & ~3;
            data_02121b7c.ctx->f12c8 = c->f8 - ((4 - (c->f4 & 3)) & 3);
            func_020d5174((void *)data_02121b7c.ctx->f12c4, 0, data_02121b7c.ctx->f12c8);
        }
        data_02121b7c.ctx->f12cc = c->fc;
    }
    data_02121b7c.ctx->cb = cb;
}

#pragma thumb reset
