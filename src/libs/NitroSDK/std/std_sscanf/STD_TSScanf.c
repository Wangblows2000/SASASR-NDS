#include <nitro/types.h>

s32 STD_TVSScanf(char *buf, const char *fmt, void *ap);

#pragma thumb on
s32 STD_TSScanf(char *buf, const char *fmt, ...)
{
    return STD_TVSScanf(buf, fmt, (char *)((u32)&fmt & ~3) + 4);
}
#pragma thumb reset
