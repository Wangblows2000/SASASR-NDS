#include <nitro/types.h>
void ArcStrm_Stop(void *o, s32 a);
#pragma thumb on
void NNS_SndArcStrmStop(void **p, s32 a) {
    if (*(void *volatile *)p != 0) {
        ArcStrm_Stop(*(void *volatile *)p, a);
    }
}
#pragma thumb reset
