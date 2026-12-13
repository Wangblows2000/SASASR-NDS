#include <nitro/types.h>

s32 func_020daefc(char *buf, const char *fmt, void *ap);

#pragma thumb on
s32 func_020dae88(char *buf, const char *fmt, ...)
{
    return func_020daefc(buf, fmt, (char *)((u32)&fmt & ~3) + 4);
}
#pragma thumb reset
