#include <nitro/types.h>
#include "libs/NitroSystem/snd/resource_mgr.h"

/* sState_main (sub-objects at 0x02126384 / 0x02126394 are separate symbols) */

/* sLocks_resource_mgr: channel / alarm allocation masks */

#pragma thumb on

static inline void Set(u32 bit) {
    sLocks_resource_mgr.alarmLock |= bit;
}

int NNS_SndAllocAlarm(void) {
    int i;
    u32 bit = 1;
    for (i = 0; i < 8; i++) {
        if (!(sLocks_resource_mgr.alarmLock & bit)) {
            Set(bit);
            return i;
        }
        bit <<= 1;
    }
    return -1;
}

#pragma thumb reset
