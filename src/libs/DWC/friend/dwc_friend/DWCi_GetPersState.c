/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_friend[];

s32 DWCi_GetPersState(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_friend + 0xc) + 0x20);
}

#pragma thumb reset
