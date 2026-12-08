#include <nitro/types.h>
#include "w37/xo.h"

#pragma thumb on

void func_020af2dc(void *, s32 *);
void func_020ae7dc(W37Ctx *, void *, s32);

void func_020ad29c(W37Ctx *c, void *src, s32 len) {
    c->unk14 = 0;
    if (c->unkc == 4) {
        func_020af2dc(&src, &len);
        func_020ae7dc(c, src, len);
        c->unkc = 6;
    }
}

#pragma thumb reset
