#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

void *func_020ac1e0(W36Var *v, const void *val) {
    if (v->type == 0) {
        v->v.i = *(const s32 *)val;
    } else if (v->type == 1) {
        v->v.d = *(const double *)val;
    } else if (v->type == 2) {
        if (v->v.s != 0) {
            func_0209c69c(v->v.s);
        }
        if (val == 0) {
            v->v.s = 0;
        } else {
            v->v.s = func_020ac1bc(func_0209c140(val));
        }
    }
    return func_020ac228(v);
}

#pragma thumb reset
