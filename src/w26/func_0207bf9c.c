// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

int func_0207bf68(char *buf, int val);

int func_0207bf9c(char *buf, const s8 *mac) {
    char *p = buf;
    int i;
    for (i = 0; i < 6; i++) {
        p += func_0207bf68(p, *mac++);
        if (i < 5) {
            *p++ = ':';
        }
    }
    *p = 0;
    return p - buf;
}

#pragma thumb reset
