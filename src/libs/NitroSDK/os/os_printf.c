#include <nitro/types.h>
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/std/std_sprintf.h"

#pragma thumb on
int OS_SPrintf(void *dst, const char *fmt, ...) {
    char *ap = (char *)(((u32)&fmt & ~3) + 4);
    return ((int (*)(void *, const char *, char *))OS_VSPrintf)(dst, fmt, ap);
}

void OS_VSPrintf(s32 p0, s32 p1, s32 p2) {
    OS_VSNPrintf(p0, 0x7fffffff, p1, p2);
}

int OS_SNPrintf(void *dst, u32 n, const char *fmt, ...) {
    char *ap = (char *)(((u32)&fmt & ~3) + 4);
    return ((int (*)(void *, u32, const char *, char *))OS_VSNPrintf)(dst, n, fmt, ap);
}

void OS_VSNPrintf(s32 p0, s32 p1, s32 p2, s32 p3) {
    STD_TVSNPrintf((char *)p0, p1, (const char *)p2, (char *)p3);
}

#pragma thumb reset

