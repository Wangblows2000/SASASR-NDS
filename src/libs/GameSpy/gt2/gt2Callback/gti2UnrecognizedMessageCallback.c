#include <nitro/types.h>
#include "w37/xo.h"

#pragma thumb on

typedef float (*CbFn_020ad14c)(W37Ctx *, s32, s32, s32, s32);

BOOL gti2UnrecognizedMessageCallback(W37Ctx *c, s32 a1, s32 a2, s32 a3, s32 a4, float *out) {
    s32 d;
    *out = 0.0f;
    if (c == NULL) return TRUE;
    if (c->cb30 == NULL) return TRUE;
    if (a4 == 0 || a3 == 0) {
        a3 = 0;
        a4 = 0;
    }
    c->depth++;
    *out = ((CbFn_020ad14c)c->cb30)(c, a1, a2, a3, a4);
    d = c->depth - 1;
    c->depth = d;
    if (c->unk14 != 0 && d == 0) {
        gti2CloseSocket(c);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
