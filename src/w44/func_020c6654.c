#include <nitro/types.h>
#include <w44/sndsys.h>

#pragma thumb on

static inline void Set(u32 bit) {
    data_021263a4.alarmMask |= bit;
}

int func_020c6654(void) {
    int i;
    u32 bit = 1;
    for (i = 0; i < 8; i++) {
        if (!(data_021263a4.alarmMask & bit)) {
            Set(bit);
            return i;
        }
        bit <<= 1;
    }
    return -1;
}

#pragma thumb reset
