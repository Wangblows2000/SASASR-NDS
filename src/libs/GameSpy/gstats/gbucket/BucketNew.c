#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

void *BucketNew(W36VarMgr *m, const char *name, s32 type, const void *val) {
    W36Var v;
    if (m == 0) {
        m = g_buckets;
    }
    v.name = goastrdup(name);
    v.type = type;
    v.v.i = 0;
    v.f8 = 1;
    DoSet(&v, val);
    TableEnter(m->tab, &v);
    return DoGet(DoFind(m, name));
}

#pragma thumb reset
