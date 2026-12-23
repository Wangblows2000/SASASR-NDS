#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern char data_02109070[];
void OS_SPrintf(char *dst, const char *fmt, ...);
u32 VMRefString_Create(const char *s);
void ScriptVariant_SetRefString(void *dst, u32 v);

void Script_FormatTime(s32 p0, UnkStruct_w15arg *p1) {
    char buf[0x20];
    u32 t = *(u32 *)p1->val;
    u32 frac = (u32)(100.0f * ((float)(t % 60) / 60.0f));
    u32 m = t / 3600;
    u32 s = (t % 3600) / 60;
    OS_SPrintf(buf, data_02109070, m, s, frac);
    ScriptVariant_SetRefString(p1->f14, VMRefString_Create(buf));
}

#pragma thumb reset
