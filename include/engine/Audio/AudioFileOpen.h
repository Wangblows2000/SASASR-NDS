#ifndef ENGINE_AUDIO_AUDIOFILEOPEN_H
#define ENGINE_AUDIO_AUDIOFILEOPEN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AudioFile AudioFile;
typedef struct Statics_020ebd5c Statics_020ebd5c;

struct Statics_020ebd5c {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebd5c sAngleConstants_AudioFileOpen;
extern char data_02109094[];
extern u8 gAudioRootPath[];

s32 AudioFile_Open(AudioFile *o, s32 id, s32 a, s32 b, u8 d);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_AUDIOFILEOPEN_H */
