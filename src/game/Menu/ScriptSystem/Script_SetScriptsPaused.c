/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptManager_SetPaused();

void Script_SetScriptsPaused(s32 p0, u8 *p1) {
    s32 v0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if ((u32)*(u32 *)*(u32 *)((u8 *)p1 + 0xc) >= (u32)1) {
        v0 = 1;
    } else {
        v0 = 0;
    }
    ScriptManager_SetPaused(v0, p1);
}

#pragma thumb reset
