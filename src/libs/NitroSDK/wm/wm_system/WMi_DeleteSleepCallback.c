/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSleepCallbackInfo_wm_system[];
s32 PM_DeletePreSleepCallback();

void WMi_DeleteSleepCallback(void) {
    PM_DeletePreSleepCallback(sSleepCallbackInfo_wm_system);
}

#pragma thumb reset
