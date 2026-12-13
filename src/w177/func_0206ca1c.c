#include <nitro/types.h>

#pragma thumb on

void func_0206ca38(void *o, const char *fmt, void *va);

void func_0206ca1c(void *o, const char *fmt, ...) {
    char *va = (char *)((u32)&fmt & ~3) + 4;
    func_0206ca38(o, fmt, va);
}

#pragma thumb reset
