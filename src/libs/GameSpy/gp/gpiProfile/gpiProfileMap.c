#include <nitro/types.h>
#include "w36/ctx.h"

#pragma thumb on

typedef struct {
    W36Obj *o;
    void *cb;
    void *arg;
} Iter_020a9e84;

s32 gpiProfileMapCallback(void *a, void *b);
void *TableMapSafe2(void *t, s32 (*fn)(void *, void *), void *arg);

BOOL gpiProfileMap(W36Obj *o, void *cb, void *arg) {
    Iter_020a9e84 it;
    u8 *ctx = o->ctx;
    it.o = o;
    it.cb = cb;
    it.arg = arg;
    if (TableMapSafe2(((W36RecTab *)(ctx + 0x5c8))->tab, gpiProfileMapCallback, &it) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
