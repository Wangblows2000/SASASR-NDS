#include <nitro/types.h>

#pragma thumb on

extern char *data_021115a0;

void func_020ac384(char *buf, s32 len) {
    s32 i = 0;
    char *k = data_021115a0;
    for (; i < len; i++) {
        buf[i] ^= *k;
        k++;
        if (*k == 0) {
            k = data_021115a0;
        }
    }
}

#pragma thumb reset
