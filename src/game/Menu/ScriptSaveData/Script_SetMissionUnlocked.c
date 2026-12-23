/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 SaveData_SetMissionUnlocked();

void Script_SetMissionUnlocked(s32 p0, u8 *p1) {
    SaveData_SetMissionUnlocked((*(u32 *)gGameData + 0x174), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)gGameData);
}

#pragma thumb reset
