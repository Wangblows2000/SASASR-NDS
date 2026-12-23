#ifndef GAME_AUDIO_AUDIOMANAGER_H
#define GAME_AUDIO_AUDIOMANAGER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/File.h"
#include "engine/Resource/ResourceManager.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AudioManager AudioManager;
typedef struct AudioManagerStatics AudioManagerStatics;
typedef struct FileReader FileReader;
typedef struct SpeechPlayer SpeechPlayer;
typedef struct SpeechQueueEntry SpeechQueueEntry;
typedef struct UnkStruct_0205ea74_AudioManager_dtor UnkStruct_0205ea74_AudioManager_dtor;
typedef struct UnkStruct_0205eaa8_AudioManager_deletingDtor UnkStruct_0205eaa8_AudioManager_deletingDtor;
typedef struct UnkStruct_0205ed30_AudioManager_StopAll UnkStruct_0205ed30_AudioManager_StopAll;
typedef struct UnkStruct_0205ed90_AudioManager_UnloadGameAudio UnkStruct_0205ed90_AudioManager_UnloadGameAudio;
typedef struct UnkStruct_0205ee58_AudioManager_Pause UnkStruct_0205ee58_AudioManager_Pause;
typedef struct UnkStruct_0205ef24_AudioManager_Resume UnkStruct_0205ef24_AudioManager_Resume;
typedef struct UnkStruct_0205f070 UnkStruct_0205f070;
typedef struct UnkStruct_0205f1c0 UnkStruct_0205f1c0;
typedef struct UnkStruct_0205f20c UnkStruct_0205f20c;
typedef struct UnkStruct_0205f264_SpeechPlayer_Update UnkStruct_0205f264_SpeechPlayer_Update;
typedef struct UnkVec_0205ec2c UnkVec_0205ec2c;
typedef struct UnkVec_0205ee18 UnkVec_0205ee18;
typedef struct iSAL1_AudioManager iSAL1_AudioManager;
typedef struct iSAL1_Channel iSAL1_Channel;
typedef struct iSAL1_ChannelData iSAL1_ChannelData;

#define AUDIO_ATTENUATION_MAX 10000
#define SPEECH_QUEUE_SIZE 6

typedef u32 AudioKey;

struct SpeechPlayer {
    /* 000 */ iSAL1_Channel *channel;  /* null = not playing */
    /* 004 */ iSAL1_ChannelData *channelData;  /* 60 bytes, name "STAudioCue" */
    /* 008 */ s32 state;  /* SpeechState */
    /* 00c */ iSAL1_AudioManager *soundManager;
    /* 010 */ void *buffer;  /* Audio_Alloc(1, 8000, SRAM) */
    /* 014 */ u32 bufferSize;  /* 8000, or 0 without a buffer */
    /* 018 */ SpeechQueueEntry queue[SPEECH_QUEUE_SIZE];
    /* 048 */ u32 queueCount;
    /* 04c */ FileReader reader;  /* seg00, size 1c */
    /* 068 */ u32 fileSize;
    /* 06c */ AudioKey speechGroupKey;  /* "Speech" */
    /* 070 */ AudioKey musicGroupKey;  /* "GameMusic", faded to 4b0 during speech */
    /* 074 */ void *speechGroup;
    /* 078 */ void *musicGroup;
    /* 07c */ u8 isPaused;  /* 1: SpeechPlayer_Update does nothing */
};

struct AudioManager {
    /* 000 */ void **vtable;
    /* 004 */ u32 unk_4;  /* only cleared */
    /* 008 */ u32 unk_8;  /* only cleared */
    /* 00c */ SpeechPlayer speech;  /* > +54 queueCount, +78/+7c group keys, +88 isPaused */
    /* 08c */ u32 unk_8c;  /* end value of the counter below, 0 = off; nobody sets it */
    /* 090 */ u32 unk_90;  /* frame counter */
    /* 094 */ u8 unk_94[0x80b4];  /* no user found */
    /* 8148 */ s32 revengeState;  /* RevengeMusicState */
    /* 814c */ AudioKey revengeKey;  /* "<character>AS" */
    /* 8150 */ s32 revengeFrames;  /* frames since the fade started */
    /* 8154 */ u8 wasMusicPaused;  /* music state before AudioManager_Pause */
};

