#ifndef LIBS_NITROSDK_SND_SND_INTERFACE_H
#define LIBS_NITROSDK_SND_SND_INTERFACE_H

#include <nitro/types.h>
#include "base.h"

#define SND_INST_KEYSPLIT_MAX      8

#ifdef __cplusplus
extern "C" {
#endif

void SND_StopSeq(s32 p0);
void SND_PrepareSeq(s32 p0, s32 p1, s32 p2, s32 p3);
void SND_StartPreparedSeq(s32 p0);
void SND_SetPlayerTempoRatio(s32 p0, s32 p1);
void SND_SetPlayerVolume(s32 p0, s32 p1);
void SND_SetPlayerChannelPriority(s32 p0, s32 p1);
void SND_SetTrackPitch(s32 p0, s32 p1, s32 p2);
void SND_SetTrackAllocatableChannel(s32 p0, s32 p1, s32 p2);
void SND_StartTimer(s32 p0, s32 p1, s32 p2, s32 p3);
void SND_StopTimer(u32 a, u32 b, u32 mask, u32 d);
void SND_SetupAlarm(u32 a, u32 b, u32 c, u32 d, u32 e);
void SND_LockChannel(s32 p0, s32 p1);
void SND_UnlockChannel(s32 p0, s32 p1);
void SND_SetChannelTimer(s32 p0, s32 p1);
void SND_SetChannelVolume(s32 p0, s32 p1, s32 p2);
void SND_SetChannelPan(s32 p0, s32 p1);
void SND_SetupChannelPcm(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j);
void SND_InvalidateSeqData(s32 p0, s32 p1);
void SND_InvalidateBankData(s32 p0, s32 p1);
void SND_InvalidateWaveData(s32 p0, s32 p1);
void SND_SetOutputSelector(s32 p0, s32 p1, s32 p2, s32 p3);
void SNDi_SetPlayerParam(s32 p0, s32 p1, s32 p2, s32 p3);
void SNDi_SetTrackParam(u32 a, u32 b, u32 c, u32 d, u32 e);
void PushCommand_impl(u32 id, u32 a, u32 b, u32 c, u32 d);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_SND_SND_INTERFACE_H */
