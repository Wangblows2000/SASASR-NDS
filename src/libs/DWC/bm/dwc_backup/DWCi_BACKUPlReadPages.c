/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNvram_dwc_backup[];
s32 readNvram();

void DWCi_BACKUPlReadPages(s32 p0, s32 p1, s32 p2) {
    readNvram((*(u32 *)((u8 *)sNvram_dwc_backup + 0x8) + ((s32)p1 << 8)), ((s32)p2 << 8), p0, *(u32 *)((u8 *)sNvram_dwc_backup + 0x8));
}

#pragma thumb reset
