#include <nitro/types.h>
extern u32 sLocks_resource_mgr[];
#pragma thumb on
void NNS_SndFreeAlarm(s32 n) {
    sLocks_resource_mgr[1] &= ~(1 << n);
}
#pragma thumb reset
