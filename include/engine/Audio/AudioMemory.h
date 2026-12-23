#ifndef ENGINE_AUDIO_AUDIOMEMORY_H
#define ENGINE_AUDIO_AUDIOMEMORY_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/iSAudioHeap.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Statics_020ebddc Statics_020ebddc;
typedef struct iSAudioHeapManStatics iSAudioHeapManStatics;

struct Statics_020ebddc {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebddc sAngleConstants_AudioMemory;
extern iSAudioHeapManStatics gAudioHeapMan;

void *Audio_Alloc(s32 p0, s32 p1, s32 p2);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_AUDIOMEMORY_H */
