#include <nitro/types.h>

#pragma thumb on

void vsprintf(void *dst, const char *fmt, void *va);

void AudioUtil_SPrintf(void *dst, const char *fmt, ...) {
    vsprintf(dst, fmt, (char *)((u32)&fmt & ~3) + 4);
}

#pragma thumb reset
