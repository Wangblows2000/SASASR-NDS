#include <nitro/types.h>

void OS_GetMacAddress(u8 *mac);

#pragma thumb on

u16 WM_GetDispersionBeaconPeriod(void) {
    u8 mac[6];
    u16 sum;
    int i;
    OS_GetMacAddress(mac);
    for (i = 0, sum = 0; i < 6; i++) {
        sum = (u16)(sum + mac[i]);
    }
    sum = (u16)(sum + (u16)*(u32 *)0x02fffc3c);
    return (u16)((u16)(sum * 7) % 20 + 200);
}

#pragma thumb reset
