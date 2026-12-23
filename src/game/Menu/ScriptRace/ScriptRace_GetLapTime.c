/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 ScriptVariant_SetUlong();

void ScriptRace_GetLapTime(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    s32 t1 = (*(u32 *)gGameData + 0xacc);
    s32 v2 = t1;
    if ((u32)t0 >= (u32)5) {
        v2 = 0;
    } else {
        v2 = *(u32 *)((u8 *)(v2 + (t0 << 2)) + 0x120);
    }
    ScriptVariant_SetUlong(((u8 *)p1 + 0x14), v2, v2);
}

#pragma thumb reset
