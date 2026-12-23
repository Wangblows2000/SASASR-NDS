#include <nitro/types.h>

BOOL GX_IsDispOn(void);
void GX_DispOff(void);
BOOL PMi_SetLCDPower(u32 mode, u32 sub, BOOL force, BOOL alt);

#pragma thumb on
BOOL PM_SetLCDPower(u32 mode) {
    if (mode != 1) {
        mode = 0;
        if (GX_IsDispOn()) {
            GX_DispOff();
        }
    }
    return PMi_SetLCDPower(mode, 0, 0, 1);
}
#pragma thumb reset
