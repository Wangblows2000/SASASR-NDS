#include <nitro/types.h>

#pragma thumb on

u8 encode_ct(u32 v) {
    if (v < 26) {
        return v + 'A';
    }
    if (v < 52) {
        return v + ('a' - 26);
    }
    if (v < 62) {
        return v - 4;
    }
    if (v == 62) {
        return '+';
    }
    if (v == 63) {
        return '/';
    }
    return 0;
}

#pragma thumb reset
