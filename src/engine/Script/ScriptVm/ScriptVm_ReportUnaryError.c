/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptOperator_GetInfo();
s32 ScriptVariant_GetTypeName();
extern u8 data_0210bf20[];
s32 ScriptVm_Printf();
extern u8 kScriptNil[];
s32 ScriptVm_PushVariant();

void ScriptVm_ReportUnaryError(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ScriptOperator_GetInfo(p1);
    s32 t1 = ScriptVariant_GetTypeName(p2);
    ScriptVm_Printf(p0, data_0210bf20, *(u32 *)((u8 *)t0 + 0xc), t1);
    ScriptVm_PushVariant(p0, kScriptNil);
}

#pragma thumb reset
