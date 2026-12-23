#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 key[1];
} UnkSub_020b58f8;

W39Ctx *WCMi_GetSystemWork(void);
BOOL WCM_CompareBssID(void *a, void *key);

W39PoolEnt *WcmSearchApList(void *key) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    W39PoolEnt *e = 0;
    W39Pool *p = (W39Pool *)ctx->f12c4;
    if (key == 0) {
        return e;
    }
    if (p != 0 && ctx->f12c8 > 12) {
        for (e = p->f4; e != 0; e = e->fc) {
            if (WCM_CompareBssID(((UnkSub_020b58f8 *)e->data)->key, key)) {
                break;
            }
        }
    }
    return e;
}

#pragma thumb reset
