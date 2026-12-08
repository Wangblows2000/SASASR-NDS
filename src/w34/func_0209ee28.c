#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

extern char data_0210f6b4[];

s32 func_020d680c(char *dst, const char *fmt, ...);

BOOL func_0209ee28(W34GBuf *b, s32 v) {
    char tmp[16];
    func_020d680c(tmp, data_0210f6b4, v);
    return func_0209ebc0(b, tmp, 0);
}

#pragma thumb reset
