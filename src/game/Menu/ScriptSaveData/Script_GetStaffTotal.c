/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 TrackTimes_GetStaffTotal();
s32 ScriptVariant_SetInt();

void Script_GetStaffTotal(s32 p0, u8 *p1) {
    s32 t0 = TrackTimes_GetStaffTotal((*(u32 *)gGameData + 0x58), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
