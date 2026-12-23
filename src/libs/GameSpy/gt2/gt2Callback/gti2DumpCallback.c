#include <nitro/types.h>
#include "w37/xo.h"

#pragma thumb on

typedef struct { u8 pad[0x24]; s32 depth; } UnkStruct_020ad0c0;
typedef void (*CbFn_020ad0c0)(W37Ctx *, UnkStruct_020ad0c0 *, s32, s32, s32, s32, s32);

BOOL gti2DumpCallback(W37Ctx *c, UnkStruct_020ad0c0 *o, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    CbFn_020ad0c0 fn;
    if (c == NULL) return TRUE;
    if (a7 != 0) {
        fn = (CbFn_020ad0c0)c->cb28;
    } else {
        fn = (CbFn_020ad0c0)c->cb2c;
    }
    if (fn == NULL) return TRUE;
    if (a6 == 0 || a5 == 0) {
        a5 = 0;
        a6 = 0;
    }
    c->depth++;
    if (o != NULL) o->depth++;
    fn(c, o, a2, a3, a4, a5, a6);
    c->depth--;
    if (o != NULL) o->depth--;
    if (c->unk14 != 0 && c->depth == 0) {
        gti2CloseSocket(c);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
