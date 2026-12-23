#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

void *BucketAdd(W36VarMgr *m, const char *name, const void *val) {
    W36Var *v = DoFind(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        return DoSet(v, bint(*(const s32 *)val + *(s32 *)DoGet(v)));
    }
    if (v->type == 1) {
        return DoSet(v, bfloat(*(const double *)val + *(double *)DoGet(v)));
    }
    return BucketConcat(m, name, val);
}

#pragma thumb reset
