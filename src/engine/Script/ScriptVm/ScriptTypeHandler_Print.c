/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210bef0[];
s32 ScriptVm_Print();

void ScriptTypeHandler_Print(s32 p0, s32 p1) {
    ScriptVm_Print(p1, data_0210bef0);
}

#pragma thumb reset
