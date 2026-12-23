#ifndef ENGINE_AUDIO_STAUDIO_H
#define ENGINE_AUDIO_STAUDIO_H

#include <nitro/types.h>
#include "base.h"
#include "game/Audio/AudioManager.h"

typedef struct SounderCache SounderCache;
typedef struct SounderCacheEntry SounderCacheEntry;
typedef struct UnkObj_0205ddf4 UnkObj_0205ddf4;
typedef struct UnkStruct_02118b74_STAudio_FindSounder UnkStruct_02118b74_STAudio_FindSounder;
typedef struct UnkVal_0205e1b8 UnkVal_0205e1b8;
typedef struct UnkVal_0205e214 UnkVal_0205e214;
typedef struct iSAL1_Item iSAL1_Item;
typedef struct iSAL2_Sounder iSAL2_Sounder;

struct SounderCache {
    /* 000 */ s32 count;
    /* 004 */ s32 capacity;  /* 200; NOT checked on insert */
    /* 008 */ SounderCacheEntry *entries;
};

struct SounderCacheEntry {
    /* 000 */ AudioKey key;  /* 1 = empty */
    /* 004 */ iSAL2_Sounder *sounder;
};

struct UnkStruct_02118b74_STAudio_FindSounder {
    u8 f0;
    s8 f1;
    u8 f2;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 gSounderTypeId;
extern u32 gSounderGroupTypeId;
extern u16 gAudioSramAlign;
extern char data_0210a3cc[];
extern char data_0210a3d8[];
extern char data_0210a3e4[];
extern char data_0210a414[];
extern char data_0210a434[];
extern char data_0210a44c[];
extern char data_0210a478[];
extern char data_0210a488[];
extern UnkStruct_02118b74_STAudio_FindSounder sOwnsSramMemory;
extern void *sSoundManager;
extern u32 sSramMemory;
extern u32 sDataMemorySize;
extern u32 sDataMemory;
extern u32 sSramMemorySize;
extern iSAL1_Item *sLastSounder;
extern u8 sSounderCacheDtorNode[12];
extern SounderCache sSounderCache;

s32 STAudio_InitMemory(u16 a, u32 size1, u32 size2, void *buf1, void *buf2, s8 f);
s32 STAudio_InitManager(UnkObj_0205ddf4 *obj, const char *name, s32 n1, s32 n2);
s32 STAudio_StartGameHeaps(void);
s32 STAudio_ClearGameHeaps(void);
s32 STAudio_Update(s32 p0);
s32 STAudio_LoadXml(const char *name);
s32 STAudio_PlayNext(const char *name, const char *sub);
s32 STAudio_Play(const char *name, const char *sub, BOOL flag);
s32 STAudio_Stop(s32 p0);
s32 STAudio_SetParameter(u32 id, u32 a, const UnkVal_0205e1b8 *b);
s32 STAudio_SetVolume(s32 p0, s32 p1);
s32 STAudio_SetFreqOffset(u32 id, const UnkVal_0205e214 *a);
s32 STAudio_IsPlaying(s32 p0);
s32 STAudio_StopAll(void);
s32 STAudio_SetMasterAttenuation(void *a);
s32 STAudio_GetSceneItems(void);
iSAL1_Item *STAudio_FindSounder(u32 key);
s32 STAudio_GetManager(void);
s32 STAudio_FindSceneItem(s32 p0);
void SounderCacheEntry_ctor(u8 *p0);
s32 SounderCache_dtor(u8 *p0);
void __sinit_STAudio_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_STAUDIO_H */
