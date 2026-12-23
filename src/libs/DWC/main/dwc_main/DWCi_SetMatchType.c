/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_main[];

void DWCi_SetMatchType(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x365) = p0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0xae8) = 0;
}

#pragma thumb reset
