/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_main[];
s32 DWC_GetServerAID();

s32 DWC_IsServerMyself(void) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_main + 0x4);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = DWC_GetServerAID(t0);
    if (t1 == 0xff) {
        return 0;
    }
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x366) == 2) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
