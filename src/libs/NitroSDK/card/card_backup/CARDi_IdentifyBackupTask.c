/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARDi_Request();
extern u8 sBackupCachePage_card_backup[];

void CARDi_IdentifyBackupTask(u8 *p0) {
    CARDi_Request(p0, 2, 1);
    *(u32 *)((u8 *)*(u32 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)*(u32 *)p0 + 0x10) = (u32)sBackupCachePage_card_backup;
    *(u32 *)((u8 *)*(u32 *)p0 + 0x14) = 1;
    CARDi_Request(p0, 6, 1);
}

#pragma thumb reset
