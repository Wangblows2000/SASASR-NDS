#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern void *gScreenManager;
void ScreenManager_DebugPrintColour(void *p, u8 a, u8 b, u8 c, s32 d, void *buf);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_unk_02055128(s32 p0, UnkStruct_w15arg *p1) {
    u8 buf[0x40];
    ScreenManager_DebugPrintColour(gScreenManager, 0, 3, 0xaf, 0xffffff, buf);
    ScriptVariant_SetInt(p1->f14, 0);
}

#pragma thumb reset
