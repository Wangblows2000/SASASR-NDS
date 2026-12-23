// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

int RakuRaku_ByteToHex(char *buf, int val);

int RakuRaku_MacToString(char *buf, const s8 *mac) {
    char *p = buf;
    int i;
    for (i = 0; i < 6; i++) {
        p += RakuRaku_ByteToHex(p, *mac++);
        if (i < 5) {
            *p++ = ':';
        }
    }
    *p = 0;
    return p - buf;
}

#pragma thumb reset
