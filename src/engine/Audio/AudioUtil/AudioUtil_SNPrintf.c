#include <nitro/types.h>

#pragma thumb on

void vsnprintf(char *buf, u32 n, const char *fmt, void *va);

void AudioUtil_SNPrintf(char *buf, u32 n, const char *fmt, ...) {
    vsnprintf(buf, n, fmt, (char *)((u32)&fmt & ~3) + 4);
}

#pragma thumb reset
