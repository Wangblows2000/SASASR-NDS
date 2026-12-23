#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_021116e4[];

s32 GetTeamIndex(W36GsCtx *m, s32 idx);
void OS_SPrintf(char *dst, const char *fmt, ...);
const char * ServerOpString(W36GsCtx *m, const char *name, void *cb, const char * dflt, s32 idx);

const char * TeamOpString(W36GsCtx *m, const char *fmt, void *cb, const char * dflt, s32 idx) {
    char buf[0x40];
    OS_SPrintf(buf, data_021116e4, fmt, GetTeamIndex(m, idx));
    return ServerOpString(m, buf, cb, dflt, idx);
}

#pragma thumb reset
