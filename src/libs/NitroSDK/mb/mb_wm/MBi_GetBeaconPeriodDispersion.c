#include <nitro/types.h>

#pragma thumb on

void OS_GetMacAddress(u8 *mac);

u32 MBi_GetBeaconPeriodDispersion(void) {
    u8 mac[6];
    u32 sum;
    s32 i;
    OS_GetMacAddress(mac);
    i = 0;
    sum = 0;
    for (; i < 6; i++) {
        sum += mac[i];
    }
    sum += *(u32 *)0x02fffc3c;
    return (sum * 7) % 20;
}

#pragma thumb reset
