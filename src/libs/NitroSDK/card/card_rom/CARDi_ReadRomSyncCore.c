/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sRomStat_card_rom[];
s32 CARDi_ReadRomIDCore();
s32 CARDi_CheckPulledOutCore();
s32 CARDi_RefreshRom();
extern u8 cardi_common[];

void CARDi_ReadRomSyncCore(s32 p0) {
    ((s32 (*)())*(u32 *)((u8 *)sRomStat_card_rom + 0xc))(0, *(u32 *)((u8 *)p0 + 0x500), *(u32 *)((u8 *)p0 + 0x4fc), *(u32 *)((u8 *)p0 + 0x504));
    CARDi_ReadRomIDCore();
    CARDi_CheckPulledOutCore();
    CARDi_RefreshRom(8);
    *(u32 *)*(u32 *)cardi_common = 0;
}

#pragma thumb reset
