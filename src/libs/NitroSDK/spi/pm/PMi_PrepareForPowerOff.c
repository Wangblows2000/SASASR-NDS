#include <nitro/types.h>

extern s32 sWaitBusyFlags_pm;
void OS_SpinWaitSysCycles(u32 t);
s32 PM_GetLCDPower(void);
s32 PM_SetBackLight(s32 a, s32 b);
s32 PM_SetLCDPower(s32 a);

#pragma thumb on
void PMi_PrepareForPowerOff(void)
{
    s32 saved;
    OS_SpinWaitSysCycles(0x360000);
    saved = sWaitBusyFlags_pm;
    sWaitBusyFlags_pm = 0xe;
    if (PM_GetLCDPower() != 1) {
        while (PM_SetBackLight(2, 0) != 0) {
            OS_SpinWaitSysCycles(0x51d23);
        }
        while (PM_SetLCDPower(1) == 0) {
            OS_SpinWaitSysCycles(5);
        }
    }
    sWaitBusyFlags_pm = saved;
}
#pragma thumb reset
