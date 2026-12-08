#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_021116e4[];

s32 func_020ac8d8(W36GsCtx *m, s32 idx);
void func_020d680c(char *dst, const char *fmt, ...);
const char * func_020ac9a4(W36GsCtx *m, const char *name, void *cb, const char * dflt, s32 idx);

const char * func_020aca54(W36GsCtx *m, const char *fmt, void *cb, const char * dflt, s32 idx) {
    char buf[0x40];
    func_020d680c(buf, data_021116e4, fmt, func_020ac8d8(m, idx));
    return func_020ac9a4(m, buf, cb, dflt, idx);
}

#pragma thumb reset
