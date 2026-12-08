#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121bbc;
extern u8 data_02121bbd[];

u8 func_020b5db8(void) {
    int sum = 0;
    u8 cnt = data_02121bbc;
    int i;
    if (cnt > 16) {
        for (i = 0; i < 16; i++) {
            sum += data_02121bbd[i];
        }
        sum /= 16;
    } else if (cnt != 0) {
        for (i = 0; i < cnt; i++) {
            sum += data_02121bbd[i];
        }
        sum /= cnt;
    }
    return sum;
}

#pragma thumb reset
