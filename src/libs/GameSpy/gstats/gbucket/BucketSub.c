#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

void *BucketSub(W36VarMgr *m, const char *name, const void *val) {
    W36Var *v = DoFind(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        return DoSet(v, bint(*(s32 *)DoGet(v) - *(const s32 *)val));
    }
    if (v->type == 1) {
        return DoSet(v, bfloat(*(double *)DoGet(v) - *(const double *)val));
    }
    return DoGet(v);
}

#pragma thumb reset
