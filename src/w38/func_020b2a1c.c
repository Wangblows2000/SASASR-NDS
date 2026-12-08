#include <nitro/types.h>

#pragma thumb on

extern char *data_02121b68;

char *func_020b2a1c(char *s, s32 delim) {
    char *start;
    if (s != 0) {
        data_02121b68 = s;
    }
    start = data_02121b68;
    while (data_02121b68[0] != 0 && data_02121b68[0] != delim) {
        data_02121b68++;
    }
    if (data_02121b68 == start) {
        start = 0;
    }
    if (data_02121b68[0] != 0) {
        *data_02121b68++ = 0;
    }
    return start;
}

#pragma thumb reset
