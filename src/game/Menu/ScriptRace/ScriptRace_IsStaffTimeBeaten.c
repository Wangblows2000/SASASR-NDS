/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 SaveData_IsStaffTimeBeaten();
s32 ScriptVariant_SetInt();

void ScriptRace_IsStaffTimeBeaten(s32 p0, u8 *p1) {
    s32 t0 = SaveData_IsStaffTimeBeaten((*(u32 *)gGameData + 0x174), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
