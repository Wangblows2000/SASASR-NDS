#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *WCMi_GetSystemWork(void);

W39PoolEnt *WcmSearchIndexedApList(u32 key) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    W39PoolEnt *e = 0;
    W39Pool *p = (W39Pool *)ctx->f12c4;
    if (p != 0 && ctx->f12c8 > 12) {
        for (e = p->f4; e != 0; e = e->fc) {
            if (e->key == key) {
                break;
            }
        }
    }
    return e;
}

#pragma thumb reset
