#include <nitro/types.h>

#pragma thumb on

int FSi_DecrementSjisPosition(const char *s, int len) {
    int i = len - 1;
    while (i > 0 && (u32)(((u8)s[i - 1] ^ 0x20) - 0xa1) < 0x3c) {
        i--;
    }
    return (len - 1) - ((len - 1 - i) & 1);
}

#pragma thumb reset
