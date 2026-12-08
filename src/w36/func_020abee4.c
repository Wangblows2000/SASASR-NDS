#include <nitro/types.h>
#include "w36/var.h"

#pragma thumb on

void *func_020abee4(W36VarMgr *m, const char *name, s32 type, const void *val) {
    W36Var v;
    if (m == 0) {
        m = data_02121040;
    }
    v.name = func_0209c140(name);
    v.type = type;
    v.v.i = 0;
    v.f8 = 1;
    func_020ac1e0(&v, val);
    func_0209b1b0(m->tab, &v);
    return func_020ac228(func_020ac240(m, name));
}

#pragma thumb reset
