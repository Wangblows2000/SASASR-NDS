#include <nitro/types.h>
#include "w36/ctx.h"

#pragma thumb on

void func_020a9dd8(W36Obj *o, s32 id) {
    u8 *ctx = o->ctx;
    void *r;
    if (func_020a9d04(o, id, &r)) {
        func_0209b1f4(((W36RecTab *)(ctx + 0x5c8))->tab, r);
    }
}

#pragma thumb reset
