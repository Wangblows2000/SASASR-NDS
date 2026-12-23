/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptProgram_FindFunction();

void ScriptVm_FindFunctionByKey(u8 *p0, s32 p1) {
    ScriptProgram_FindFunction(p1, *(u32 *)((u8 *)p0 + 0x8), p0);
}

#pragma thumb reset
