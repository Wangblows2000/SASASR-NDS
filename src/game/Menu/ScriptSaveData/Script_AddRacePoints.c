/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 License_AddRacePoints();
s32 SaveData_UnlockRankChallenges();

void Script_AddRacePoints(s32 p0, u8 *p1) {
    License_AddRacePoints(((*(u32 *)gGameData + 0x10) + (0x18 * *(u8 *)((u8 *)*(u32 *)gGameData + 0x1484))), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), (0x18 * *(u8 *)((u8 *)*(u32 *)gGameData + 0x1484)), (*(u32 *)gGameData + 0x10));
    SaveData_UnlockRankChallenges((*(u32 *)gGameData + 0x174), *(u32 *)((u8 *)(*(u32 *)gGameData + (0x18 * *(u8 *)((u8 *)*(u32 *)gGameData + 0x1484))) + 0x24));
}

#pragma thumb reset
