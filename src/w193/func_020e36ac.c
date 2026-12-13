#include <nitro/types.h>

#pragma thumb on

int func_020e3678(char *buf, const char *fmt, void *va);

int func_020e36ac(char *buf, const char *fmt, ...) {
    return func_020e3678(buf, fmt, (char *)((u32)&fmt & ~3) + 4);
}

#pragma thumb reset
