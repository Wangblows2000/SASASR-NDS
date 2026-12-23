/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void FSi_OnRomReadDone();
extern u8 fsi_default_dma_no[];
s32 CARDi_ReadRom();

s32 FSi_ReadRomCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    CARDi_ReadRom(*(u32 *)fsi_default_dma_no, p2, p1, p3, (u32)FSi_OnRomReadDone, p0, 1);
    return 0x100;
}

#pragma thumb reset
