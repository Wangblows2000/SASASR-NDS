#include <nitro/types.h>

u32 vsnprintf(char *s, u32 n, const char *fmt, char *ap);

#pragma thumb on
u32 sprintf(char *s, const char *fmt, ...) {
    return vsnprintf(s, -1, fmt, (char *)(((u32)&fmt & ~3) + 4));
}
#pragma thumb reset
