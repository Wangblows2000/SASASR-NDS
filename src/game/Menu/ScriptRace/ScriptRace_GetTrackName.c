/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 VMRefString_Create();
s32 ScriptVariant_SetRefString();

void ScriptRace_GetTrackName(s32 p0, s32 p1) {
    s32 t0 = VMRefString_Create(*(u32 *)((u8 *)*(u32 *)gGameData + 0xb84), *(u32 *)gGameData);
    ScriptVariant_SetRefString(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
