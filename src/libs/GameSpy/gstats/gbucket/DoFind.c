#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

W36Var *DoFind(W36VarMgr *m, const char *name) {
    W36Var k;
    if (m == 0) {
        m = g_buckets;
    }
    k.name = name;
    return TableLookup(m->tab, &k);
}

#pragma thumb reset
