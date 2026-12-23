#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

typedef void *(*Get_020ac95c)(void *vars, const char *name, void *dflt);

void *BucketNew(void *m, const char *name, s32 type, const void *val);

double ServerOpFloat(W36GsCtx *m, const char *name, Get_020ac95c cb, double dflt, s32 idx) {
    void *r;
    if (m == 0) {
        m = sState_gstats.ctx;
    }
    if (m == 0) {
        r = &dflt;
    } else {
        r = cb(m->vars, name, &dflt);
        if (r == 0) {
            r = BucketNew(m->vars, name, 1, &dflt);
        }
    }
    return *(double *)r;
}

#pragma thumb reset
