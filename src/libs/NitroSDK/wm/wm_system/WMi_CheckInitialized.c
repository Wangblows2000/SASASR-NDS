/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSystem_wm_system[];

s32 WMi_CheckInitialized(void) {
    if (*(u16 *)sSystem_wm_system != 0) {
        return 0;
    }
    return 3;
}

#pragma thumb reset
