#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern void *gScreenManager;
void Script_FormatArgs(void *src, void *buf, s32 size);
void ScreenManager_DebugPrintColour(void *p, u8 a, u8 b, u8 c, s32 d, void *buf);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_DebugPrintAtColour(s32 p0, UnkStruct_w15arg *p1) {
    u8 buf[0x40];
    s32 *v;
    Script_FormatArgs(&p1->val[4], buf, 0x200);
    v = p1->val;
    ScreenManager_DebugPrintColour(gScreenManager, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], buf);
    ScriptVariant_SetInt(p1->f14, 0);
}

#pragma thumb reset
