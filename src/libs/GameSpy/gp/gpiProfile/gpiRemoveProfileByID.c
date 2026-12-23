#include <nitro/types.h>
#include "w36/ctx.h"

#pragma thumb on

void gpiRemoveProfileByID(W36Obj *o, s32 id) {
    u8 *ctx = o->ctx;
    void *r;
    if (gpiGetProfile(o, id, &r)) {
        TableRemove(((W36RecTab *)(ctx + 0x5c8))->tab, r);
    }
}

#pragma thumb reset
