#include <nitro/types.h>
int OS_VSPrintf(void *dst, const char *fmt, char *ap);
#pragma thumb on
int OS_SPrintf(void *dst, const char *fmt, ...) {
    char *ap = (char *)(((u32)&fmt & ~3) + 4);
    return OS_VSPrintf(dst, fmt, ap);
}
#pragma thumb reset
