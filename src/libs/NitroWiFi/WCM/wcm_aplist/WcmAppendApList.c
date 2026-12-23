#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *WCMi_GetSystemWork(void);

void WcmAppendApList(W39PoolEnt *e) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    W39Pool *p = (W39Pool *)ctx->f12c4;
    W39PoolEnt *it;
    if (e != 0 && p != 0 && ctx->f12c8 > 12) {
        for (it = p->f4; it != 0; it = it->fc) {
            if (it == e) {
                if (it->f8 != 0) {
                    it->f8->fc = it->fc;
                } else {
                    p->f4 = it->fc;
                }
                if (it->fc != 0) {
                    it->fc->f8 = it->f8;
                } else {
                    p->f8 = it->f8;
                }
                break;
            }
        }
        e->fc = 0;
        e->f8 = p->f8;
        p->f8 = e;
        if (e->f8 != 0) {
            e->f8->fc = e;
        } else {
            p->f4 = e;
        }
        if (it == 0) {
            e->key = p->count;
            p->count++;
        }
    }
}

#pragma thumb reset
