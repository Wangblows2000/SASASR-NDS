/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SegaMiles_GetRate();
s32 ScriptVariant_SetUlong();

void ScriptRace_GetMilesRate(s32 p0, u8 *p1) {
    s32 t0 = SegaMiles_GetRate(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ScriptVariant_SetUlong(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
