#ifndef ENGINE_AUDIO_ISAL1_STREAMER_DS_H
#define ENGINE_AUDIO_ISAL1_STREAMER_DS_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/AudioFile.h"
#include "engine/Audio/iSAL1_AudioManager_DS.h"
#include "engine/Audio/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/snd/sndarc_stream.h"

typedef struct AudioFile AudioFile;
typedef struct NNSSndArc NNSSndArc;
typedef struct NNSSndStrmHandle NNSSndStrmHandle;
typedef struct Statics_020ebfc4 Statics_020ebfc4;
typedef struct UnkStruct_0205a5c0 UnkStruct_0205a5c0;
typedef struct UnkStruct_0205a6a0 UnkStruct_0205a6a0;
typedef struct UnkStruct_0205a6a0_sub UnkStruct_0205a6a0_sub;
typedef struct UnkStruct_0205a7f0 UnkStruct_0205a7f0;
typedef struct UnkStruct_0205a7f0_sub UnkStruct_0205a7f0_sub;
typedef struct UnkStruct_0205a8c0_iSAL1_Streamer_DS_ApplyFreq UnkStruct_0205a8c0_iSAL1_Streamer_DS_ApplyFreq;
typedef struct UnkStruct_0205a920_iSAL1_Streamer_DS_ApplyPosition UnkStruct_0205a920_iSAL1_Streamer_DS_ApplyPosition;
typedef struct UnkStruct_0205a998_iSAL1_Streamer_DS_ApplyPan UnkStruct_0205a998_iSAL1_Streamer_DS_ApplyPan;
typedef struct iSAL1_PlaybackItem iSAL1_PlaybackItem;
typedef struct iSAL1_Streamer_DS iSAL1_Streamer_DS;

struct iSAL1_Streamer_DS {
    /* 000 */ iSAL1_PlaybackItem base;
    /* 07c */ s32 state;  /* 0 free, 1 acquired, 2 stopped, 3 starting, 4 playing, 8 prepared; see seg21 */
    /* 080 */ s32 unk_80;  /* cleared by Reset only */
    /* 084 */ s32 unk_84;  /* cleared by Reset only */
    /* 088 */ u8 isLooping;
    /* 089 */ u8 pad_89[0x3];
    /* 08c */ iSAL1_PlaybackItem *channels[2];  /* cleared by Reset, never set on the DS */
    /* 094 */ AudioFile file;  /* size 0xb4 (seg19), constructed and destroyed, else unused */
    /* 148 */ u32 unk_148;  /* 148..163: cleared by Reset, else unused */
    /* 14c */ u32 unk_14c;
    /* 150 */ u8 unk_150;
    /* 151 */ u8 unk_151;
    /* 152 */ u8 unk_152;
    /* 153 */ u8 pad_153;
    /* 154 */ u32 unk_154;
    /* 158 */ u32 unk_158;
    /* 15c */ u32 unk_15c;
    /* 160 */ u32 unk_160;
    /* 164 */ u8 index;  /* number given by the creator ("streamer%i") */
    /* 165 */ u8 heapMemory[0x8000];  /* memory of the sound heap; one byte off alignment, the heap aligns it */
    /* 8165 */ u8 pad_8165[3];
    /* 8168 */ void *heap;  /* NNSSndHeapHandle */
    /* 816c */ NNSSndArc soundArc;  /* 0xa0: every .dss file is a small SDAT with one stream */
    /* 820c */ NNSSndStrmHandle streamHandle;  /* 4 bytes */
    /* 8210 */ s32 isPaused;
    /* 8214 */ u8 unk_8214[8];
    /* 821c */ u32 pausePosition;  /* ms, from the current play position */
};

struct Statics_020ebfc4 {
    fx32 degToRad, full, two, pi;
};

struct UnkStruct_0205a6a0_sub {
    u8 pad0[0x50];
    u32 f50;
};

struct UnkStruct_0205a6a0 {
    u8 pad0[0x34];
    UnkStruct_0205a6a0_sub *f34;
    u8 pad38[0x7c - 0x38];
    s32 f7c;
    u8 pad80[0x165 - 0x80];
    u8 f165[0x8168 - 0x165];
    void *f8168;
    u8 f816c[0x820c - 0x816c];
    u8 f820c[4];
};

struct UnkStruct_0205a7f0_sub {
    u8 pad0[0x48];
    u32 f48;
};

struct UnkStruct_0205a7f0 {
    u8 pad0[0x34];
    UnkStruct_0205a7f0_sub *f34;
    u8 pad38[0x7c - 0x38];
    s32 f7c;
    u8 pad80[0x88 - 0x80];
    u8 f88;
    u8 pad89[0x820c - 0x89];
    u8 f820c[4];
    u32 f8210;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebfc4 sAngleConstants_iSAL1_Streamer_DS;
extern u8 iSAL1_Streamer_DS_vtable[];
extern char data_02109de8[];
extern u8 data_02109df4[];

UnkStruct_0205a5c0 *iSAL1_Streamer_DS_ctor(UnkStruct_0205a5c0 *p, u32 a, u32 b, u8 c);
s32 iSAL1_Streamer_DS_dtor(s32 p0);
s32 iSAL1_Streamer_DS_deletingDtor(s32 p0);
void iSAL1_Streamer_DS_Reset(iSAL1_Streamer_DS *p);
s32 iSAL1_Streamer_DS_Acquire(u8 *p0);
s32 iSAL1_Streamer_DS_Release(u8 *p0);
s32 iSAL1_Streamer_DS_Open(UnkStruct_0205a6a0 *p, UnkStruct_0205a6a0_sub *s);
s32 iSAL1_Streamer_DS_Close(u8 *p0);
s32 iSAL1_Streamer_DS_Play(u8 *p0);
s32 iSAL1_Streamer_DS_Stop(u8 *p0);
s32 iSAL1_Streamer_DS_Pause(iSAL1_Streamer_DS *p);
s32 iSAL1_Streamer_DS_Resume(s32 p0);
s32 iSAL1_Streamer_DS_Update(UnkStruct_0205a7f0 *p, s32 dt);
s32 iSAL1_Streamer_DS_ApplyVolume(u8 *p0);
s32 iSAL1_Streamer_DS_ApplyFreq(UnkStruct_0205a8c0_iSAL1_Streamer_DS_ApplyFreq *p);
s32 iSAL1_Streamer_DS_ApplyPosition(UnkStruct_0205a920_iSAL1_Streamer_DS_ApplyPosition *p);
s32 iSAL1_Streamer_DS_ApplyPan(UnkStruct_0205a998_iSAL1_Streamer_DS_ApplyPan *p);
s32 _s32_div_f(s32 a, s32 b);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL1_STREAMER_DS_H */
