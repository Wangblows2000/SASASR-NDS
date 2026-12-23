/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_main[];

void DWCi_ChangeState(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x28) = *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x24);
    *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x24) = p0;
}

#pragma thumb reset
