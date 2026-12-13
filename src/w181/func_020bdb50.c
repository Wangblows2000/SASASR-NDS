#include <nitro/types.h>

#pragma thumb on

void func_020bdb50(u8 *end) {
    u32 i = 8;
    do {
        u8 v;
        end--;
        v = *end + 1;
        *end = v;
        if (v != 0) {
            break;
        }
    } while (--i != 0);
}

#pragma thumb reset
