/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 RacerCounters_Set();
s32 Racer_FinishRace();
s32 STAudio_Play();

void MissionCollectMode_OnTimeOut(u8 *p0) {
    RacerCounters_Set((*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 8, 0, 1);
    Racer_FinishRace(*(u32 *)((u8 *)p0 + 0x8), 1, 0);
    STAudio_Play(0xc1489c3f, 0, 0);
}

#pragma thumb reset
