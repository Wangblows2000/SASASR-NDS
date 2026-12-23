#include <nitro/types.h>
#include <w44/sndsys.h>

#pragma thumb on

static inline void Set(u32 bit) {
    sLocks_resource_mgr.alarmMask |= bit;
}

int NNS_SndAllocAlarm(void) {
    int i;
    u32 bit = 1;
    for (i = 0; i < 8; i++) {
        if (!(sLocks_resource_mgr.alarmMask & bit)) {
            Set(bit);
            return i;
        }
        bit <<= 1;
    }
    return -1;
}

#pragma thumb reset
