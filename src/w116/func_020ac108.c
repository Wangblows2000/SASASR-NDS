#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

double _dadd(double a, double b);
double _dmul(double a, double b);
double _ddiv(double a, double b);

void *func_020ac108(W36VarMgr *m, const char *name, void *val) {
    W36Var *v = func_020ac240(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        s32 *cur = func_020ac228(v);
        s32 n = ++v->f8;
        return func_020ac1e0(v, func_020ac198((*(s32 *)val + n * *cur) / n));
    }
    if (v->type == 1) {
        double *cur = func_020ac228(v);
        s32 n = ++v->f8;
        double sum = _dadd(*(const double *)val, _dmul(func_020e7668(n), *cur));
        return func_020ac1e0(v, func_020ac1a8(_ddiv(sum, func_020e7668(n))));
    }
    return func_020ac228(v);
}

#pragma thumb reset
