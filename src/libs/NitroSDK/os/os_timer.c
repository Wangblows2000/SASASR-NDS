#include <nitro/types.h>
#include "libs/NitroSDK/os/os_timer.h"

#pragma thumb on
void OSi_SetTimerReserved(u32 n) {
    OSi_TimerReserved |= (u16)(1 << n);
}
#pragma thumb reset
