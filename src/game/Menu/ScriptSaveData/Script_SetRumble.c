/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 GameData_SetLicenseDataDirty();

void Script_SetRumble(s32 p0, u8 *p1) {
    s32 v0 = 1;
    if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) == 0) {
        v0 = 0;
    }
    s32 t1 = *(u32 *)gGameData;
    s32 t2 = *(u8 *)((u8 *)*(u32 *)gGameData + 0x11c);
    if (v0 != t2) {
        *(u8 *)((u8 *)t1 + 0x11c) = v0;
        GameData_SetLicenseDataDirty(*(u32 *)gGameData, gGameData, t2, t1);
    }
}

#pragma thumb reset
