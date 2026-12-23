#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

extern char data_021116e4[];

s32 GetTeamIndex(W36GsCtx *m, s32 idx);
void OS_SPrintf(char *dst, const char *fmt, ...);
s32 ServerOpInt(W36GsCtx *m, const char *name, void *cb, s32 dflt, s32 idx);

s32 TeamOpInt(W36GsCtx *m, const char *fmt, void *cb, s32 dflt, s32 idx) {
    char buf[0x40];
    OS_SPrintf(buf, data_021116e4, fmt, GetTeamIndex(m, idx));
    return ServerOpInt(m, buf, cb, dflt, idx);
}

#pragma thumb reset
