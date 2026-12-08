#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_021116e4[];

s32 func_020ac8d8(W36GsCtx *m, s32 idx);
void func_020d680c(char *dst, const char *fmt, ...);
double func_020ac95c(W36GsCtx *m, const char *name, void *cb, double dflt, s32 idx);

double func_020aca14(W36GsCtx *m, const char *fmt, void *cb, double dflt, s32 idx) {
    char buf[0x40];
    func_020d680c(buf, data_021116e4, fmt, func_020ac8d8(m, idx));
    return func_020ac95c(m, buf, cb, dflt, idx);
}

#pragma thumb reset
