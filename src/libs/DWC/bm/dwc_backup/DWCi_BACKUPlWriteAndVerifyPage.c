/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNvram_dwc_backup[];
s32 writeNvram();
s32 verify_dwc_backup();

void DWCi_BACKUPlWriteAndVerifyPage(s32 p0, s32 p1, s32 p2) {
    writeNvram((*(u32 *)((u8 *)sNvram_dwc_backup + 0x8) + ((s32)p1 << 8)), 0x100, p0);
    verify_dwc_backup(p0, p1, p2);
}

#pragma thumb reset
