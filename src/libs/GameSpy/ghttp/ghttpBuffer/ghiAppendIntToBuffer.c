#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

extern char data_0210f6b4[];

s32 OS_SPrintf(char *dst, const char *fmt, ...);

BOOL ghiAppendIntToBuffer(W34GBuf *b, s32 v) {
    char tmp[16];
    OS_SPrintf(tmp, data_0210f6b4, v);
    return ghiAppendDataToBuffer(b, tmp, 0);
}

#pragma thumb reset
