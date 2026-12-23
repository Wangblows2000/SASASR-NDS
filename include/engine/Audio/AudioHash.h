#ifndef ENGINE_AUDIO_AUDIOHASH_H
#define ENGINE_AUDIO_AUDIOHASH_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AudioHeapNames AudioHeapNames;
typedef struct Statics_020ebd7c Statics_020ebd7c;

typedef enum AudioHeapState {
    AUDIO_HEAPS_NONE = 0,
    AUDIO_HEAPS_GLOBAL = 1,
    AUDIO_HEAPS_GAME = 2
} AudioHeapState;

struct AudioHeapNames {
    /* 000 */ const char *dataSubHeap;  /* "DataSubHeap_", formatted with %s%02x */
    /* 004 */ const char *dataGameHeap;
    /* 008 */ const char *dataGlobalHeap;
    /* 00c */ u32 dataGameHeapId;
    /* 010 */ fx32 unk_10;  /* 2.0, part of the angle constants */
    /* 014 */ u32 dataGlobalHeapId;
    /* 018 */ const char *sramGameHeap;
    /* 01c */ s32 pi;
    /* 020 */ s32 fullCircle;  /* 360 */
    /* 024 */ const char *sramSubHeap;
    /* 028 */ s32 degToRad;  /* pi * 2 / 360 */
    /* 02c */ u32 sramGameHeapId;
    /* 030 */ const char *sramGlobalHeap;
    /* 034 */ u32 sramGlobalHeapId;
};

struct Statics_020ebd7c {
    fx32 full, two, pi, degToRad;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebd7c sAngleConstants_AudioHash;

s32 Audio_HashString(const char *name);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_AUDIOHASH_H */
