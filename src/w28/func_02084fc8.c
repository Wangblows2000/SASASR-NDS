#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

s32 func_02084fc8(s32 a) {
    s32 base = func_020cda5c(data_0212030c.f4, 0x1d);
    s32 i;
    for (i = 0; i < 4; i++, base++) {
        if (base == a) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
