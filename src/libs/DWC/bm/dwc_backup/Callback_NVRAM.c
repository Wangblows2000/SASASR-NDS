/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNvram_dwc_backup[];

s32 Callback_NVRAM(s32 p0, s32 p1, s32 p2) {
    *(u16 *)sNvram_dwc_backup = ((u32)((s32)p1 << 0x18) >> 0x18);
    *(u32 *)((u8 *)sNvram_dwc_backup + 0x4) = 1;
    if ((s32)p2 != 0) {
        *(u16 *)sNvram_dwc_backup = 0xff;
    }
    return *(u16 *)sNvram_dwc_backup;
}

#pragma thumb reset
