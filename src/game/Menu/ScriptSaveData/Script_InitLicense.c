/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 GameData_InitLicense();

void Script_InitLicense(s32 p0, u8 *p1) {
    GameData_InitLicense(*(u32 *)gGameData, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
