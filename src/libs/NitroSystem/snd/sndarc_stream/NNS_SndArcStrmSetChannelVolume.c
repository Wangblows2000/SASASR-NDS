#include <nitro/types.h>
extern s16 SNDi_DecibelTable[];
void NNS_SndStrmSetChannelVolume(void *o, s32 a, s32 b);
#pragma thumb on
void NNS_SndArcStrmSetChannelVolume(void **p, s32 a, s32 i) {
    if (*(void *volatile *)p != 0) {
        NNS_SndStrmSetChannelVolume(*(void *volatile *)p, a, SNDi_DecibelTable[i]);
    }
}
#pragma thumb reset
