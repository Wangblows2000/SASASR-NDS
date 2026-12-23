/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gFrontEnd[];
s32 ScriptVariant_SetUlong();

void ScriptNet_GetHostCount(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)gFrontEnd;
    if (t0 != 0) {
        ScriptVariant_SetUlong(((u8 *)p1 + 0x14), *(u32 *)t0, t0);
    }
}

#pragma thumb reset
