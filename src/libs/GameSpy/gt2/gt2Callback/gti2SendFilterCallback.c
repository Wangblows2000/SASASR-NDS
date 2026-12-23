#include <nitro/types.h>
#include "w37/xo.h"

#pragma thumb on

typedef struct UnkStruct_020acfc0 UnkStruct_020acfc0;
typedef void (*CbFn_020acfc0)(UnkStruct_020acfc0 *, s32, s32, s32, s32);
typedef struct { CbFn_020acfc0 fn; } CbHolder_020acfc0;

struct UnkStruct_020acfc0 {
    u8 pad0[8];
    W37Ctx *ctx;     /* 0x08 */
    u8 padc[0x24 - 0xc];
    s32 depth;       /* 0x24 */
    u8 pad28[0x98 - 0x28];
    s32 handler;     /* 0x98 */
};

CbHolder_020acfc0 *ArrayNth(s32);
void gti2CloseSocket(W37Ctx *);

BOOL gti2SendFilterCallback(UnkStruct_020acfc0 *o, s32 a1, s32 a2, s32 a3, s32 a4) {
    CbHolder_020acfc0 *h;
    W37Ctx *c;
    if (o == NULL) return TRUE;
    h = ArrayNth(o->handler);
    if (h == NULL) return TRUE;
    if (a3 == 0 || a2 == 0) {
        a2 = 0;
        a3 = 0;
    }
    o->depth++;
    o->ctx->depth++;
    h->fn(o, a1, a2, a3, a4);
    o->depth--;
    o->ctx->depth--;
    c = o->ctx;
    if (c->unk14 != 0 && c->depth == 0) {
        gti2CloseSocket(c);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
