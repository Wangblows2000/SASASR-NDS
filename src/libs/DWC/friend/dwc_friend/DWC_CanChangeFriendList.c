/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_friend[];

s32 DWC_CanChangeFriendList(void) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_friend + 0xc);
    if (t0 != 0) {
        if ((u32)((u32)((*(u8 *)((u8 *)t0 + 0x1e) + 0xff) << 0x18) >> 0x18) <= (u32)1) {
            return 0;
        }
    }
    return 1;
}

#pragma thumb reset
