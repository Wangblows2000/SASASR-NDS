/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 readNvram();
extern u8 sNvram_dwc_backup[];

s32 DWCi_BACKUPlInit(u8 *p0) {
    s32 t0 = readNvram(0x20, 0x20, p0);
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)sNvram_dwc_backup + 0x8) = ((*(u16 *)p0 << 3) - 0x400);
    return 1;
}

#pragma thumb reset
