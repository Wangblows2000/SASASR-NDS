/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void WMi_SleepCallback();
extern u8 sSystem_wm_system[];
s32 PM_InsertPreSleepCallback();
extern u8 sSleepCallbackInfo_wm_system[];

void WMi_InsertSleepCallback(void) {
    *(u32 *)((u8 *)sSystem_wm_system + 0x8) = (u32)WMi_SleepCallback;
    *(u32 *)((u8 *)sSystem_wm_system + 0xc) = 0;
    PM_InsertPreSleepCallback(sSleepCallbackInfo_wm_system, 0x3e8);
}

#pragma thumb reset
