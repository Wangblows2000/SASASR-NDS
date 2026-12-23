/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_friend[];

s32 DWCi_GetFriendListLen(void) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_friend + 0xc);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x14);
    }
    return 0;
}

#pragma thumb reset
