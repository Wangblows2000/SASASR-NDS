/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_friend[];

s32 DWC_SetBuddyFriendCallback(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_friend + 0xc);
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x44) = p0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_friend + 0xc) + 0x48) = p1;
    return 1;
}

#pragma thumb reset
