/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARDi_ReadRomWithCPU();
extern u8 sRomStat_card_rom[];
s32 OS_GetBootType();
s32 CARD_GetOwnRomHeader();
s32 OS_GetLockID();
s32 CARD_LockRom();
extern u8 sOwnSignature_card_rom[];
s32 CARD_UnlockRom();
s32 OS_ReleaseLockID();

void CARDi_InitRom(void) {
    *(u32 *)((u8 *)sRomStat_card_rom + 0xc) = (u32)CARDi_ReadRomWithCPU;
    s32 t0 = OS_GetBootType(sRomStat_card_rom, (u32)CARDi_ReadRomWithCPU);
    if (t0 == 1) {
        s32 t1 = CARD_GetOwnRomHeader();
        s32 t2 = *(u32 *)(t1 + 0x80);
        if (t2 != 0) {
            s32 t3 = OS_GetLockID(t2);
            CARD_LockRom(((u32)(t3 << 0x10) >> 0x10));
            s32 t4 = CARD_GetOwnRomHeader();
            CARDi_ReadRomWithCPU(0, sOwnSignature_card_rom, *(u32 *)(t4 + 0x80), 0x88);
            CARD_UnlockRom(((u32)(t3 << 0x10) >> 0x10));
            OS_ReleaseLockID(((u32)(t3 << 0x10) >> 0x10));
        }
    }
}

#pragma thumb reset
