#include <nitro/types.h>

u32 func_020e29e8(char *s, u32 n, const char *fmt, char *ap);

#pragma thumb on
u32 func_020e2a38(char *s, const char *fmt, ...) {
    return func_020e29e8(s, -1, fmt, (char *)(((u32)&fmt & ~3) + 4));
}
#pragma thumb reset
