#ifndef ENGINE_AUDIO_ISAL2_SOUNDERGROUP_H
#define ENGINE_AUDIO_ISAL2_SOUNDERGROUP_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct ChannelDataStatics ChannelDataStatics;
typedef struct UnkNode_0205d2ec UnkNode_0205d2ec;
typedef struct UnkStruct_0205c434 UnkStruct_0205c434;
typedef struct UnkStruct_0205c5c0 UnkStruct_0205c5c0;
typedef struct UnkStruct_0205c674 UnkStruct_0205c674;
typedef struct UnkStruct_0205c810_iSAL2_SounderGroup_Play UnkStruct_0205c810_iSAL2_SounderGroup_Play;
typedef struct UnkStruct_0205cb24 UnkStruct_0205cb24;
typedef struct UnkStruct_0205ccd8_iSAL2_SounderGroup_Stop UnkStruct_0205ccd8_iSAL2_SounderGroup_Stop;
typedef struct UnkStruct_0205cd90 UnkStruct_0205cd90;
typedef struct UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying;
typedef struct UnkStruct_0205d214_iSAL2_SounderGroup_SetPosition UnkStruct_0205d214_iSAL2_SounderGroup_SetPosition;
typedef struct UnkStruct_0205d2ec UnkStruct_0205d2ec;
typedef struct UnkStruct_0205d378_iSAL2_SounderGroup_PlayRandom UnkStruct_0205d378_iSAL2_SounderGroup_PlayRandom;
typedef struct UnkStruct_0205d814_iSAL2_SounderGroup_PlayChain UnkStruct_0205d814_iSAL2_SounderGroup_PlayChain;
typedef struct UnkStruct_0205d940 UnkStruct_0205d940;
typedef struct UnkStruct_0205db00 UnkStruct_0205db00;
typedef struct UnkSub_0205c434 UnkSub_0205c434;
typedef union UnkUnion_0205c5c0 UnkUnion_0205c5c0;
typedef struct UnkVec_0205d214 UnkVec_0205d214;
typedef struct iSAL1_PlaybackItem iSAL1_PlaybackItem;
typedef struct iSAL2_Noise iSAL2_Noise;
typedef struct iSAL2_SounderGroup iSAL2_SounderGroup;
typedef struct iSALGroupEntry iSALGroupEntry;
typedef union iSALPerfParams iSALPerfParams;

typedef enum iSALResult {
    ISAL_OK = 0,
    ISAL_ERROR = 1,
    ISAL_ERROR_NOT_FOUND = 2,
    ISAL_ERROR_PAUSE_STOPPED = 3,
    ISAL_ERROR_PAUSE_PAUSED = 4,
    ISAL_ERROR_RESUME_NOT_PAUSED = 5,
    ISAL_ERROR_CHANNEL_NOT_FREE = 6,
    ISAL_ERROR_CHANNEL_ALREADY_FREE = 7,
    ISAL_ERROR_ATTACH_FREE = 9,
    ISAL_ERROR_CHANNEL_UNKNOWN = 10,
    ISAL_ERROR_ATTACH_IN_USE = 11,
    ISAL_ERROR_RELEASE_IN_USE = 12,
    ISAL_ERROR_DETACH_NO_DATA = 13,
    ISAL_ERROR_DETACH_NOT_STOPPED = 14,
    ISAL_ERROR_NO_FREE_CHANNEL = 15,
    ISAL_ERROR_NO_FREE_STREAMER = 16,
    ISAL_ERROR_STREAMER_NOT_FREE = 17,
    ISAL_ERROR_STREAMER_ALREADY_FREE = 18,
    ISAL_ERROR_STREAMER_RELEASE_LATER = 19,
    ISAL_ERROR_STREAMER_IN_USE = 20,
    ISAL_ERROR_STREAMER_UNKNOWN = 21,
    ISAL_ERROR_STREAM_BUSY = 22,
    ISAL_ERROR_LOOP_WHILE_PLAYING = 27,
    ISAL_ERROR_PAUSE_NO_DATA = 28,
    ISAL_ERROR_DATA_NO_BUFFER = 29,
    ISAL_ERROR_DATA_NO_SIZE = 30
} iSALResult;

typedef enum iSALPlaybackType {
    ISAL_PLAYBACK_2D = 0,
    ISAL_PLAYBACK_3D = 1,
    ISAL_PLAYBACK_2D_DISTANCE = 2,
    ISAL_PLAYBACK_UNK_3 = 3
} iSALPlaybackType;

