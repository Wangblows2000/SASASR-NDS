/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strlen();
s32 Hash_Lookup2();
s32 ScriptVm_FindFunctionByKey();

void ScriptVm_FindFunction(s32 p0, s32 p1) {
    s32 t0 = strlen(p1);
    s32 t1 = Hash_Lookup2(p1, t0, 0x4c11db7);
    ScriptVm_FindFunctionByKey(p0, t1);
}

#pragma thumb reset
