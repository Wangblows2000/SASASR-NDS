/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void GameData_SetLicenseDataDirty(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x1410) == 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x8) + 0x18))(*(u32 *)((u8 *)p0 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x8) + 0x18));
    }
}

#pragma thumb reset