typedef enum iSALChannelState {
    CHANNEL_FREE = 0,
    CHANNEL_ACQUIRED = 1,
    CHANNEL_STOPPED = 2,
    CHANNEL_STARTING = 3,
    CHANNEL_PLAYING = 4,
    CHANNEL_UNK_5 = 5,
    CHANNEL_PAUSED = 6
} iSALChannelState;

typedef enum iSALChannelTransition {
    TRANSITION_NONE = 0,
    TRANSITION_START_PENDING = 1,
    TRANSITION_STARTED = 2,
    TRANSITION_STOP_PENDING = 3,
    TRANSITION_PAUSE_PENDING = 4,
    TRANSITION_PAUSE_DONE = 5,
    TRANSITION_UNK_6 = 6
} iSALChannelTransition;

typedef enum iSALFileFormat {
    ISAL_FORMAT_NONE = 0,
    ISAL_FORMAT_WAV = 1,
    ISAL_FORMAT_DSW = 11,
    ISAL_FORMAT_DSS = 12
} iSALFileFormat;

typedef enum iSALEncoding {
    ISAL_ENCODING_NONE = 0,
    ISAL_ENCODING_PCM8 = 7,
    ISAL_ENCODING_PCM16 = 8,
    ISAL_ENCODING_ADPCM = 9
} iSALEncoding;

typedef enum iSALListId {
    ISAL_LIST_CHANNELS = 0,
    ISAL_LIST_SUB_GROUPS = 1,
    ISAL_LIST_MASTER_GROUPS = 2,
    ISAL_LIST_SCENE_ITEMS = 3,
    ISAL_LIST_STREAMERS = 4
} iSALListId;

typedef enum XmlEvent {
    XML_EVENT_UNK_0 = 0,
    XML_EVENT_UNK_1 = 1,
    XML_EVENT_ELEMENT_START = 2,
    XML_EVENT_UNK_3 = 3,
    XML_EVENT_ELEMENT_END = 4
} XmlEvent;

struct ChannelDataStatics {
    /* 000 */ fx32 pi;
    /* 004 */ const char *typeName;  /* "iSAL1_ChannelData" */
    /* 008 */ u32 typeId;  /* StringKey of typeName; used from other files as gChannelDataTypeId */
    /* 00c */ fx32 degToRad;  /* pi * 2 / 360 */
    /* 010 */ fx32 fullCircle;  /* 360.0 */
    /* 014 */ fx32 two;  /* 2.0 */
};

union iSALPerfParams {
    /* 000 */ struct { fx32 min; fx32 max; u32 paramIndex; } xfade;  /* SetPerfType: 0, 65535.0 (0x0ffff000), 0 */
    /* 000 */ struct { s32 mode; u32 lastIndex; u8 noRepeat; u8 probability; } random;  /* 1, 1, 100 */
    /* 000 */ struct { u32 nextIndex; u8 resetOnStop; } sequence;  /* 1 */
    /* 000 */ struct { u32 time; u8 isRunning; } delay;  /* ms since Play */
    /* 000 */ struct { iSAL2_Noise *current; u32 nextIndex; } chain;
    /* 000 */ struct { s32 indexType; u32 paramIndex; } index;
};

struct iSAL2_SounderGroup {
    /* 000 */ iSAL1_PlaybackItem base;
    /* 07c */ s32 state;  /* iSALNoiseState */
    /* 080 */ u32 timerInterval;  /* ms, default 1000; XML timer/interval */
    /* 084 */ u32 timerTime;
    /* 088 */ fx32 parameters[8];  /* e.g. engine speed; index of XFADE and INDEX groups */
    /* 0a8 */ u8 isLooping;
    /* 0a9 */ u8 isTimerEnabled;  /* XML timer/enable */
    /* 0aa */ u8 pad_aa[2];
    /* 0ac */ u32 unk_ac;
    /* 0b0 */ void *unk_b0;
    /* 0b4 */ void *unk_b4;
    /* 0b8 */ void *unk_b8;
    /* 0bc */ iSALPerfParams perf;
    /* 0c8 */ s32 perfType;  /* iSALPerfType; default SEQUENCE */
    /* 0cc */ u8 isPaused;
    /* 0cd */ u8 pad_cd[3];
};

