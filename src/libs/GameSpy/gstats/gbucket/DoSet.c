#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

void *DoSet(W36Var *v, const void *val) {
    if (v->type == 0) {
        v->v.i = *(const s32 *)val;
    } else if (v->type == 1) {
        v->v.d = *(const double *)val;
    } else if (v->type == 2) {
        if (v->v.s != 0) {
            gsifree(v->v.s);
        }
        if (val == 0) {
            v->v.s = 0;
        } else {
            v->v.s = BucketReplaceBackslashes(goastrdup(val));
        }
    }
    return DoGet(v);
}

#pragma thumb reset
