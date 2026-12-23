#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} UnkCfg_020b549c;

void MI_CpuFill8(void *dst, u8 val, u32 n);

void WcmConfigure(UnkCfg_020b549c *c, void (*cb)(void *arg)) {
    if (c == 0) {
        wcmw.ctx->f12c0 = 3;
        wcmw.ctx->f12c4 = 0;
        wcmw.ctx->f12c8 = 0;
        wcmw.ctx->f12cc = 0;
    } else {
        wcmw.ctx->f12c0 = c->f0 & 3;
        if (((4 - (c->f4 & 3)) & 3) + 12 > c->f8) {
            wcmw.ctx->f12c4 = 0;
            wcmw.ctx->f12c8 = 0;
        } else {
            wcmw.ctx->f12c4 = (c->f4 + 3) & ~3;
            wcmw.ctx->f12c8 = c->f8 - ((4 - (c->f4 & 3)) & 3);
            MI_CpuFill8((void *)wcmw.ctx->f12c4, 0, wcmw.ctx->f12c8);
        }
        wcmw.ctx->f12cc = c->fc;
    }
    wcmw.ctx->cb = cb;
}

#pragma thumb reset
