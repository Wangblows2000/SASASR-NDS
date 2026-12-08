#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

typedef void *(*Get_020ac918)(void *vars, const char *name, void *dflt);

void *func_020abee4(void *m, const char *name, s32 type, const void *val);

s32 func_020ac918(W36GsCtx *m, const char *name, Get_020ac918 cb, s32 dflt, s32 idx) {
    void *r;
    if (m == 0) {
        m = data_02121050.ctx;
    }
    if (m == 0) {
        r = &dflt;
    } else {
        r = cb(m->vars, name, &dflt);
        if (r == 0) {
            r = func_020abee4(m->vars, name, 0, &dflt);
        }
    }
    return *(s32 *)r;
}

#pragma thumb reset
