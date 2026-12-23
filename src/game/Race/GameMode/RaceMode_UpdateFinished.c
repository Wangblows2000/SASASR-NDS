/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRace[];
s32 Race_CountStillRacing();
s32 ResultsPanel_Update();

void RaceMode_UpdateFinished(void) {
    s32 t0 = Race_CountStillRacing(*(u32 *)gRace);
    s32 v1 = 1;
    if (t0 == 0) {
        v1 = 0;
    }
    ResultsPanel_Update(*(u32 *)((u8 *)*(u32 *)gRace + 0x58), v1);
}

#pragma thumb reset
