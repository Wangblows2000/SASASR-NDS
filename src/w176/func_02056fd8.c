#include <nitro/types.h>

#pragma thumb on

void func_020e2a24(void *dst, const char *fmt, void *va);

void func_02056fd8(void *dst, const char *fmt, ...) {
    func_020e2a24(dst, fmt, (char *)((u32)&fmt & ~3) + 4);
}

#pragma thumb reset
