#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

W36Var *func_020ac240(W36VarMgr *m, const char *name) {
    W36Var k;
    if (m == 0) {
        m = data_02121040;
    }
    k.name = name;
    return func_0209b238(m->tab, &k);
}

#pragma thumb reset
