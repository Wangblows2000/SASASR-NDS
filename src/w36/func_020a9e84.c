#include <nitro/types.h>
#include "w36/ctx.h"

#pragma thumb on

typedef struct {
    W36Obj *o;
    void *cb;
    void *arg;
} Iter_020a9e84;

s32 func_020a9e70(void *a, void *b);
void *func_0209b2a0(void *t, s32 (*fn)(void *, void *), void *arg);

BOOL func_020a9e84(W36Obj *o, void *cb, void *arg) {
    Iter_020a9e84 it;
    u8 *ctx = o->ctx;
    it.o = o;
    it.cb = cb;
    it.arg = arg;
    if (func_0209b2a0(((W36RecTab *)(ctx + 0x5c8))->tab, func_020a9e70, &it) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
