#include <nitro/types.h>
#include "w37/xo.h"

#pragma thumb on

typedef struct { void *f[4]; } UnkStruct_020ad260_cbs;

void func_020ae79c(W37Ctx *);

BOOL func_020ad260(W37Ctx *c, UnkStruct_020ad260_cbs *cbs) {
    if (c->unk14 != 0) {
        c->unk14 = 0;
        return FALSE;
    }
    c->unk14 = 0;
    if (c->unkc != 4) return FALSE;
    func_020ae79c(c);
    c->unkc = 5;
    if (cbs != NULL) {
        *(UnkStruct_020ad260_cbs *)&c->cb28 = *cbs;
    }
    return TRUE;
}

#pragma thumb reset
