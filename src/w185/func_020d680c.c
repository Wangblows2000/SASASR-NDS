#include <nitro/types.h>
int func_020d6828(void *dst, const char *fmt, char *ap);
#pragma thumb on
int func_020d680c(void *dst, const char *fmt, ...) {
    char *ap = (char *)(((u32)&fmt & ~3) + 4);
    return func_020d6828(dst, fmt, ap);
}
#pragma thumb reset
