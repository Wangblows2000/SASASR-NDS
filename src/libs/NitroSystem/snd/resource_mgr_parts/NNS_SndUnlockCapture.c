#include <nitro/types.h>
extern u32 sLocks_resource_mgr[];
#pragma thumb on
void NNS_SndUnlockCapture(u32 m) {
    sLocks_resource_mgr[0] &= ~m;
}
#pragma thumb reset
