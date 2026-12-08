#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

void *func_020ac004(W36VarMgr *m, const char *name, const void *val) {
    W36Var *v = func_020ac240(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        return func_020ac1e0(v, func_020ac198(*(s32 *)func_020ac228(v) * *(const s32 *)val));
    }
    if (v->type == 1) {
        return func_020ac1e0(v, func_020ac1a8(func_020e7200(*(const double *)val, *(double *)func_020ac228(v))));
    }
    return func_020ac228(v);
}

#pragma thumb reset
