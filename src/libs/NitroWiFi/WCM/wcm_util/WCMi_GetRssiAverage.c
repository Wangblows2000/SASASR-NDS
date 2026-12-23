#include <nitro/types.h>

#pragma thumb on

extern u8 wcmRssiIndex;
extern u8 wcmRssi[];

u8 WCMi_GetRssiAverage(void) {
    int sum = 0;
    u8 cnt = wcmRssiIndex;
    int i;
    if (cnt > 16) {
        for (i = 0; i < 16; i++) {
            sum += wcmRssi[i];
        }
        sum /= 16;
    } else if (cnt != 0) {
        for (i = 0; i < cnt; i++) {
            sum += wcmRssi[i];
        }
        sum /= cnt;
    }
    return sum;
}

#pragma thumb reset
