#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

double _dadd(double a, double b);
double _dmul(double a, double b);
double _ddiv(double a, double b);

void *BucketAvg(W36VarMgr *m, const char *name, void *val) {
    W36Var *v = DoFind(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        s32 *cur = DoGet(v);
        s32 n = ++v->f8;
        return DoSet(v, bint((*(s32 *)val + n * *cur) / n));
    }
    if (v->type == 1) {
        double *cur = DoGet(v);
        s32 n = ++v->f8;
        double sum = _dadd(*(const double *)val, _dmul(_dflt(n), *cur));
        return DoSet(v, bfloat(_ddiv(sum, _dflt(n))));
    }
    return DoGet(v);
}

#pragma thumb reset
