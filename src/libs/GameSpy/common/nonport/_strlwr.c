#include <nitro/types.h>

#pragma thumb on

extern u8 __lower_mapC[];

char *_strlwr(char *s) {
    char *ret = s;
    s32 c;
    while ((c = *s) != 0) {
        if (c >= 0 && c < 0x80) {
            c = __lower_mapC[c];
        }
        *s = c;
        s++;
    }
    return ret;
}

#pragma thumb reset
