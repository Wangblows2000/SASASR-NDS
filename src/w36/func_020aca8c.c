#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_021116ec[];

s32 func_020ac8f8(W36GsCtx *m, s32 idx);
void func_020d680c(char *dst, const char *fmt, ...);
s32 func_020ac918(W36GsCtx *m, const char *name, void *cb, s32 dflt, s32 idx);

s32 func_020aca8c(W36GsCtx *m, const char *fmt, void *cb, s32 dflt, s32 idx) {
    char buf[0x40];
    func_020d680c(buf, data_021116ec, fmt, func_020ac8f8(m, idx));
    return func_020ac918(m, buf, cb, dflt, idx);
}

#pragma thumb reset
