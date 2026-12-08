#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 key[1];
} UnkSub_020b58f8;

W39Ctx *func_020b5490(void);
BOOL func_020b5d54(void *a, void *key);

W39PoolEnt *func_020b58f8(void *key) {
    W39Ctx *ctx = func_020b5490();
    W39PoolEnt *e = 0;
    W39Pool *p = (W39Pool *)ctx->f12c4;
    if (key == 0) {
        return e;
    }
    if (p != 0 && ctx->f12c8 > 12) {
        for (e = p->f4; e != 0; e = e->fc) {
            if (func_020b5d54(((UnkSub_020b58f8 *)e->data)->key, key)) {
                break;
            }
        }
    }
    return e;
}

#pragma thumb reset
