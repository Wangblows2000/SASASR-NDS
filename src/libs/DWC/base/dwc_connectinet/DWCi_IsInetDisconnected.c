/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sInet_dwc_connectinet[];

s32 DWCi_IsInetDisconnected(void) {
    s32 t0 = *(u32 *)((u8 *)sInet_dwc_connectinet + 0x4);
    if (t0 != 0) {
        if (*(u16 *)((u8 *)t0 + 0x4) == 6) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
