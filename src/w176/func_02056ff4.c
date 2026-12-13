#include <nitro/types.h>

#pragma thumb on

void func_020e29e8(char *buf, u32 n, const char *fmt, void *va);

void func_02056ff4(char *buf, u32 n, const char *fmt, ...) {
    func_020e29e8(buf, n, fmt, (char *)((u32)&fmt & ~3) + 4);
}

#pragma thumb reset
