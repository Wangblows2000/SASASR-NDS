/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptManager_IsRunning();
s32 ScriptVariant_SetInt();

void Script_IsScriptFinished(s32 p0, u8 *p1) {
    s32 t0 = ScriptManager_IsRunning(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    s32 v1 = 1;
    if (t0 != 0) {
        v1 = 0;
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), v1);
}

#pragma thumb reset
