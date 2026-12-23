#include <nitro/types.h>

#pragma thumb on

extern u8 __lower_mapC[];

u32 StringHash_sb_serverlist(const char *s, u32 n) {
    u32 h = 0;
    int c;
    while ((c = *s) != 0) {
        if (c >= 0 && c < 0x80) {
            c = __lower_mapC[c];
        }
        h *= 0x9ccf9319; h += c;
        s++;
    }
    return h % n;
}

#pragma thumb reset
