#ifndef ENGINE_AUDIO_TYPES_H
#define ENGINE_AUDIO_TYPES_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/iSAL1_Item.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Fx32Vec Fx32Vec;
typedef struct iSAL0_List iSAL0_List;
typedef struct iSAL1_AudioManager iSAL1_AudioManager;
typedef struct iSAL1_ChannelData iSAL1_ChannelData;
typedef struct iSAL1_Group iSAL1_Group;
typedef struct iSAL1_Item iSAL1_Item;
typedef struct iSAL1_PlaybackItem iSAL1_PlaybackItem;

typedef enum AudioList {
    AUDIO_LIST_CHANNELS = 0,
    AUDIO_LIST_SUB_GROUPS = 1,
    AUDIO_LIST_MASTER_GROUPS = 2,
    AUDIO_LIST_SCENE_ITEMS = 3,
    AUDIO_LIST_STREAMERS = 4,
    AUDIO_LIST_COUNT = 5
} AudioList;

struct Fx32Vec {
    /* 000 */ fx32 x;
    /* 004 */ fx32 y;
    /* 008 */ fx32 z;
};

struct iSAL0_List {
    /* 000 */ void **items;
    /* 004 */ s32 count;
    /* 008 */ s32 capacity;
    /* 00c */ s32 cursor;  /* 1 before the first item */
};

struct iSAL1_PlaybackItem {
    /* 000 */ iSAL1_Item base;
    /* 030 */ struct iSAL1_Group *group;  /* vtable, after the slots of iSAL1_Item: 18 s32 SetVolume(u16), 1c s32 SetFreqOffset(const fx32 &), 20 s32 SetPosition(const Vec &pos, const Vec &vel), 24 s32 SetPan(const fx32 &), 28 s32 SetMuted(BOOL), 2c s32 SetMinMaxDistance(const fx32 &min, const fx32 &max), 30 u16 GetVolume(), 34 s32 Play(), 38 s32 Stop(), 3c s32 Pause(), 40 s32 Resume(), 44 s32 ApplyVolume(), 48 s32 ApplyFreq(), 4c s32 ApplyPosition(), 50 s32 ApplyPan(), 54 s32 unk() first group of the chain, see UpdateFromGroups */
    /* 034 */ struct iSAL1_ChannelData *channelData;  /* the Apply functions and Play fail without it */
    /* 038 */ s8 type;  /* iSALPlaybackType, default 3D */
    /* 039 */ u8 pad_39[0x3];
    /* 03c */ fx32 frequency;  /* own frequency ratio, XML "freqoffset" */
    /* 040 */ Fx32Vec position;  /* XML "position" */
    /* 04c */ Fx32Vec velocity;  /* second vector of SetPosition; meaning from its use with a position, tentative */
    /* 058 */ fx32 minDistance;  /* default 10.0, XML "minmax" "min" */
    /* 05c */ fx32 maxDistance;  /* default 100.0, XML "minmax" "max" */
    /* 060 */ fx32 pan;  /* 60 -1.0 left .. 1.0 right */
    /* 064 */ fx32 groupFrequency;  /* product of the ratios of all groups and of the manager */
    /* 068 */ struct iSAL1_AudioManager *manager;
    /* 06c */ u16 groupAttenuation;  /* sum over all groups and the manager, 10000 when one is muted */
    /* 06e */ u16 attenuation;  /* own attenuation, 1/100 dB; XML "volume" */
    /* 070 */ u8 isMuted;  /* read by the items below this one in the chain */
    /* 071 */ u8 isAttenuationDirty;
    /* 072 */ u8 isFrequencyDirty;
    /* 073 */ u8 unk_73;  /* cleared only */
    /* 074 */ u8 isPositionDirty;  /* also set by SetMinMaxDistance */
    /* 075 */ u8 isPanDirty;
    /* 076 */ u8 pad_76[2];
    /* 078 */ s32 unk_78;  /* cleared only */
};

#endif /* ENGINE_AUDIO_TYPES_H */
