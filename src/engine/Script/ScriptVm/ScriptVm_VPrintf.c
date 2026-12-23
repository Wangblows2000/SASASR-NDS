#include <nitro/types.h>
void vsnprintf(char *buf, u32 n, const char *fmt, void *va);
void ScriptVm_Print(void *o, const char *s);
#pragma thumb on
void ScriptVm_VPrintf(void *o, const char *fmt, void *va) {
    char buf[0x400];
    vsnprintf(buf, 0x400, fmt, va);
    ScriptVm_Print(o, buf);
}
#pragma thumb reset
