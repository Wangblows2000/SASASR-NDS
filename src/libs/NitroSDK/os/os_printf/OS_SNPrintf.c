#include <nitro/types.h>
int OS_VSNPrintf(void *dst, u32 n, const char *fmt, char *ap);
#pragma thumb on
int OS_SNPrintf(void *dst, u32 n, const char *fmt, ...) {
    char *ap = (char *)(((u32)&fmt & ~3) + 4);
    return OS_VSNPrintf(dst, n, fmt, ap);
}
#pragma thumb reset
