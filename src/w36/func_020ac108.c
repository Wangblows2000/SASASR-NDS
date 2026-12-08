#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

void *func_020ac108(W36VarMgr *m, const char *name, const void *val) {
    W36Var *v = func_020ac240(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        s32 *cur = func_020ac228(v);
        s32 n = ++v->f8;
        return func_020ac1e0(v, func_020ac198((n * *cur + *(const s32 *)val) / n));
    }
    if (v->type == 1) {
        double *cur = func_020ac228(v);
        s32 n = ++v->f8;
        double sum = func_020e6b1c(*(const double *)val, func_020e7200(func_020e7668(n), *cur));
        return func_020ac1e0(v, func_020ac1a8(func_020e904c(sum, func_020e7668(n))));
    }
    return func_020ac228(v);
}

#pragma thumb reset
