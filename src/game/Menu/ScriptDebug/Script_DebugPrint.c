#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

void Script_FormatArgs(void *src, void *buf, s32 size);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_DebugPrint(s32 p0, UnkStruct_w15arg *p1) {
    u8 buf[0x200];
    Script_FormatArgs(p1->val, buf, sizeof(buf));
    ScriptVariant_SetInt(p1->f14, 0);
}

#pragma thumb reset
