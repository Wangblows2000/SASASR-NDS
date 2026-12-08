#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

void *func_020ac05c(W36VarMgr *m, const char *name, const void *val) {
    W36Var *v = func_020ac240(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        return func_020ac1e0(v, func_020ac198(*(s32 *)func_020ac228(v) / *(const s32 *)val));
    }
    if (v->type == 1) {
        return func_020ac1e0(v, func_020ac1a8(func_020e904c(*(double *)func_020ac228(v), *(const double *)val)));
    }
    return func_020ac228(v);
}

#pragma thumb reset
