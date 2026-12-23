/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_CheckInitialized();

s32 WM_GetAllowedChannel(void) {
    s32 t0 = WMi_CheckInitialized();
    if (t0 != 0) {
        return 0x8000;
    }
    return *(u16 *)0x2fffcfa;
}

#pragma thumb reset
