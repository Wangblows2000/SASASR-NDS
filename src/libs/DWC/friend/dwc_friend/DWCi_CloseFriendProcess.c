/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_friend[];

void DWCi_CloseFriendProcess(void) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_friend + 0xc);
    if (t0 != 0) {
        *(u32 *)t0 = 0;
        *(u8 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_friend + 0xc) + 0x1e) = 0;
        *(u8 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_friend + 0xc) + 0x1f) = 0;
    }
}

#pragma thumb reset
