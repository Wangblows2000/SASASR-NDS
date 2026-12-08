#include <nitro/types.h>

#pragma thumb on

extern u8 data_02102d5c[];

u32 func_020b39c0(const char *s, u32 n) {
    u32 h = 0;
    int c;
    while ((c = *s) != 0) {
        if (c >= 0 && c < 0x80) {
            c = data_02102d5c[c];
        }
        h *= 0x9ccf9319; h += c;
        s++;
    }
    return h % n;
}

#pragma thumb reset
