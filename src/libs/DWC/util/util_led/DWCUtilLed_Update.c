#include <nitro/types.h>

#pragma thumb on

s32 PM_GetLEDPattern(s32 *out);
void PMi_SendLEDPatternCommand(s32 v);

void DWCUtilLed_Update(void) {
    s32 v;
    if (PM_GetLEDPattern(&v) == 0 && v != 0xf) {
        PMi_SendLEDPatternCommand(0xf);
    }
}

#pragma thumb reset