struct AudioManagerStatics {
    /* 000 */ fx32 c2;  /* 04 */
    /* 004 */ fx32 pi;
    /* 008 */ AudioKey bodylandKey;  /* "Bodyland", not used by code */
    /* 00c */ AudioKey effectsGroupKey;  /* "SoundEffects" */
    /* 010 */ AudioKey speechGroupKey;  /* "Speech" */
    /* 014 */ AudioKey musicGroupKey;  /* "GameMusic" */
    /* 018 */ AudioKey userMusicGroupKey;  /* "UserMusic", not used by code */
    /* 01c */ fx32 degToRad;  /* 20 */
    /* 020 */ fx32 c360;
};

struct UnkStruct_0205f070 {
    u8 pad0[0x8148];
    u32 f8148;
    void *f814c;
    u32 f8150;
};

struct UnkStruct_0205f1c0 {
    u8 pad0[0x8148];
    u32 f8148;
    void *f814c;
    u32 f8150;
};

struct UnkStruct_0205f20c {
    u8 pad0[0x8148];
    u32 f8148;
    void *f814c;
    u32 f8150;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 sAudioManagerStatics[];
extern u8 AudioManager_vtable[];
extern u8 data_0210a588[];
extern char data_0210a594[];
extern u8 data_0210a59c[];
extern char data_0210a5fc[];
extern u8 data_0210a604[];
extern char data_0210a610[];
extern char data_0210a644[];
extern char data_0210a65c[];
extern char data_0210a66c[];
extern const char data_0210a6a4[];
extern const char data_0210a6b0[];
extern const char data_0210a6bc[];
extern const char data_0210a6c4[];
extern const char data_0210a6d4[];

AudioManager *AudioManager_ctor(AudioManager *p);
UnkStruct_0205ea74_AudioManager_dtor *AudioManager_dtor(UnkStruct_0205ea74_AudioManager_dtor *p);
UnkStruct_0205eaa8_AudioManager_deletingDtor *AudioManager_deletingDtor(UnkStruct_0205eaa8_AudioManager_deletingDtor *p);
void AudioManager_Init(AudioManager *p);
void AudioManager_Update(AudioManager *p, u32 x);
void AudioManager_PlayEffect(void *a, u32 key, s32 c, s32 d, const UnkVec_0205ec2c *v);
void AudioManager_StopAll(UnkStruct_0205ed30_AudioManager_StopAll *p);
void AudioManager_UnloadGameAudio(UnkStruct_0205ed90_AudioManager_UnloadGameAudio *p);
void AudioManager_PlayEffect3D(void *a, u32 b, const UnkVec_0205ee18 *v);
void AudioManager_PlayEffect2D(void *a, void *b);
void AudioManager_unk_0205ee54(void);
void AudioManager_Pause(UnkStruct_0205ee58_AudioManager_Pause *p);
void AudioManager_Resume(UnkStruct_0205ef24_AudioManager_Resume *p);
void AudioManager_Mute(void);
void AudioManager_Unmute(void);
s32 AudioManager_IsMuted(void);
void AudioManager_QueueSpeech(u8 *p0, s32 p1);
void AudioManager_PlayMusic(void *p, u32 x);
void AudioManager_StopMusic(void);
void AudioManager_CancelRevengeMusic(UnkStruct_0205f070 *p);
void AudioManager_UpdateRevengeMusic(AudioManager *p);
void AudioManager_StartRevengeMusic(UnkStruct_0205f1c0 *p, void *x);
void AudioManager_StopRevengeMusic(UnkStruct_0205f20c *p);
void SpeechPlayer_Update(UnkStruct_0205f264_SpeechPlayer_Update *p);
void __sinit_AudioManager_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_AUDIO_AUDIOMANAGER_H */
