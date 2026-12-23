#ifndef ENGINE_AUDIO_AUDIOMEMORYFIND_H
#define ENGINE_AUDIO_AUDIOMEMORYFIND_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Statics_020ebdbc Statics_020ebdbc;

struct Statics_020ebdbc {
    fx32 full, two, pi, degToRad;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebdbc sAngleConstants_AudioMemoryFind;

char *AudioMemory_Find(char *hay, u32 hlen, const u8 *needle, u32 nlen);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_AUDIOMEMORYFIND_H */
