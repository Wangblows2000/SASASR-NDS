#include <nitro/types.h>

#pragma thumb on

int vsscanf(char *buf, const char *fmt, void *va);

int sscanf(char *buf, const char *fmt, ...) {
    return vsscanf(buf, fmt, (char *)((u32)&fmt & ~3) + 4);
}

#pragma thumb reset
