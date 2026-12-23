/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strlen();
s32 Hash_Lookup2();
s32 ScriptManager_StartByKey();

void ScriptManager_Start(s32 p0, s32 p1) {
    s32 t0 = strlen();
    s32 t1 = Hash_Lookup2(p0, t0, 0x4c11db7);
    ScriptManager_StartByKey(t1, p1);
}

#pragma thumb reset
