/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVariant_SetInt();

void Script_UsesMetricUnits(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
