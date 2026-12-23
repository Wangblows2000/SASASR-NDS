#include <nitro/types.h>

#pragma thumb on

void ScriptVm_VPrintf(void *o, const char *fmt, void *va);

void ScriptVm_Printf(void *o, const char *fmt, ...) {
    char *va = (char *)((u32)&fmt & ~3) + 4;
    ScriptVm_VPrintf(o, fmt, va);
}

#pragma thumb reset
