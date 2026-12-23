#ifndef ENGINE_AUDIO_AUDIOPLATFORMHOOKS_H
#define ENGINE_AUDIO_AUDIOPLATFORMHOOKS_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

s32 AudioFile_ResolvePath(s32 p0, s32 p1, s32 p2, s32 p3);
void Audio_HashStringHook(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_AUDIOPLATFORMHOOKS_H */
