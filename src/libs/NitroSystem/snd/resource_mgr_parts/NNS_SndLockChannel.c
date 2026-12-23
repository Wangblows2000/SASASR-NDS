#include <nitro/types.h>
#include "libs/NitroSystem/snd/resource_mgr.h"
#include "libs/NitroSDK/snd/snd_interface.h"

/* sState_main (sub-objects at 0x02126384 / 0x02126394 are separate symbols) */

/* sLocks_resource_mgr: channel / alarm allocation masks */

#pragma thumb on

BOOL NNS_SndLockChannel(u32 mask) {
    if (mask == 0) {
        return TRUE;
    }
    if (sLocks_resource_mgr.channelLock & mask) {
        return FALSE;
    }
    SND_LockChannel(mask, 0);
    sLocks_resource_mgr.channelLock |= mask;
    return TRUE;
}

#pragma thumb reset
