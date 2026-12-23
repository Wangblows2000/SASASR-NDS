#include <nitro/types.h>
#include "libs/DWC/util/util_led.h"
#include "libs/NitroSDK/spi/pm.h"

#pragma thumb on

void DWCUtilLed_Update(void) {
    s32 v;
    if (PM_GetLEDPattern(&v) == 0 && v != 0xf) {
        PMi_SendLEDPatternCommand(0xf);
    }
}

void DWCUtilLed_Restore(void) {
    PMi_SendLEDPatternCommand(1);
}

#pragma thumb reset

