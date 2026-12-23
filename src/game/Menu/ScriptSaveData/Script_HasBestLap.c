/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 ScriptVariant_SetInt();

void Script_HasBestLap(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if (t0 < 0x18) {
        s32 t1 = *(u32 *)gGameData;
        if (*(u8 *)((*(u32 *)gGameData + (t0 << 2)) + 0x5a) != 0) {
            ScriptVariant_SetInt(((u8 *)p1 + 0x14), 1, t1, t0);
            return;
        }
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
