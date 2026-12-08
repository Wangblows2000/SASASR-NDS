#include <nitro/types.h>

#pragma thumb on

extern u8 data_02102d5c[];

char *func_0209c164(char *s) {
    char *ret = s;
    s32 c;
    while ((c = *s) != 0) {
        if (c >= 0 && c < 0x80) {
            c = data_02102d5c[c];
        }
        *s = c;
        s++;
    }
    return ret;
}

#pragma thumb reset
