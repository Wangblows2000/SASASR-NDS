#include <nitro/types.h>
#include <w44/sndsys.h>

#pragma thumb on

void SND_LockChannel(u32 mask, u32 flags);

BOOL NNS_SndLockChannel(u32 mask) {
    if (mask == 0) {
        return TRUE;
    }
    if (sLocks_resource_mgr.chMask & mask) {
        return FALSE;
    }
    SND_LockChannel(mask, 0);
    sLocks_resource_mgr.chMask |= mask;
    return TRUE;
}

#pragma thumb reset
