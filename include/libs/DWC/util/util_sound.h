#ifndef LIBS_DWC_UTIL_UTIL_SOUND_H
#define LIBS_DWC_UTIL_UTIL_SOUND_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilSoundWork DWCUtilSoundWork;

struct DWCUtilSoundWork {
    /* 000 */ u8 soundArc[0xa0];  /* (NNS) NNSSndArc */
    /* 0a0 */ void *handle;  /* (NNS) NNSSndHandle, the only one */
    /* 0a4 */ void *sdat;  /* sound/sound_data.sdat */
    /* 0a8 */ void *task;  /* main queue, DWCUtilSound_Main, priority 200 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210e290[];
extern DWCUtilSoundWork *sWork_util_sound;

void DWCUtilSound_Init(void);
void DWCUtilSound_Shutdown(void);
void DWCUtilSound_PlaySe(s32 p0);
void DWCUtilSound_SetVolume(s32 p0);
void DWCUtilSound_SetPitch(s32 p0, s32 p1);
void DWCUtilSound_StopSe(void);
void DWCUtilSound_Main(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_SOUND_H */
