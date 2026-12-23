/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 OS_SpinWaitSysCycles();
s32 PM_ForceToPowerOff();

void DWCUtilEraseDone_PowerOff(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            OS_SpinWaitSysCycles(0x800000);
            PM_ForceToPowerOff();
        }
    }
}

#pragma thumb reset
