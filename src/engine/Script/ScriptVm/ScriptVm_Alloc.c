/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptHeap_Alloc();

void ScriptVm_Alloc(s32 p0, s32 p1, s32 p2) {
    ScriptHeap_Alloc(p1, p2, p2);
}

#pragma thumb reset
