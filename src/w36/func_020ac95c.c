#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

typedef void *(*Get_020ac95c)(void *vars, const char *name, void *dflt);

void *func_020abee4(void *m, const char *name, s32 type, const void *val);

double func_020ac95c(W36GsCtx *m, const char *name, Get_020ac95c cb, double dflt, s32 idx) {
    void *r;
    if (m == 0) {
        m = data_02121050.ctx;
    }
    if (m == 0) {
        r = &dflt;
    } else {
        r = cb(m->vars, name, &dflt);
        if (r == 0) {
            r = func_020abee4(m->vars, name, 1, &dflt);
        }
    }
    return *(double *)r;
}

#pragma thumb reset
