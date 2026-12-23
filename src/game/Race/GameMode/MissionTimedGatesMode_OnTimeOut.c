#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
} UnkStruct_02021cd4;

void STAudio_Play(u32, s32, s32);
void MissionMode_FinishAllRacers(UnkStruct_02021cd4 *);
void RacerCounters_Set(void *, s32, s32, s32);

void MissionTimedGatesMode_OnTimeOut(UnkStruct_02021cd4 *p) {
    STAudio_Play(0xc1489c3f, 0, 0);
    MissionMode_FinishAllRacers(p);
    RacerCounters_Set(p->f8 + 0x7b4, 6, 0, 1);
}

#pragma thumb reset
