#ifndef ENGINE_AUDIO_ISAL1_PLAYBACKITEM_H
#define ENGINE_AUDIO_ISAL1_PLAYBACKITEM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Statics_020ebf44 Statics_020ebf44;
typedef struct UnkObj_0205971c UnkObj_0205971c;
typedef struct UnkStruct_02059538_iSAL1_PlaybackItem_SetDefaults UnkStruct_02059538_iSAL1_PlaybackItem_SetDefaults;
typedef struct iSAL1_Item iSAL1_Item;

struct Statics_020ebf44 {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebf44 sAngleConstants_iSAL1_PlaybackItem;
extern u8 iSAL1_PlaybackItem_vtable[];
extern u8 data_0210989c[];

s32 iSAL1_PlaybackItem_ctorName(u8 *p0, s32 p1, s32 p2);
s32 iSAL1_PlaybackItem_ctorId(u8 *p0, s32 p1, s32 p2);
s32 iSAL1_PlaybackItem_dtor(s32 p0);
s32 iSAL1_PlaybackItem_deletingDtor(s32 p0);
s32 iSAL1_PlaybackItem_dtorBase(s32 p0);
void iSAL1_PlaybackItem_SetDefaults(UnkStruct_02059538_iSAL1_PlaybackItem_SetDefaults *o);
s32 iSAL1_PlaybackItem_SetGroup(u8 *p0, s32 p1);
s32 iSAL1_PlaybackItem_SetVolume(s32 p0, s32 p1);
s32 iSAL1_PlaybackItem_SetFreqOffset(u8 *p0, u8 *p1);
s32 iSAL1_PlaybackItem_SetPosition(u8 *p0, u8 *p1, u8 *p2);
s32 iSAL1_PlaybackItem_SetPan(u8 *p0, u8 *p1);
s32 iSAL1_PlaybackItem_SetMuted(s32 p0, s32 p1);
s32 iSAL1_PlaybackItem_SetMinMaxDistance(u8 *p0, u8 *p1, u8 *p2);
s32 iSAL1_PlaybackItem_SetChannelData(u8 *p0, s32 p1);
s32 iSAL1_PlaybackItem_SetPlaybackType(s32 p0, s32 p1);
s32 iSAL1_PlaybackItem_GetPlaybackType(s32 p0);
s32 iSAL1_PlaybackItem_ApplyVolume(u8 *p0);
s32 iSAL1_PlaybackItem_ApplyPosition(u8 *p0);
s32 iSAL1_PlaybackItem_ApplyFreq(u8 *p0);
s32 iSAL1_PlaybackItem_ApplyPan(u8 *p0);
s32 iSAL1_PlaybackItem_GetVolume(s32 p0);
void iSAL1_PlaybackItem_GetFinalFrequency(u8 *p0, u8 *p1);
s32 iSAL1_PlaybackItem_Play(u8 *p0);
s32 iSAL1_PlaybackItem_Stop(void);
s32 iSAL1_PlaybackItem_Pause(void);
s32 iSAL1_PlaybackItem_Resume(void);
s32 iSAL1_PlaybackItem_Update(s32 p0, s32 dt);
s32 iSAL1_PlaybackItem_UpdateFromGroups(UnkObj_0205971c *o);
s32 iSAL1_PlaybackItem_Serialise(iSAL1_Item *o, void **out, s32 *size);
s32 iSAL1_PlaybackItem_unk_0205989c(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL1_PLAYBACKITEM_H */
