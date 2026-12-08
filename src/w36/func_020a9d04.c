#include <nitro/types.h>
#include "w36/ctx.h"

#pragma thumb on

BOOL func_020a9d04(W36Obj *o, s32 id, void **out) {
    W36Rec k;
    void *r;
    u8 *ctx = o->ctx;
    k.id = id;
    r = func_0209b238(((W36RecTab *)(ctx + 0x5c8))->tab, &k);
    if (out != 0) {
        *out = r;
    }
    if (r != 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
