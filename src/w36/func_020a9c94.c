#include <nitro/types.h>
#include "w36/ctx.h"

#pragma thumb on

void *func_020a9c94(W36Obj *o, s32 id) {
    W36RecTab *t = W36_RECTAB(o);
    void *r;
    if (id <= 0) {
        return 0;
    }
    if (func_020a9d04(o, id, &r)) {
        return r;
    }
    {
        W36Rec k = {0};
        k.id = id;
        k.f4 = 0;
        k.f10 = 0;
        k.f14 = 0;
        k.f1c = 0;
        k.f18 = 0;
        func_0209b1b0(t->tab, &k);
    }
    t->count++;
    if (func_020a9d04(o, id, &r)) {
        return r;
    }
    return 0;
}

#pragma thumb reset
