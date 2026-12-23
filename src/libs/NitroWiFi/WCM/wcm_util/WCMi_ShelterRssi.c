#include <nitro/types.h>

#pragma thumb on

extern u8 wcmRssiIndex;
extern u8 wcmRssi[];

void *WCMi_GetSystemWork(void);

void WCMi_ShelterRssi(s32 x) {
    u8 v;
    u8 n;
    WCMi_GetSystemWork();
    if (x & 2) {
        v = x >> 2;
    } else {
        v = (x >> 2) + 25;
    }
    n = wcmRssiIndex;
    wcmRssi[n % 16] = v;
    if (n >= 16) {
        wcmRssiIndex = (n + 1) % 16 + 16;
    } else {
        wcmRssiIndex = n + 1;
    }
}

#pragma thumb reset
