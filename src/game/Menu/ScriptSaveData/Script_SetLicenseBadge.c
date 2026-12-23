/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];

void Script_SetLicenseBadge(s32 p0, u8 *p1) {
    *(u8 *)((u8 *)(*(u32 *)gGameData + (*(u8 *)((u8 *)*(u32 *)gGameData + 0x1484) * 0x18)) + 0x1b) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
}

#pragma thumb reset
