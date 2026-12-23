/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_CallMain();

void ScriptThread_CallMain(u8 *p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)((u8 *)p0 + 0x28) = p3;
    ScriptVm_CallMain(p0, p1, p2);
}

#pragma thumb reset
