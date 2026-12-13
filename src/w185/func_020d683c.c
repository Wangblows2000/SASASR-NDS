#include <nitro/types.h>
int func_020d6858(void *dst, u32 n, const char *fmt, char *ap);
#pragma thumb on
int func_020d683c(void *dst, u32 n, const char *fmt, ...) {
    char *ap = (char *)(((u32)&fmt & ~3) + 4);
    return func_020d6858(dst, n, fmt, ap);
}
#pragma thumb reset
