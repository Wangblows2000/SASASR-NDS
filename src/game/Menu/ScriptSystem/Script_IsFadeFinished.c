/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gScreenFade[];
s32 ScriptVariant_SetInt();

void Script_IsFadeFinished(s32 p0, s32 p1) {
    s32 v0 = 1;
    if (*(u8 *)((u8 *)*(u32 *)gScreenFade + 0x11) != 0) {
        v0 = 0;
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), v0, v0);
}

#pragma thumb reset
