#ifndef ENGINE_AUDIO_STAUDIODS_H
#define ENGINE_AUDIO_STAUDIODS_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/STAudio.h"
#include "game/Audio/AudioManager.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct STAudioConsts STAudioConsts;
typedef struct STAudioStatics STAudioStatics;
typedef struct SounderCache SounderCache;
typedef struct Statics_020ec0d0 Statics_020ec0d0;
typedef struct iSAL1_AudioManager iSAL1_AudioManager;
typedef struct iSAL2_Sounder iSAL2_Sounder;

struct STAudioConsts {
    /* 000 */ u16 sramAlign;  /* 20 in the image, 8 after STAudio_InitMemory; also read by seg19 */
    /* 002 */ u16 pad_2;
    /* 004 */ fx32 degToRad;  /* pi * 2 / 360, from a header; one copy in each audio source file */
    /* 008 */ AudioKey lastKey;  /* key of lastSounder */
    /* 00c */ fx32 pi;  /* 3244 */
    /* 010 */ fx32 c360;  /* 168000 */
    /* 014 */ fx32 c2;  /* 2000 */
};

struct STAudioStatics {
    /* 000 */ u8 ownsSramMemory;  /* 1: sramMemory was allocated here (operator new[]) */
    /* 001 */ s8 subHeapCount;  /* 0 in this game; last argument of manager slot 1c */
    /* 002 */ u8 ownsDataMemory;  /* 1: dataMemory was allocated here */
    /* 003 */ u8 pad_3;
    /* 004 */ iSAL1_AudioManager *soundManager;  /* 02118b78 */
    /* 008 */ void *sramMemory;  /* 02118b7c */
    /* 00c */ u32 dataMemorySize;  /* 02118b80, 11800 */
    /* 010 */ void *dataMemory;  /* 02118b84 */
    /* 014 */ u32 sramMemorySize;  /* 02118b88, 5f000 */
    /* 018 */ iSAL2_Sounder *lastSounder;  /* 02118b8c, object found for STAudioConsts.lastKey */
    /* 01c */ u8 cacheDtorNode[0xc];  /* 02118b90, runtime destructor list node */
    /* 028 */ struct SounderCache cache;  /* 02118b9c */
};

struct Statics_020ec0d0 {
    fx32 full, two, pi, degToRad;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ec0d0 sAngleConstants_STAudioDS;
extern u8 data_0210a4ac[];

s32 STAudio_Create(u32 a, const char *name, s32 c);
void *STAudio_CreateChannel(s32 p0, s32 p1, s32 p2);
void *STAudio_CreateStreamer(s32 p0, s32 p1, s32 p2);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_STAUDIODS_H */
