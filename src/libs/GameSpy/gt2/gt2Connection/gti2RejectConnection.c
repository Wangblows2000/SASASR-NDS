#include <nitro/types.h>
#include "w37/xo.h"

#pragma thumb on

void gti2MessageCheck(void *, s32 *);
void gti2SendReject(W37Ctx *, void *, s32);

void gti2RejectConnection(W37Ctx *c, void *src, s32 len) {
    c->unk14 = 0;
    if (c->unkc == 4) {
        gti2MessageCheck(&src, &len);
        gti2SendReject(c, src, len);
        c->unkc = 6;
    }
}

#pragma thumb reset
