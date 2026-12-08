#include <nitro/types.h>

#pragma thumb on

int func_020b3fbc(u32 flags) {
    int n = 5;
    if (flags & 2) {
        n += 4;
    }
    if (flags & 8) {
        n += 4;
    }
    if (flags & 0x10) {
        n += 2;
    }
    if (flags & 0x20) {
        n += 2;
    }
    return n;
}

#pragma thumb reset
