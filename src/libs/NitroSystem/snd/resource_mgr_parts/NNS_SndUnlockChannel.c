#include <nitro/types.h>
extern u32 sLocks_resource_mgr[];
void SND_UnlockChannel(u32 m, s32 x);
#pragma thumb on
void NNS_SndUnlockChannel(u32 m) {
    if (m) {
        SND_UnlockChannel(m, 0);
        sLocks_resource_mgr[2] &= ~m;
    }
}
#pragma thumb reset
