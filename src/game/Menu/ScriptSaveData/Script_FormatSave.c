/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 GameData_FormatSave();

void Script_FormatSave(void) {
    s32 t0 = GameData_FormatSave(*(u32 *)gGameData);
    *(u32 *)*(u32 *)gGameData = t0;
}

#pragma thumb reset
