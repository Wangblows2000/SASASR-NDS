#include <nitro/types.h>

#pragma thumb on

void func_0209c508(s32 type, s32 cat, s32 level, const char *fmt, char *ap);

void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...) {
    char *ap = (char *)((u32)&fmt & ~3U) + 4;
    func_0209c508(type, cat, level, fmt, ap);
}

#pragma thumb reset
