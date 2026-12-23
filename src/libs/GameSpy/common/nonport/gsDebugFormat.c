#include <nitro/types.h>

#pragma thumb on

void gsDebugVaList(s32 type, s32 cat, s32 level, const char *fmt, char *ap);

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...) {
    char *ap = (char *)((u32)&fmt & ~3U) + 4;
    gsDebugVaList(type, cat, level, fmt, ap);
}

#pragma thumb reset
