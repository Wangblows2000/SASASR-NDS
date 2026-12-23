/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 STAudio_Play();
s32 MissionMode_FinishAllRacers();
s32 RacerCounters_Set();

void MissionHitContestMode_OnTimeOut(u8 *p0) {
    STAudio_Play(0xc1489c3f, 0, 0);
    MissionMode_FinishAllRacers(p0);
    RacerCounters_Set((*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 6, 0, 1);
}

#pragma thumb reset
