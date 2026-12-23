/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVariant_GetTypeName();
s32 ScriptOperator_GetInfo();
extern u8 data_0210bf38[];
s32 ScriptVm_Printf();
extern u8 kScriptNil[];
s32 ScriptVm_PushVariant();

void ScriptVm_ReportBinaryError(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = ScriptVariant_GetTypeName(p2);
    s32 t1 = ScriptOperator_GetInfo(p1);
    s32 t2 = ScriptVariant_GetTypeName(p3);
    ScriptVm_Printf(p0, data_0210bf38, t0, *(u32 *)((u8 *)t1 + 0xc), t2);
    ScriptVm_PushVariant(p0, kScriptNil);
}

#pragma thumb reset