struct iSALGroupEntry {
    /* 000 */ union { struct { fx32 positions[4]; fx32 levels[4]; } xfade; struct { u32 delay; u8 isStarted; } delay; struct { s32 unk_0; u8 wasPlayed; } random; } u;
    /* 020 */ fx32 pitchBase;  /* XFADE: frequency ratio = parameter / pitchBase; default 1500.0 */
    /* 024 */ u8 usePitch;
    /* 025 */ u8 pad_25[3];
    /* 028 */ iSAL2_Noise *sound;
};

struct UnkNode_0205d2ec {
    iSALGroupEntry *data;
    struct UnkNode_0205d2ec *next;
};

struct UnkStruct_0205d2ec {
    u8 pad0[0xac];
    u32 fac;
    UnkNode_0205d2ec *head;
    UnkNode_0205d2ec *cur;
    UnkNode_0205d2ec *prev;
};

union UnkUnion_0205c5c0 {
    s32 i;
    u8 b;
    struct {
        s32 v;
        u8 x;
        u8 y;
    } r;
    struct {
        s32 a;
        s32 b;
    } pr;
};

struct UnkStruct_0205c5c0 {
    u8 pad0[0x7c];
    s32 f7c;
    u8 pad80[0xbc - 0x80];
    s32 fbc;
    UnkUnion_0205c5c0 fc0;
    s32 fc8;
};

struct UnkSub_0205c434 {
    u8 pad0[4];
    u32 f4;
};

struct UnkStruct_0205c434 {
    void *vtbl;
    u8 pad4[0x28 - 4];
    void *f28;
    u8 pad2c[0xac - 0x2c];
    u32 fac;
    UnkSub_0205c434 *fb0;
    u32 fb4;
    u8 pad_b8[0xbc - 0xb8];
    u32 fbc;
    u8 fc0;
    u8 pad_c1[0xc8 - 0xc1];
    u32 fc8;
    u8 fcc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 sSounderGroupStatics[];
extern u8 iSAL2_SounderGroup_vtable[];
extern char data_0210a2e4[];
extern char data_0210a30c[];
extern char data_0210a334[];
extern char data_0210a364[];
extern char data_0210a3a0[];

UnkStruct_0205c434 *iSAL2_SounderGroup_ctor(UnkStruct_0205c434 *p, s32 name, s32 manager);
iSAL2_SounderGroup *iSAL2_SounderGroup_dtor(iSAL2_SounderGroup *p);
iSAL2_SounderGroup *iSAL2_SounderGroup_deletingDtor(iSAL2_SounderGroup *p);
BOOL iSAL2_SounderGroup_SetPerfType(UnkStruct_0205c5c0 *p, s32 v);
s32 iSAL2_SounderGroup_AddEntry(UnkStruct_0205c674 *o, void *data, s32 pos);
s32 iSAL2_SounderGroup_Play(UnkStruct_0205c810_iSAL2_SounderGroup_Play *p);
s32 iSAL2_SounderGroup_OnTimer(UnkStruct_0205cb24 *p);
s32 iSAL2_SounderGroup_Pause(s32 p0);
s32 iSAL2_SounderGroup_Resume(s32 p0);
s32 iSAL2_SounderGroup_Stop(UnkStruct_0205ccd8_iSAL2_SounderGroup_Stop *p);
s32 iSAL2_SounderGroup_Update(UnkStruct_0205cd90 *p, u32 dt);
BOOL iSAL2_SounderGroup_IsPlaying(UnkStruct_0205d13c_iSAL2_SounderGroup_IsPlaying *p);
BOOL iSAL2_SounderGroup_SetParameter(s32 p0, s32 p1, u32 *p2);
s32 iSAL2_SounderGroup_SetPosition(UnkStruct_0205d214_iSAL2_SounderGroup_SetPosition *p, const UnkVec_0205d214 *a, const UnkVec_0205d214 *b);
s32 iSAL2_SounderGroup_GetPerfParams(s32 p0);
s32 iSAL2_SounderGroup_GetPerfType(s32 p0);
iSALGroupEntry *iSAL2_SounderGroup_FindEntry(UnkStruct_0205d2ec *p, void *key);
s32 iSAL2_SounderGroup_PlayRandom(UnkStruct_0205d378_iSAL2_SounderGroup_PlayRandom *p);
s32 iSAL2_SounderGroup_PlayChain(UnkStruct_0205d814_iSAL2_SounderGroup_PlayChain *p);
s32 iSAL2_SounderGroup_PlayIndex(UnkStruct_0205d940 *p);
s32 iSAL2_SounderGroup_UpdateXfade(UnkStruct_0205db00 *p, u8 force);
void __sinit_iSAL2_SounderGroup_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL2_SOUNDERGROUP_H */
