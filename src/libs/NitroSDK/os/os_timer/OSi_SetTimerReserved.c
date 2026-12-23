#include <nitro/types.h>

extern u16 OSi_TimerReserved;

#pragma thumb on
void OSi_SetTimerReserved(u32 n) {
    OSi_TimerReserved |= (u16)(1 << n);
}
#pragma thumb reset
