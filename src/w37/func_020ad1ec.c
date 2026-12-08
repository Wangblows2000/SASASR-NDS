#include <nitro/types.h>
#include "w37/xo.h"

#pragma thumb on

typedef struct { void *f[4]; } UnkStruct_020ad1ec_cbs;
typedef struct { u8 b[0x20]; } UnkStruct_020ad1ec_loc;

void func_020af2dc(void *, s32 *);
void *func_0209c67c(s32);
void func_020e1294(void *, void *, s32);
void func_020acba0(UnkStruct_020ad1ec_loc *);
void func_020acc30(void *, UnkStruct_020ad1ec_loc *);
void func_020ae690(W37Ctx *, UnkStruct_020ad1ec_loc *);

BOOL func_020ad1ec(W37Ctx *c, void *src, s32 len, UnkStruct_020ad1ec_cbs *cbs) {
    UnkStruct_020ad1ec_loc loc;
    func_020af2dc(&src, &len);
    if (len > 0) {
        c->buf = func_0209c67c(len);
        if (c->buf == NULL) return TRUE;
        func_020e1294(c->buf, src, len);
        c->bufLen = len;
    }
    if (cbs != NULL) {
        *(UnkStruct_020ad1ec_cbs *)&c->cb28 = *cbs;
    }
    func_020acba0(&loc);
    func_020acc30((u8 *)c + 0x68, &loc);
    func_020ae690(c, &loc);
    c->unkc = 0;
    return FALSE;
}

#pragma thumb reset
